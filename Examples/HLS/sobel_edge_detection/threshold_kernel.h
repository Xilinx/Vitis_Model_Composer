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

// Marks each gradient magnitude that is greater than THRESHOLD with a 1.
#pragma once

#include <stdint.h>

template <int SIZE, int THRESHOLD>
void threshold_kernel(const uint16_t (&in)[SIZE], uint8_t (&out)[SIZE])
{
#pragma HLS INTERFACE axis port=in
#pragma HLS INTERFACE axis port=out
#pragma HLS INTERFACE s_axilite port=return
    for (int i = 0; i < SIZE; i++) {
#pragma HLS PIPELINE II=1
        out[i] = (in[i] > THRESHOLD) ? 1 : 0;
    }
}
