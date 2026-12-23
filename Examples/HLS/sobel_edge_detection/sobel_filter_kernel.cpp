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

#include "sobel_filter_kernel.h"
#include "raster.h"
#include "sobel_filter_wrap.h"

static const int ROWS = 360;
static const int COLS = 640;

void sobel_filter_kernel(const uint8_t (&in)[230400],
        uint16_t (&outX)[230400],
        uint16_t (&outY)[230400])
{
#pragma HLS INTERFACE axis port=in
#pragma HLS INTERFACE axis port=outX
#pragma HLS INTERFACE axis port=outY
#pragma HLS INTERFACE s_axilite port=return
#pragma HLS DATAFLOW
    static uint8_t src[ROWS][COLS];
#pragma HLS STREAM variable=src depth=2
    static uint16_t gradX[ROWS][COLS];
    static uint16_t gradY[ROWS][COLS];
#pragma HLS STREAM variable=gradX depth=2
#pragma HLS STREAM variable=gradY depth=2

    to_frame(in, src);
    SobelFilter<ROWS, COLS, 1>(src, gradX, gradY);
    from_frame(gradX, gradY, outX, outY);
}
