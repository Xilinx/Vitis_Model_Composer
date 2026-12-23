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

#include "threshold_kernel.h"

static const int SIZE = 360 * 640;
static const int THRESHOLD = 130;

void threshold_kernel(const uint16_t (&in)[230400],
        uint8_t (&out)[230400])
{
#pragma HLS INTERFACE axis port=in
#pragma HLS INTERFACE axis port=out
#pragma HLS INTERFACE s_axilite port=return
    for (int i = 0; i < SIZE; i++) {
#pragma HLS PIPELINE II=1
        out[i] = (in[i] > THRESHOLD) ? 1 : 0;
    }
}
