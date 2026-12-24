# Migrating from the HLS Block Library

This guide shows how to replace a subsystem of HLS library blocks with one **HLS Kernel** block, while keeping the same simulation results and the same hardware interfaces.

## Do You Need to Migrate?

You need to migrate if your model has blocks from the HLS block library, for example a subsystem that contains HLS math, matrix or **Interface Spec** blocks, or functions imported with `xmcImportFunction`. The HLS Kernel block itself is not affected.

The Vitis Model Composer User Guide (UG1483) says:

> The HLS block library is deprecated. Do not create new designs using these blocks. Existing designs containing these blocks will continue to simulate and generate code for a limited time. For forward compatibility, use only the HLS Kernel block to include HLS functionality in Vitis Model Composer designs.

**Migrate in 2026.2 or earlier.** The method in this guide uses the HLS library blocks to generate C++ code, and to check the result against the original. The blocks are removed in 2027.1, so neither is possible in that release.

## Choose an Approach

| | Wrap the generated code | Rewrite the kernel |
|---|---|---|
| **How it works** | Export the subsystem as C++ and put a small kernel around it | Write new C++ code for the same algorithm |
| **Best for** | Designs that work and must not change | Small designs, or designs you plan to develop further |
| **Hardware interfaces** | Same as the original | You write the pragmas; use the [table below](#interface-spec-settings-and-pragmas) |
| **Readability** | Generated code, hard to edit | Your own code |

This guide covers the first approach. For the second, start with [Importing HLS Code with the HLS Kernel Block](../Importing_HLS_Code/README.md). The [HLS examples](../../../Examples/HLS/README.md) in this release are rewritten kernels, so you can compare them with their 2026.1 versions.

## Worked Example: Sobel Edge Detection

This example migrates the [2026.1 version of the Sobel design](https://github.com/Xilinx/Vitis_Model_Composer/tree/2026.1/Examples/HLS/sobel_edge_detection). Work in a copy of that folder. The design needs the Computer Vision Toolbox and the DSP System Toolbox.

![](./Images/sobel_original.png)

The **DUT** subsystem has two imported functions, some HLS library blocks and an **Interface Spec** block. Its input and output are 360x640 images of type `uint8`.

![](./Images/sobel_dut.png)

### Step 1: Export the C++ code

1. Open `xmc_sobel_edge_detection.slx` and double-click the **Model Composer Hub** block.
2. On the **Code Generation** page, select **DUT**.
3. On the **Export** tab, set **Export Type** to **HLS C++ code**, and click **Export**.

   ![](./Images/hub_export_cpp.png)

4. Copy the folder `code/ip/DUT/src` next to the model, and name the copy `DUT_src`.

Open `DUT_src/DUT.cpp` and go to the end of the file. There are two functions to know about:

```cpp
// The algorithm. Each argument is an array.
void DUT_core(uint8_t In1[360][640], uint8_t Out1[360][640])

// The hardware top function. Each argument is a hardware port.
void DUT(hls::stream< uint8_t >& In1, hls::stream< uint8_t >& Out1)
{
    #pragma HLS INTERFACE axis port=In1
    #pragma HLS INTERFACE axis port=Out1
    #pragma HLS INTERFACE s_axilite port=return
```

The pragmas come from the **Interface Spec** block. The kernel must keep them.

### Step 2: Write the kernel

The kernel has two versions of the same function. Vitis HLS defines the macro `__SYNTHESIS__`, and the HLS Kernel block does not, so each tool sees the version it needs:

- **In Vitis HLS**, the function is the generated `DUT`, with its original ports.
- **In Simulink**, the function has one array for each signal, and calls `DUT_core`.

Both versions run the same generated algorithm.

Create `DUT_kernel.h`:

```cpp
#pragma once
#include <cstdint>

#ifdef __SYNTHESIS__
// Vitis HLS: the generated function, with its original interfaces.
#include "DUT_src/DUT.h"
#else
// Simulink: one array for each signal. 230400 = 360 rows x 640 columns.
void DUT(const uint8_t (&In1)[230400], uint8_t (&Out1)[230400]);
#endif
```

Create `DUT_kernel.cpp`:

```cpp
#include "DUT_kernel.h"
#include "sobel_filter_wrap.h"        // The generated code uses these functions
#include "gradient_magnitude_wrap.h"  // but does not include their headers.

#ifdef __SYNTHESIS__
#include "DUT_src/DUT.cpp"
#else
// Rename the generated top function so that the Simulink version can use its name.
#define DUT DUT_hw
#include "DUT_src/DUT.cpp"
#undef DUT

void DUT(const uint8_t (&In1)[230400], uint8_t (&Out1)[230400])
{
    static uint8_t in[360][640], out[360][640];

    // Simulink stores a matrix column by column; C++ stores it row by row.
    for (int c = 0; c < 640; c++)
        for (int r = 0; r < 360; r++)
            in[r][c] = In1[c * 360 + r];

    DUT_core(in, out);

    for (int c = 0; c < 640; c++)
        for (int r = 0; r < 360; r++)
            Out1[c * 360 + r] = out[r][c];
}
#endif
```

### Step 3: Replace the subsystem

1. Save the model as `xmc_sobel_edge_detection_kernel.slx`, so that the original stays available for comparison.
2. Delete the **DUT** subsystem and add an **HLS Kernel** block in its place. A single kernel does not need to be inside a subsystem.
3. Enter these values in the block dialog and click **Import**:

   | Parameter | Value |
   |---|---|
   | **Kernel header file** | `DUT_kernel.h` |
   | **Kernel function** | `DUT` |
   | **Kernel source file** | `DUT_kernel.cpp` |
   | **Kernel search paths** | `{'./include', '$XILINX_MODEL_COMPOSER/include/tb'}` |

   The first search path is for the imported Sobel functions. The second is for the headers that the generated code uses.

4. On the **Configuration** tab, set the **Direction** of `Out1` to **Output**. Click **Build**, then click **OK**.
5. The kernel output is a variable-size vector. Add two blocks after it to turn it back into an image:
   - **To Fixed Size**, from **AMD Toolbox > Utilities > Tools**. Clear **Show delta between input and output sizes**, which removes an output port that you do not need.
   - **Reshape**, from **Simulink > Math Operations**. Set **Output dimensionality** to **Customize** and **Output dimensions** to `[360 640]`.

   ![](./Images/sobel_kernel.png)

### Step 4: Compare the simulations

Log the output of the original **DUT** as `ref` and the output of the **Reshape** block as `new`, run both models with the same stop time, and compare the results with `isequal`. For this design, all 61 frames in two seconds of video are identical.

Use real input data that produces results other than zero, and simulate more than one frame if the algorithm keeps state from one frame to the next.

### Step 5: Package the IP

Create `DUT_ip.cfg`. Copy the device and clock period from your original design, and replace `<Model Composer>` with the full path of your installation. Environment variables are not expanded in this file.

```
part=xcvc1902-vsva2197-1LP-e-S

[hls]
flow_target=vivado
clock=5ns
syn.top=DUT
syn.file=DUT_kernel.cpp
syn.cflags=-I. -I./include -I<Model Composer>/include/tb
package.output.format=ip_catalog
package.ip.name=DUT
```

Then run Vitis HLS in a terminal where the Vitis settings are loaded:

```bash
v++ --compile --mode hls --config DUT_ip.cfg --work_dir DUT_ip
```

The packaged IP is `DUT_ip/DUT.zip`.

> **Important:** Do not use the Hub's **IP Catalog** export for this kernel. It generates a wrapper that calls the Simulink version of the function, which does not exist during synthesis, so the export fails with `HLS 207-4106: no matching function`. The Hub's **Vitis HLS** export does not have this problem.

### Step 6: Compare the hardware interfaces

Synthesize the original generated code so that you can compare the ports.

1. Create `original.cpp`. It adds the headers that the generated code does not include:

   ```cpp
   #include "sobel_filter_wrap.h"
   #include "gradient_magnitude_wrap.h"
   #include "DUT_src/DUT.cpp"
   ```

2. Copy `DUT_ip.cfg` to `original.cfg`, and change the `syn.file` line to `syn.file=original.cpp`.

3. Run Vitis HLS again, with a different work folder:

   ```bash
   v++ --compile --mode hls --config original.cfg --work_dir original
   ```

4. Compare the `input` and `output` lines in `original/hls/syn/verilog/DUT.v` and `DUT_ip/hls/syn/verilog/DUT.v`.

 For this design, all 26 ports are identical: the AXI4-Stream input and output, the AXI4-Lite control port, and the clock, reset and interrupt.

## Interface Spec Settings and Pragmas

If you wrap generated code, the pragmas are already there. Use this table to check them, or to write a kernel by hand.

| Interface Spec mode | Pragma | Used for |
|---|---|---|
| AXI4-Stream | `axis port=x` | Arrays, as `hls::stream<T>&` |
| AXI4-Stream with a video format | `axis port=x` | Images, as `hls::stream<ap_axiu<...>>&` |
| AXI4-Lite Slave | `s_axilite port=x` | Scalars and arrays |
| FIFO | `ap_fifo port=x` | Arrays, as `hls::stream<T>&` |
| Block RAM | `bram port=x` | Arrays |
| Constant | `ap_stable port=x` | Scalar inputs |
| Valid Port | `ap_vld port=x` | Scalars |
| No protocol | `ap_none port=x` | Scalars |
| Default | `s_axilite` for scalars, `axis` for arrays | |

| Interface Spec mode for the function | Pragma |
|---|---|
| AXI4-Lite Slave | `s_axilite port=return` |
| Handshake | `ap_ctrl_hs port=return` |
| No block-level I/O protocol | `ap_ctrl_none port=return` |

In 2026.2, bundle names for AXI4-Lite ports are not kept, in the original design or in the migrated one. All of these ports are in the interface `s_axi_control`.

### Video ports

A video port combines several Simulink signals, such as Y, U and V, into one AXI4-Stream port. The HLS Kernel block cannot simulate these ports. Because the kernel has two versions, this is not a problem: Simulink sees one array for each signal, and the hardware keeps the combined port. The method works for the Mono, RGB, YUV 4:2:2 and YUV 4:4:4 formats.

## Common Problems

**The image is scrambled.** Simulink stores a matrix column by column, and C++ stores it row by row. Copy the elements as shown in Step 2.

**A data type is not supported.** The HLS Kernel block does not accept every type that the HLS library did:

| Type | What to do |
|---|---|
| `bool` | Use `uint8_t` in the Simulink version of the function, and convert it to `bool` before you call the generated code |
| `half` | Convert to `single` outside the kernel |
| Complex `double` | Convert to complex `single` outside the kernel, or split it into real and imaginary parts |

Converting to a different type can change the results and the hardware ports, so check both again.

**The interface pragmas have no effect.** Vitis Model Composer generates a wrapper around a kernel that is a template, and Vitis HLS then ignores the pragmas inside the kernel (warning `HLS 207-7032`). Write array sizes and types as fixed values in the kernel, as in this guide.

**Some HLS library blocks remain in the model.** Blocks outside the subsystem, such as an HLS data type conversion, are not migrated. Replace them with Simulink blocks or with another kernel.

**The interfaces do not match the Interface Spec block.** Some settings are ignored if the block is inside a nested subsystem instead of directly inside the one you export. Compare with the ports that the original design generated.

**The Import step reports that `result` is not assigned.** The C++ code did not compile. Check for missing headers and search paths.

## Checklist

- [ ] The migrated model gives the same output as the original, for real input data
- [ ] C synthesis completes without errors
- [ ] The top module has the same ports as the original
- [ ] No HLS library blocks remain in the model
- [ ] The original model and its results are archived, because 2027.1 cannot run them

--------------

Copyright (c) 2026 Advanced Micro Devices, Inc.

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
