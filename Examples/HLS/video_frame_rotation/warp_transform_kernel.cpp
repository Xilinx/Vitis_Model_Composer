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

#include "warp_transform_kernel.h"
#include "raster.h"
#include "warp_transform_wrap.h"

static const int ROWS = 360;
static const int COLS = 640;

void warp_transform_kernel(const uint8_t (&video_in)[230400], const float (&T_matrix)[9],
                           uint8_t (&video_out)[230400])
{
#pragma HLS INTERFACE axis port=video_in
#pragma HLS INTERFACE axis port=T_matrix
#pragma HLS INTERFACE axis port=video_out
#pragma HLS INTERFACE s_axilite port=return
#pragma HLS DATAFLOW
    static uint8_t in[ROWS][COLS];
    static uint8_t out[ROWS][COLS];
#pragma HLS STREAM variable=in depth=2
#pragma HLS STREAM variable=out depth=2
    float matrix[9];
    copy_values(T_matrix, matrix);
    to_frame(video_in, in);
    WarpTransform<ROWS, COLS, 1>(in, matrix, out);
    from_frame(out, video_out);
}
