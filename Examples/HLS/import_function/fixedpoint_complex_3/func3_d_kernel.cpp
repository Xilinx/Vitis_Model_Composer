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

#include "func3_d_kernel.h"
#include "func3_d.h"

void func3_d_kernel(std::complex<float> in1, std::complex<float> in2, std::complex<float> &out)
{
    std::complex<double> result;
    func3_d(std::complex<double>(in1.real(), in1.imag()),
            std::complex<double>(in2.real(), in2.imag()), &result);
    out = std::complex<float>(static_cast<float>(result.real()),
                              static_cast<float>(result.imag()));
}
