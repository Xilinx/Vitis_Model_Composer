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

// HLS Kernel wrapper for func3_b. P1 and P2 are constant block parameters.
// P1 is the 2-by-3 matrix flattened row by row.
#pragma once

#include <stdint.h>

void func3_b_kernel(int16_t in, double (&out)[3], const double (&P1)[6], const int8_t (&P2)[3]);
