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

// HLS Kernel wrapper for func4_c (matrix multiply). Matrix signals arrive as
// one-dimensional arrays in column-major order. Set N1 = R1*C1, N2 = R2*C2 and
// NOUT = R1*C2.
#pragma once

#include <stdint.h>
#include "func4_c.h"

template <int R1, int C1, int R2, int C2, int N1, int N2, int NOUT>
void func4_c_kernel(const int16_t (&in1)[N1], const int16_t (&in2)[N2], int16_t (&out)[NOUT])
{
    static_assert(N1 == R1 * C1 && N2 == R2 * C2 && NOUT == R1 * C2, "size mismatch");
    int16_t a[R1][C1], b[R2][C2], c[R1][C2];
    for (int i = 0; i < R1; i++) {
        for (int j = 0; j < C1; j++) a[i][j] = in1[i + j * R1];
    }
    for (int i = 0; i < R2; i++) {
        for (int j = 0; j < C2; j++) b[i][j] = in2[i + j * R2];
    }
    func4_c<R1, C1, R2, C2>(a, b, c);
    for (int i = 0; i < R1; i++) {
        for (int j = 0; j < C2; j++) out[i + j * R1] = c[i][j];
    }
}
