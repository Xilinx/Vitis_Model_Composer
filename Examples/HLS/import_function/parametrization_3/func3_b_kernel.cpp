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

#include "func3_b_kernel.h"
#include "func3_b.h"

void func3_b_kernel(int16_t in, double (&out)[3], const double (&P1)[6], const int8_t (&P2)[3])
{
    double p1[2][3];
    int8_t p2[3];
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) p1[i][j] = P1[i * 3 + j];
    }
    for (int i = 0; i < 3; i++) p2[i] = P2[i];
    func3_b(in, out, p1, p2);
}
