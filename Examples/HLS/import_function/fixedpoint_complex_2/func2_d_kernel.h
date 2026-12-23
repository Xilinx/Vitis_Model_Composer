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

// HLS Kernel wrapper for func2_d.
#pragma once

#include <ap_fixed.h>
#include "func2_d.h"

template <int WordLen, int IntLen, int SIZE>
void func2_d_kernel(const ap_fixed<WordLen, IntLen> (&in)[SIZE], ap_fixed<WordLen + 1, IntLen> &out)
{
    func2_d<WordLen, IntLen, SIZE>(in, out);
}
