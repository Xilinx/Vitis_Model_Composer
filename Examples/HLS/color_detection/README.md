# Color Detection
This example demonstrates color detection on an input video.

This example uses the following Mathworks toolboxes.  
* [MATLAB Computer Vision System Toolbox](https://www.mathworks.com/products/computer-vision.html)  
* [DSP System Toolbox](https://www.mathworks.com/products/dsp-system.html)

Color detection is used for object tracking and object detection based on the color of the object. The color based methods are useful for object detection and segmentation when the object and the background have a significant difference in color.

The Color detection algorithm in this example is comprised of the following stages:

* RGB to HSV conversion
* Color thresholding
* Morphological operation

![](Images/color_detection_subsystems.png)

In this example, we feed a video taken from a car's front facing camera to the algorithm and segment the yellow traffic signs.

## RGB to HSV Conversion

The input video is in RGB color space. We first convert the video from RGB to HSV color spaces. HSV color space is the most suitable color space for color based image segmentation. The conversion formula from RGB to HSV color spaces can be done using the following formulas:

![](Images/RGB_2_HSV_conversion.png)

Where MAX = max(R',G',B'), MIN = min(R',G',B'), and R',G', and B' are normalized to [0 1] range.

We use the **HLS Kernel** block in Model Composer to import the RGB2HSV kernel (`rgb2hsv_kernel` in `rgb2hsv_kernel.h` / `rgb2hsv_kernel.cpp`), which wraps `RGB2HSV_XMC` in `include/RGB2HSV_wrap.h`. The underlying Vitis Vision function signature is:

       template<int SRC_T, int ROWS, int COLS,int NPC=1> void
       RGB2HSV(xf::Mat<SRC_T, ROWS, COLS, NPC> &_src_mat,
       xf::Mat<SRC_T, ROWS, COLS, NPC> & _dst_mat)

`xf::Mat` is a template class that serves as a container for storing image data and its attributes. `rgb2hsv_kernel.cpp` receives flattened raster-order frame arrays, converts them to the 2-D arrays expected by `RGB2HSV_XMC` (which packs them into `xf::Mat`), and converts the resulting H, S, and V frames back to raster-order outputs.

## Color Threshold

Based on the H (hue), S (saturation) and V (value) values, we apply the thresholding operation (`threshold_kernel` in `threshold_kernel.h` / `threshold_kernel.cpp`) to the HSV image and return either 0 or 255. H, S, and V threshold values are specified in the range 0–255 as constants in `threshold_kernel.cpp` (`HUE_LOW` = 20, `HUE_HIGH` = 31, `SATURATION_LOW` = 128, `SATURATION_HIGH` = 255, `VALUE_LOW` = 128, `VALUE_HIGH` = 255 for yellow traffic signs). To detect another color, edit these constants and rebuild the `Threshold` block.

## Morphological operation

Morphological operations apply a structuring element to an image, creating an output image of the same size. This reduces unnecessary white patches in the image. The most basic morphological operations are dilation and erosion.

* Dilation – Enlarges the boundaries of regions of foreground pixels.
* Erosion - Erodes/shrinks the boundaries of regions of foreground pixels(i.e. white pixels, typically).
* Morphological opening – It consists of Erosion followed by Dilation. The effect of this operation is the structured removal of image region boundary pixels
* Morphological closing – It consists of Dilation followed by Erosion. The effect of this operation is structured filling in the image region boundary pixels.

**Note**: Color Threshold and the Morphological operations (`erosion_kernel` and `dilation_kernel`) are also imported using the HLS Kernel block. The 3-by-3 structuring element is a constant in `erosion_kernel.cpp` and `dilation_kernel.cpp`. All six kernels are placed directly in the `DUT` subsystem and use `axis` ports, so that you can generate a Vitis Subsystem from `DUT` in the Vitis Model Composer Hub.

## Sample input and output frames

The images below shows an input frame and output frame to the algorithm.

![](Images/input_video_frame.png)
![](Images/output_video_frame.png)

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
