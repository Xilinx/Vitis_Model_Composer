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

// HLS Kernel wrapper for GradientMag.
// Frames are received and sent in raster (row by row) order as AXI4-Stream
// data. SIZE must equal ROWS * COLS.
#pragma once

#include <stdint.h>
#include "raster.h"
#include "gradient_magnitude_wrap.h"

template <int ROWS, int COLS, int SIZE>
void gradient_magnitude_kernel(const uint16_t (&inX)[SIZE], const uint16_t (&inY)[SIZE], uint16_t (&out)[SIZE])
{
#pragma HLS INTERFACE axis port=inX
#pragma HLS INTERFACE axis port=inY
#pragma HLS INTERFACE axis port=out
#pragma HLS INTERFACE s_axilite port=return
#pragma HLS DATAFLOW
    static uint16_t gradX[ROWS][COLS];
    static uint16_t gradY[ROWS][COLS];
    static uint16_t mag[ROWS][COLS];
#pragma HLS STREAM variable=gradX depth=2
#pragma HLS STREAM variable=gradY depth=2
#pragma HLS STREAM variable=mag depth=2

    to_frame(inX, inY, gradX, gradY);
    GradientMag<ROWS, COLS, 1>(gradX, gradY, mag);
    from_frame(mag, out);
}
