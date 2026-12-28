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

#include "demux8.h"
#include "template_design.h"

void demux8(const ap_fixed<16, 8> (&vector_in)[8],
            ap_fixed<16, 8> (&vector_out0)[4],
            ap_fixed<16, 8> (&vector_out1)[4])
{
#pragma HLS INTERFACE axis port=vector_in
#pragma HLS INTERFACE axis port=vector_out0
#pragma HLS INTERFACE axis port=vector_out1
#pragma HLS INTERFACE ap_ctrl_none port=return
    Demux<8, 4, 16, 8>(vector_in, vector_out0, vector_out1);
}
