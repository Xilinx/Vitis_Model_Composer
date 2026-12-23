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

// HLS Kernel wrapper for func5_c. Set HALF = NUMOFELEMENTS/2 and
// REST = 2*NUMOFELEMENTS - 15.
#pragma once

#include <stdint.h>
#include "func5_c.h"

template <int NUMOFELEMENTS, int HALF, int REST>
void func5_c_kernel(const int16_t (&in)[NUMOFELEMENTS], int16_t (&out0)[HALF], int16_t (&out1)[REST])
{
    static_assert(HALF == NUMOFELEMENTS / 2 && REST == 2 * NUMOFELEMENTS - 15, "size mismatch");
    int16_t a[NUMOFELEMENTS];
    for (int i = 0; i < NUMOFELEMENTS; i++) a[i] = in[i];
    func5_c<NUMOFELEMENTS>(a, out0, out1);
}
