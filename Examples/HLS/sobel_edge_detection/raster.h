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

// Copies between the kernel ports, which carry a frame in raster (row by row)
// order, and the two-dimensional arrays that the original functions use. Each
// copy is its own function so that the dataflow regions contain only calls.
//
// A kernel copies all of its inputs with one call, and all of its outputs with
// one call, pixel by pixel. The exported IP accesses its arrays through one
// memory port, and a separate copy process for each array deadlocks in RTL.
#pragma once

template <typename T, int ROWS, int COLS, int SIZE>
void to_frame(const T (&in)[SIZE],
              T (&frame)[ROWS][COLS])
{
    static_assert(SIZE == ROWS * COLS, "SIZE must equal ROWS * COLS");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
#pragma HLS PIPELINE II=1
            frame[i][j] = in[i * COLS + j];
        }
    }
}

template <typename T, int ROWS, int COLS, int SIZE>
void to_frame(const T (&in0)[SIZE],
              const T (&in1)[SIZE],
              T (&frame0)[ROWS][COLS],
              T (&frame1)[ROWS][COLS])
{
    static_assert(SIZE == ROWS * COLS, "SIZE must equal ROWS * COLS");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
#pragma HLS PIPELINE II=1
            frame0[i][j] = in0[i * COLS + j];
            frame1[i][j] = in1[i * COLS + j];
        }
    }
}

template <typename T, int ROWS, int COLS, int SIZE>
void to_frame(const T (&in0)[SIZE],
              const T (&in1)[SIZE],
              const T (&in2)[SIZE],
              T (&frame0)[ROWS][COLS],
              T (&frame1)[ROWS][COLS],
              T (&frame2)[ROWS][COLS])
{
    static_assert(SIZE == ROWS * COLS, "SIZE must equal ROWS * COLS");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
#pragma HLS PIPELINE II=1
            frame0[i][j] = in0[i * COLS + j];
            frame1[i][j] = in1[i * COLS + j];
            frame2[i][j] = in2[i * COLS + j];
        }
    }
}

template <typename T, int ROWS, int COLS, int SIZE>
void from_frame(T (&frame)[ROWS][COLS],
                T (&out)[SIZE])
{
    static_assert(SIZE == ROWS * COLS, "SIZE must equal ROWS * COLS");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
#pragma HLS PIPELINE II=1
            out[i * COLS + j] = frame[i][j];
        }
    }
}

template <typename T, int ROWS, int COLS, int SIZE>
void from_frame(T (&frame0)[ROWS][COLS],
                T (&frame1)[ROWS][COLS],
                T (&out0)[SIZE],
                T (&out1)[SIZE])
{
    static_assert(SIZE == ROWS * COLS, "SIZE must equal ROWS * COLS");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
#pragma HLS PIPELINE II=1
            out0[i * COLS + j] = frame0[i][j];
            out1[i * COLS + j] = frame1[i][j];
        }
    }
}

template <typename T, int ROWS, int COLS, int SIZE>
void from_frame(T (&frame0)[ROWS][COLS],
                T (&frame1)[ROWS][COLS],
                T (&frame2)[ROWS][COLS],
                T (&out0)[SIZE],
                T (&out1)[SIZE],
                T (&out2)[SIZE])
{
    static_assert(SIZE == ROWS * COLS, "SIZE must equal ROWS * COLS");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
#pragma HLS PIPELINE II=1
            out0[i * COLS + j] = frame0[i][j];
            out1[i * COLS + j] = frame1[i][j];
            out2[i * COLS + j] = frame2[i][j];
        }
    }
}

template <typename T, int N>
void copy_values(const T (&in)[N], T (&out)[N])
{
    for (int i = 0; i < N; i++) {
#pragma HLS PIPELINE II=1
        out[i] = in[i];
    }
}
