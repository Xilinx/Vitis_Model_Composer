# Video Frame Rotation
This example demonstrates rotating video frames by a certain angle in Model Composer.

This example uses the following Mathworks toolboxes.  
* [MATLAB Computer Vision System Toolbox](https://www.mathworks.com/products/computer-vision.html)  
* [DSP System Toolbox](https://www.mathworks.com/products/dsp-system.html)

## Video frame rotation

In this example, we rotate video frames by a small angle using the **HLS Kernel** blocks `create_transform_matrix` and `WarpTransform` in Model Composer.

## Transformation matrix

The `WarpTransform` kernel (`warp_transform_kernel` in `warp_transform_kernel.h` / `warp_transform_kernel.cpp`, wrapping `include/warp_transform_wrap.h`) requires a 3x3 input matrix that specifies the transformation on the input frame. For this example, we set the transformation matrix to rotate the input frame around its center by a small angle. The general transformation matrix is:

![](Images/transform_equ.gif)

To form this transformation matrix, we import `create_transform_matrix_kernel` (`create_transform_matrix_kernel.h` / `create_transform_matrix_kernel.cpp`, wrapping `create_transform_matrix.h`) with an HLS Kernel block.

## Interface and Export

Interface pragmas are specified directly in the HLS Kernel C++ source files (`s_axilite` bundled under `rotation_ctrl` for the scalar angle and center parameters in `create_transform_matrix_kernel.cpp`, and `axis` for the video frames in `warp_transform_kernel.cpp` and for the transformation matrix in both kernels). From the Vitis Model Composer Hub, you can export each HLS Kernel block individually (for example, to IP Catalog or Vitis HLS), or generate a Vitis Subsystem from the `DUT` subsystem. A Vitis Subsystem requires `axis` ports wherever one kernel connects to another.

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
