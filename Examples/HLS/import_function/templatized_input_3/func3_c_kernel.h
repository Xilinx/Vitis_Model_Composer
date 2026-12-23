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

// HLS Kernel wrapper for func3_c.
#pragma once

#include <stdint.h>
#include "func3_c.h"

template <int SIZE>
void func3_c_kernel(const int16_t (&in1)[SIZE], const int16_t (&in2)[SIZE], int16_t (&out)[SIZE])
{
    func3_c<SIZE>(in1, in2, out);
}
