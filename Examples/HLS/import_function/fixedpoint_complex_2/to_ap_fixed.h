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

// Converts Simulink double signals to the ap_fixed types that the kernel uses.
// Simulink blocks cannot create these fixed-point types directly.
#pragma once

#include <ap_fixed.h>

template <int W, int I>
void to_ap_fixed(double in, ap_fixed<W, I> &out)
{
    out = in;
}

template <int W, int I, int SIZE>
void to_ap_fixed_vec(const double (&in)[SIZE], ap_fixed<W, I> (&out)[SIZE])
{
    for (int i = 0; i < SIZE; i++) out[i] = in[i];
}
