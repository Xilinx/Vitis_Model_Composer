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

#include "create_transform_matrix_kernel.h"
#include "create_transform_matrix.h"

void create_transform_matrix_kernel(float angle, float center_x, float center_y,
                                    float (&transform_matrix)[9])
{
#pragma HLS INTERFACE s_axilite port=angle bundle=rotation_ctrl
#pragma HLS INTERFACE s_axilite port=center_x bundle=rotation_ctrl
#pragma HLS INTERFACE s_axilite port=center_y bundle=rotation_ctrl
#pragma HLS INTERFACE axis port=transform_matrix
#pragma HLS INTERFACE s_axilite port=return bundle=rotation_ctrl
    create_transform_matrix(angle, center_x, center_y, transform_matrix);
}
