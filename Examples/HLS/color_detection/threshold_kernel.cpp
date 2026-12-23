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

static const int SIZE = 480 * 640;

// Limits for yellow traffic signs. Each value is in the range 0 to 255.
static const uint8_t HUE_LOW = 20;
static const uint8_t HUE_HIGH = 31;
static const uint8_t SATURATION_LOW = 128;
static const uint8_t SATURATION_HIGH = 255;
static const uint8_t VALUE_LOW = 128;
static const uint8_t VALUE_HIGH = 255;

void threshold_kernel(const uint8_t (&H)[307200],
                      const uint8_t (&S)[307200],
                      const uint8_t (&V)[307200],
                      uint8_t (&out)[307200])
{
#pragma HLS INTERFACE axis port=H
#pragma HLS INTERFACE axis port=S
#pragma HLS INTERFACE axis port=V
#pragma HLS INTERFACE axis port=out
#pragma HLS INTERFACE s_axilite port=return
    for (int i = 0; i < SIZE; i++) {
#pragma HLS PIPELINE II=1
        const uint8_t h = H[i];
        const uint8_t s = S[i];
        const uint8_t v = V[i];
        const bool hue = HUE_LOW <= h && h <= HUE_HIGH;
        const bool saturation = SATURATION_LOW <= s && s <= SATURATION_HIGH;
        const bool value = VALUE_LOW <= v && v <= VALUE_HIGH;
        out[i] = (hue && saturation && value) ? 255 : 0;
    }
}
