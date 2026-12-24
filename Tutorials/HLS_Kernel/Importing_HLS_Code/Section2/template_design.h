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

#pragma once

#include <ap_fixed.h>

// Convert N doubles to fixed point: W bits in total, I of them integer bits.
template <int N, int W, int I>
void ToFixed(const double (&in)[N], ap_fixed<W, I> (&out)[N])
{
    for (int i = 0; i < N; i++) {
        out[i] = in[i];
    }
}

// Split a vector of N elements into two halves of HALF elements. The HLS Kernel
// block does not accept an expression such as N / 2 as an array size, so each
// size is a template parameter of its own.
template <int N, int HALF, int W, int I>
void Demux(const ap_fixed<W, I> (&vector_in)[N],
           ap_fixed<W, I> (&vector_out0)[HALF],
           ap_fixed<W, I> (&vector_out1)[HALF])
{
    static_assert(N == 2 * HALF, "N must be twice HALF");
    for (int i = 0; i < HALF; i++) {
        vector_out0[i] = vector_in[i];
        vector_out1[i] = vector_in[i + HALF];
    }
}

// Join two vectors of HALF elements into one vector of N elements.
template <int N, int HALF, int W, int I>
void Mux(const ap_fixed<W, I> (&vector_in0)[HALF],
         const ap_fixed<W, I> (&vector_in1)[HALF],
         ap_fixed<W, I> (&vector_out)[N])
{
    static_assert(N == 2 * HALF, "N must be twice HALF");
    for (int i = 0; i < HALF; i++) {
        vector_out[i] = vector_in0[i];
        vector_out[i + HALF] = vector_in1[i];
    }
}
