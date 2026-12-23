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

// Marks the pixels whose hue, saturation and value are all within range.
#pragma once

#include <stdint.h>

template <int SIZE>
void threshold_kernel(const uint8_t (&H)[SIZE], const uint8_t (&S)[SIZE], const uint8_t (&V)[SIZE],
                      uint8_t (&out)[SIZE], uint8_t hue_low, uint8_t hue_high,
                      uint8_t saturation_low, uint8_t saturation_high,
                      uint8_t value_low, uint8_t value_high)
{
#pragma HLS INTERFACE axis port=H
#pragma HLS INTERFACE axis port=S
#pragma HLS INTERFACE axis port=V
#pragma HLS INTERFACE axis port=out
#pragma HLS INTERFACE s_axilite port=return
    for (int i = 0; i < SIZE; i++) {
#pragma HLS PIPELINE II=1
        const bool hue = hue_low <= H[i] && H[i] <= hue_high;
        const bool saturation = saturation_low <= S[i] && S[i] <= saturation_high;
        const bool value = value_low <= V[i] && V[i] <= value_high;
        out[i] = (hue && saturation && value) ? 255 : 0;
    }
}
