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

// HLS Kernel wrapper for func4_b. MN must equal M * N; the M-by-N output is
// returned in column-major order. The outputs are cleared first because
// func4_b has an empty body.
#pragma once

#include <stdint.h>
#include "func4_b.h"

template <int M, int N, int MN, typename OUT_TYPE>
void func4_b_kernel(int16_t in, OUT_TYPE (&out1)[M], OUT_TYPE (&out2)[MN])
{
    static_assert(MN == M * N, "MN must equal M * N");
    OUT_TYPE o2[M][N];
    for (int i = 0; i < M; i++) {
        out1[i] = 0;
        for (int j = 0; j < N; j++) o2[i][j] = 0;
    }
    func4_b<M, N, OUT_TYPE>(in, out1, o2);
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) out2[i + j * M] = o2[i][j];
    }
}
