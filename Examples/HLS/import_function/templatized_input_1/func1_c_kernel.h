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

// HLS Kernel wrapper for func1_c. The HLS Kernel block does not read the
// SUPPORTED_TYPES pragma in func1_c.h, so the static_assert limits T instead:
// any other type is a compile error. The list matches the pragma except for
// half, which the HLS Kernel block does not support.
#pragma once

#include <stdint.h>
#include <type_traits>
#include "func1_c.h"

template <typename T>
void func1_c_kernel(T x, T y, T &out)
{
    static_assert(std::is_same<T, int8_t>::value || std::is_same<T, int16_t>::value ||
                      std::is_same<T, int32_t>::value || std::is_same<T, double>::value ||
                      std::is_same<T, float>::value,
                  "T must be int8_t, int16_t, int32_t, double or float");
    out = func1_c<T>(x, y);
}
