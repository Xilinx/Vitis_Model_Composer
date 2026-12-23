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

// HLS Kernel wrapper for func2_c. The HLS Kernel block does not read the
// UNSUPPORTED_TYPES pragma in func2_c.h. No check is needed here because the
// block itself rejects bool arguments.
#pragma once

#include <stdint.h>
#include "func2_c.h"

template <typename T>
void func2_c_kernel(T x, T y, T &out)
{
    out = func2_c<T>(x, y);
}
