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

#include "fir_sym_kernel.h"
#include "fir_sym.cpp"

// Each step is its own function so that the dataflow region contains only calls.
static void to_data(const double (&din)[L_INPUT], DATA_T (&data)[L_INPUT])
{
    for (int i = 0; i < L_INPUT; i++) {
#pragma HLS PIPELINE II=1
        data[i] = din[i];
    }
}

static void from_data(DATA_T (&data)[L_OUTPUT], double (&dout)[L_OUTPUT])
{
    for (int i = 0; i < L_OUTPUT; i++) {
#pragma HLS PIPELINE II=1
        dout[i] = data[i].to_double();
    }
}

void fir_sym_kernel(const double (&din)[100], double (&dout)[100])
{
#pragma HLS INTERFACE axis port=din
#pragma HLS INTERFACE axis port=dout
#pragma HLS INTERFACE s_axilite port=return
#pragma HLS DATAFLOW
    DATA_T in[L_INPUT];
    DATA_T out[L_OUTPUT];
    to_data(din, in);
    fir_sym(in, out);
    from_data(out, dout);
}
