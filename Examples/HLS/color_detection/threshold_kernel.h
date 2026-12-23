///////////////////////////////////////////////////////////////////////////
// Copyright (C) 2026 Advanced Micro Devices, Inc.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
// http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
///////////////////////////////////////////////////////////////////////////

// Marks the pixels whose hue, saturation and value are all within range. The
// limits are constants in threshold_kernel.cpp.
// Frames are 480 by 640 pixels, received and sent in raster (row by row) order
// as AXI4-Stream data.
//
// The kernel is not a template, so the Hub exports it as the top function and
// the INTERFACE pragmas apply. A Vitis Subsystem needs AXI4-Stream ports to
// connect one kernel to the next.
#pragma once

#include <stdint.h>

void threshold_kernel(const uint8_t (&H)[307200],
                      const uint8_t (&S)[307200],
                      const uint8_t (&V)[307200],
                      uint8_t (&out)[307200]);
