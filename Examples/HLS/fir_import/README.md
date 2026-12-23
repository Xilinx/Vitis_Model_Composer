# Importing FIR Filter into Model Composer
Model Composer allows users to import C/C++ code as a block. You can simulate the imported block along with other blocks in your design and also export it to one of the target types. In this example, we import a symmetric FIR filter developed in C++ into Model Composer as a block.

This example also uses the following MathWorks toolbox:
* [DSP System Toolbox](https://www.mathworks.com/products/dsp-system.html)

## Finite Impulse Response (FIR) filter

The FIR filter we are importing is a 103 tap symmetric FIR filter. The filter accepts a vector of size 100 and data type x_sfix17_En14 (signed, 17 bit wide, 14 bit fractional) as input.

## Importing the C++ code with the HLS Kernel block

Open `xmc_fir_import.slx`. This model is a test harness for the symmetric FIR filter imported into Model Composer using the **HLS Kernel** block (`fir_sym`).

![](Images/model.PNG)

The HLS Kernel block points to `fir_sym_kernel.h` and `fir_sym_kernel.cpp`, which wrap the underlying `fir_sym` implementation in `fir_sym.h`, `fir_sym.cpp`, `fir.h`, and `coef_halfof103.inc`:

```cpp
void fir_sym_kernel(const double (&din)[100], double (&dout)[100]);
```

Inside `fir_sym_kernel.cpp`, the wrapper converts the 100-element input vector to `ap_fixed<17,3,AP_TRN,AP_WRAP>`, calls `fir_sym`, and converts the filtered output back to `double`. The wrapper also specifies AXI4-Stream (`axis`) interfaces on `din` and `dout` and an AXI4-Lite (`s_axilite`) control interface on `return`, with `#pragma HLS DATAFLOW` pipelining the conversion and filter stages.

`ap_fixed` is the Vitis HLS notation for a fixed-point number. To learn more about HLS pragmas and data types, refer to the Vitis HLS User Guide (UG1399).

------------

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
