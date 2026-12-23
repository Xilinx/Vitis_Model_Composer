# Import Function feature examples
This is a set of simple examples to demonstrate importing C/C++ functions into Vitis Model Composer using the HLS Kernel block.

## Importing C/C++ code with the HLS Kernel block

Vitis Model Composer lets you import C or C++ functions directly into a Simulink model using the **HLS Kernel** block (`XilinxModelComposer/HLS/User-Defined Functions/HLS Kernel`). In the block parameters dialog, you specify the kernel header file, source file, top-level function name, port directions, parameter values, and any template parameters.

## How to use this example?

When you open `xmc_import_function.slx`, you will find four categories of simple examples. Each category is designed to help you quickly familiarize yourself with different aspects of importing C/C++ functions into Model Composer with the HLS Kernel block:

* Basics
* Parametrization
* Using templates
* Fixed-point and Complex signals

Each category has multiple simple examples. For each example, you can open the model to inspect the HLS Kernel block configuration and view the associated `*_kernel.h` / `*_kernel.cpp` source files.

![](Images/import_function.png)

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
