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

#include "dilation_kernel.h"
#include "raster.h"
#include "DILATION_wrap.h"

static const int ROWS = 480;
static const int COLS = 640;
static const unsigned char ELEMENT[9] = {1, 1, 1, 1, 1, 1, 1, 1, 1};

void dilation_kernel(const uint8_t (&src)[307200],
                     uint8_t (&dst)[307200])
{
#pragma HLS INTERFACE axis port=src
#pragma HLS INTERFACE axis port=dst
#pragma HLS INTERFACE s_axilite port=return
#pragma HLS DATAFLOW
    static uint8_t in[ROWS][COLS];
    static uint8_t out[ROWS][COLS];
#pragma HLS STREAM variable=in depth=2
#pragma HLS STREAM variable=out depth=2
    unsigned char element[9];
    copy_values(ELEMENT, element);
    to_frame(src, in);
    DILATION_XMC<ROWS, COLS>(in, out, element);
    from_frame(out, dst);
}
