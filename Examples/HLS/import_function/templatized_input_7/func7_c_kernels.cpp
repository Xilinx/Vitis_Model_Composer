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

#include "func7_c_int16_kernel.h"
#include "func7_c.h"

void func7_c_int16_kernel(int16_t var, int16_t &out)
{
    out = func7_c(var);
}

#include "func7_c_fixed_kernel.h"

void func7_c_fixed_kernel(ap_fixed<16, 10> var, ap_fixed<16, 10> &out)
{
    out = func7_c(var);
}
