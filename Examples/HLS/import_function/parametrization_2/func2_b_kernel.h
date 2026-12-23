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

// HLS Kernel wrapper for func2_b. P1 and P2 are template parameters.
#pragma once

#include <stdint.h>
#include "func2_b.h"

template <int P1, int P2>
void func2_b_kernel(int16_t in, int8_t &out)
{
    func2_b<P1, P2>(in, out);
}
