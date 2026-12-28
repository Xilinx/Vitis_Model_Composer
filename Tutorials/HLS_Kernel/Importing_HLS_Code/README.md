# Importing HLS Code with the HLS Kernel Block

The **HLS Kernel** block brings a C++ function written for Vitis HLS into a Simulink model. You can simulate the function with the rest of your design, then generate hardware from it.

This tutorial has three sections:

1. [Import a function](#section-1-import-a-function) and connect it to Simulink signals.
2. [Use templates](#section-2-use-templates) to change the vector size and word length without editing the C++ code.
3. [Set interfaces and generate hardware](#section-3-set-interfaces-and-generate-hardware) by exporting two connected kernels as a Vitis Subsystem.

Each section has its own folder with a starting model and C++ files. The finished versions are in its `Solution` folder.

> **Note:** The HLS Kernel block replaces the HLS block library, which is deprecated. If you have designs that use that library, see [Migrating from the HLS Block Library](../Migrating_from_HLS_Library/README.md).

## Section 1: Import a Function

In this section you import a function that adds two arrays. The first attempt fails, because the block needs array arguments to be written in a certain way.

### Import the function

1. In MATLAB, change to the `Section1` folder and open `test_array.slx`.

   ![](./Images/section1_start.png)

2. Open `basic_array.h`. The function takes ordinary C++ arrays:

   ```cpp
   void basic_array(
      uint8_t out1[4],
      const uint8_t in1[4],
      const uint8_t in2[4]);
   ```

3. Add an **HLS Kernel** block to the model. It is in the Library Browser under **AMD Toolbox > HLS > User-Defined Functions**.

4. Double-click the block and enter these values:

   | Parameter | Value |
   |---|---|
   | **Kernel header file** | `basic_array.h` |
   | **Kernel function** | `basic_array` |
   | **Kernel source file** | `basic_array.cpp` |

   ![](./Images/import_dialog.png)

5. Click **Import**. The block takes the name of the function, and its dialog opens on the **Configuration** tab.

6. In the row for `out1`, set **Direction** to **Output**. Then click **Build**. The build fails:

   ![](./Images/array_error.png)

In C++, an argument written as `uint8_t out1[4]` is really a pointer. The size is lost, so the block cannot tell how many elements the port has.

### Fix the arguments

7. Click **OK** to close the error message.

8. In both `basic_array.h` and `basic_array.cpp`, change each argument to a *reference to an array*, which keeps its size:

   ```cpp
   void basic_array(
      uint8_t (&out1)[4],
      const uint8_t (&in1)[4],
      const uint8_t (&in2)[4])
   ```

   The body of the function stays the same. Remember the semicolon at the end of the declaration in the header file.

9. In the block dialog, select the **General** tab and click **Update** to read the files again.

10. On the **Configuration** tab, `in1` and `in2` are now recognized as inputs because they are `const`. Set the **Direction** of `out1` to **Output**.

    ![](./Images/configuration_tab.png)

11. Click **Build**, then click **OK**. The block now has two inputs and one output.

    > **Note:** Simulink does not run while a block dialog has changes that are not applied. If you see a message about unapplied changes, click **OK** in the dialog.

12. Connect the block to the two Constant blocks and the Display block, then run the model. The display shows the sum of the two arrays: 11, 22, 33 and 44.

    ![](./Images/section1_solution.png)

## Section 2: Use Templates

A template lets one C++ function work with many sizes and data types. In this section you import two templated kernels and then resize the design.

### Import the kernels

1. Change to the `Section2` folder and open `design.slx`.

   ![](./Images/section2_start.png)

   The number of input values is set by the variable `SSR`, which is 8. The **ToFixed** kernel is already in place. It converts the `double` values to the `ap_fixed` type that the other kernels use.

2. Open `template_design.h` and find `Demux`, which splits a vector into two halves:

   ```cpp
   template <int N, int HALF, int W, int I>
   void Demux(const ap_fixed<W, I> (&vector_in)[N],
              ap_fixed<W, I> (&vector_out0)[HALF],
              ap_fixed<W, I> (&vector_out1)[HALF])
   ```

   | Template parameter | Meaning |
   |---|---|
   | `N` | Number of elements in the full vector |
   | `HALF` | Number of elements in each half |
   | `W` | Word length in bits |
   | `I` | Number of integer bits, including the sign |

   `HALF` is a separate parameter because the block does not accept an expression such as `[N / 2]` as an array size.

3. Add an **HLS Kernel** block, and set these values in its dialog:

   | Parameter | Value |
   |---|---|
   | **Kernel header file** | `template_design.h` |
   | **Kernel function** | `Demux` |
   | **Kernel source file** | `template_design.cpp` |

4. Click **Import**. For a templated function, the **Configuration** tab also has a table of **Function Template Parameters**.

5. Set the **Direction** of `vector_out0` and `vector_out1` to **Output**, and enter the template values `N` = 8, `HALF` = 4, `W` = 16 and `I` = 8.

   ![](./Images/template_parameters.png)

6. Click **Build**, then click **OK**. The ports appear when the dialog closes.

7. Add a second **HLS Kernel** block for the function `Mux`, which joins the two halves again. Use the same files and the same template values. Set the **Direction** of `vector_out` to **Output**.

8. Connect the blocks in this order: **ToFixed**, **Demux**, **Mux**, **Output values**. Then run the model. The output values match the input values.

   ![](./Images/section2_solution.png)

   > **Note:** Connect the kernels before you update or run the model. An input that is not connected is treated as `double`, which causes a data type error.

### Change the size and word length

Now change the design to 16 elements of 32 bits each.

9. On the **Modeling** tab, select **Model Settings > Model Properties**. On the **Callbacks** tab, select **InitFcn**, change `SSR = 8;` to `SSR = 16;`, and click **OK**.

10. Run the model. It stops with an error, because the kernels were built for 8 elements:

    ```
    ERROR-XMC-9018: Port 'in' requires vector dimensions of size 8
    ```

11. Open each kernel, select the **Configuration** tab, enter the new values, click **Build** and then click **OK**:

    | Kernel | `N` | `HALF` | `W` | `I` |
    |---|---|---|---|---|
    | **ToFixed** | 16 | not used | 32 | 16 |
    | **Demux** | 16 | 8 | 32 | 16 |
    | **Mux** | 16 | 8 | 32 | 16 |

12. Run the model again. Make the Display blocks taller to see all 16 values. The outputs match the inputs, and the C++ code did not change.

## Section 3: Set Interfaces and Generate Hardware

So far the kernels have only been simulated. In hardware, each argument also needs an *interface*, such as AXI4-Stream. You choose it with a pragma in the C++ code.

### Look at the interfaces

1. Change to the `Section3` folder and open `demux8.cpp`:

   ```cpp
   void demux8(const ap_fixed<16, 8> (&vector_in)[8],
               ap_fixed<16, 8> (&vector_out0)[4],
               ap_fixed<16, 8> (&vector_out1)[4])
   {
   #pragma HLS INTERFACE axis port=vector_in
   #pragma HLS INTERFACE axis port=vector_out0
   #pragma HLS INTERFACE axis port=vector_out1
   #pragma HLS INTERFACE ap_ctrl_none port=return
       Demux<8, 4, 16, 8>(vector_in, vector_out0, vector_out1);
   }
   ```

   - `axis` makes each argument an AXI4-Stream port. Two kernels can be linked in a Vitis Subsystem only if both ends of the connection are AXI4-Stream.
   - `ap_ctrl_none` lets the kernel run whenever data arrives, with no start signal.

`demux8` is an ordinary function that calls the `Demux` template from Section 2. This is important: Vitis Model Composer generates a wrapper around a *templated* kernel, and the interface pragmas inside the kernel then have no effect. Put the pragmas in a function that is not a template, as shown here.

### Build the design

2. Open `design_dut.slx`. It contains a **Vitis Model Composer Hub** block and an empty subsystem named **DUT**.

   ![](./Images/section3_start.png)

   Everything in **DUT** becomes hardware. The other blocks, including **ToFixed**, only provide test data.

3. Open **DUT** and add two **HLS Kernel** blocks. Import and build them as you did in Section 1:

   | Kernel function | Header file | Source file | Outputs |
   |---|---|---|---|
   | `demux8` | `demux8.h` | `demux8.cpp` | `vector_out0`, `vector_out1` |
   | `mux8` | `mux8.h` | `mux8.cpp` | `vector_out` |

4. Connect the kernels to each other and to the subsystem ports:

   ![](./Images/section3_dut.png)

5. Return to the top level and run the model. The output values match the input values.

   ![](./Images/section3_solution.png)

> **Note:** Use a subsystem when you want to generate hardware from two or more connected kernels. A single HLS Kernel block does not need one, because you can select the block itself in the Hub.

### Export a Vitis Subsystem

6. Save the model, then double-click the **Vitis Model Composer Hub** block.

7. On the **Hardware Selection** page, check that a Versal device is selected. This model uses `xcvc1902-vsva2197-2MP-e-S`. To choose another device, click the **...** button.

   ![](./Images/hub_hardware.png)

8. Select the **Code Generation** page, and then select **DUT** in the tree on the left.

9. On the **Export** tab, set **Export Type** to **Vitis Subsystem**.

   ![](./Images/hub_export.png)

10. Click **Export**. Vitis HLS synthesizes both kernels and links them, which takes several minutes. If the `code` folder already exists, the Hub asks before it overwrites it.

11. Look in `code/vss/DUT`:

    | File | Contents |
    |---|---|
    | `DUT.vss` | The Vitis Subsystem |
    | `demux8.xo`, `mux8.xo` | The two compiled kernels |

12. Open `code/vss/DUT_params.cfg`. The two lines you drew between the kernels in Simulink are now AXI4-Stream connections:

    ```
    stream_connect=demux8.vector_out0:mux8.vector_in0
    stream_connect=demux8.vector_out1:mux8.vector_in1
    ```

You can now add `DUT.vss` to a larger Vitis system. For an example of a complete flow, see [Export Design from Vitis Model Composer to Vitis](../../Hardware/Export_to_Vitis/README.md).

## Summary

- Write array arguments as references, such as `uint8_t (&x)[4]`.
- After you change the C++ code, click **Update** and then **Build**. After you change template values, click **Build**.
- Set hardware interfaces with pragmas, in a function that is not a template.
- Put two or more connected kernels in a subsystem to export them together.

## Next Steps

- [HLS Kernel block help](https://github.com/Xilinx/VMC_Help/blob/2026.2/HLS/HLS_Kernel_Function/README.md), including all supported argument types
- [Connecting AI Engine and HLS Subsystems](../../AIE-PL/AIE_HLS_tutorial/README.md)
- [HLS examples](../../../Examples/HLS/README.md)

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
