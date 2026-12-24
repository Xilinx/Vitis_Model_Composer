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

#include "mux8.h"
#include "template_design.h"

void mux8(const ap_fixed<16, 8> (&vector_in0)[4],
          const ap_fixed<16, 8> (&vector_in1)[4],
          ap_fixed<16, 8> (&vector_out)[8])
{
#pragma HLS INTERFACE axis port=vector_in0
#pragma HLS INTERFACE axis port=vector_in1
#pragma HLS INTERFACE axis port=vector_out
#pragma HLS INTERFACE ap_ctrl_none port=return
    Mux<8, 4, 16, 8>(vector_in0, vector_in1, vector_out);
}
