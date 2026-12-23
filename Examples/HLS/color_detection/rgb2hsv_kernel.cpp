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

#include "rgb2hsv_kernel.h"
#include "raster.h"
#include "RGB2HSV_wrap.h"

static const int ROWS = 480;
static const int COLS = 640;

void rgb2hsv_kernel(const uint8_t (&R)[307200],
                    const uint8_t (&G)[307200],
                    const uint8_t (&B)[307200],
                    uint8_t (&H)[307200],
                    uint8_t (&S)[307200],
                    uint8_t (&V)[307200])
{
#pragma HLS INTERFACE axis port=R
#pragma HLS INTERFACE axis port=G
#pragma HLS INTERFACE axis port=B
#pragma HLS INTERFACE axis port=H
#pragma HLS INTERFACE axis port=S
#pragma HLS INTERFACE axis port=V
#pragma HLS INTERFACE s_axilite port=return
#pragma HLS DATAFLOW
    static uint8_t r[ROWS][COLS];
    static uint8_t g[ROWS][COLS];
    static uint8_t b[ROWS][COLS];
    static uint8_t h[ROWS][COLS];
    static uint8_t s[ROWS][COLS];
    static uint8_t v[ROWS][COLS];
#pragma HLS STREAM variable=r depth=2
#pragma HLS STREAM variable=g depth=2
#pragma HLS STREAM variable=b depth=2
#pragma HLS STREAM variable=h depth=2
#pragma HLS STREAM variable=s depth=2
#pragma HLS STREAM variable=v depth=2

    to_frame(R, G, B, r, g, b);
    RGB2HSV_XMC<ROWS, COLS>(r, g, b, h, s, v);
    from_frame(h, s, v, H, S, V);
}
