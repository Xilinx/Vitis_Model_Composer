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

// Lucas-Kanade optical flow between two consecutive frames.
//
//   image, delayed -> smoothing and differences -> gradients Ix, Iy, It
//                  -> 5x5 averages of the gradient products
//                  -> calculating_roots -> Vx, Vy
//
// Frames are received and sent in raster (row by row) order as AXI4-Stream
// data. SIZE must equal ROWS * COLS. The d5 (derivative) and p5 (smoothing)
// coefficients come from the parameters of the Lucas-Kanade subsystem.
//
// All window operations treat pixels outside the frame as zero.
#pragma once

#include <stdint.h>
#include "ap_int.h"
#include "hls_math.h"
#include "hls_stream.h"
#include "calculating_roots.h"

namespace lucas_kanade {

// Correlates a frame with a KR x KC window of integer coefficients and divides
// each sum by SCALE (rounding toward zero). The result has the size of the
// input frame.
template <int ROWS, int COLS, int KR, int KC, int SCALE, typename IN_T, typename OUT_T>
void window_filter(hls::stream<IN_T>& in, hls::stream<OUT_T>& out, const int (&coef)[KR * KC])
{
    const int PR = KR / 2;
    const int PC = KC / 2;
    IN_T lines[KR > 1 ? KR - 1 : 1][COLS];
#pragma HLS ARRAY_PARTITION variable=lines complete dim=1
    IN_T window[KR][KC];
#pragma HLS ARRAY_PARTITION variable=window complete dim=0

    for (int r = 0; r < ROWS + PR; r++) {
        for (int c = 0; c < COLS + PC; c++) {
#pragma HLS PIPELINE II=1
#pragma HLS DEPENDENCE variable=lines inter false
            IN_T column[KR];
            column[KR - 1] = (r < ROWS && c < COLS) ? in.read() : IN_T(0);
            for (int k = 0; k < KR - 1; k++) {
                column[k] = (c < COLS && r - (KR - 1 - k) >= 0) ? lines[k][c] : IN_T(0);
            }
            if (c < COLS) {
                for (int k = 0; k < KR - 1; k++) {
                    lines[k][c] = column[k + 1];
                }
            }

            int sum = 0;
            for (int i = 0; i < KR; i++) {
                for (int j = 0; j < KC - 1; j++) {
                    window[i][j] = (c == 0) ? IN_T(0) : window[i][j + 1];
                }
                window[i][KC - 1] = column[i];
                for (int j = 0; j < KC; j++) {
                    sum += coef[i * KC + j] * window[i][j];
                }
            }

            if (r >= PR && c >= PC) {
                out.write(static_cast<OUT_T>(sum / SCALE));
            }
        }
    }
}

// 5x5 average. The weight 1/25 has 10 fraction bits.
template <int ROWS, int COLS>
void average(hls::stream<int16_t>& in, hls::stream<int16_t>& out)
{
    int coef[25];
#pragma HLS ARRAY_PARTITION variable=coef complete
    for (int i = 0; i < 25; i++) {
#pragma HLS UNROLL
        coef[i] = 1024 / 25;
    }
    window_filter<ROWS, COLS, 5, 5, 1024>(in, out, coef);
}

// Quantizes the filter coefficients:
//   derivative filters  floor(256 * d5), reversed, signed 9 bits
//   image smoothing     p5' * p5, unsigned 16 bits with 16 fraction bits
//   time smoothing      256 * p5' * p5, unsigned 8 bits
inline void make_coefficients(const float (&d5)[5], const float (&p5)[5],
                              int (&h_dx)[5], int (&h_dy)[5],
                              int (&h_image)[25], int (&h_time)[25])
{
    for (int i = 0; i < 5; i++) {
        int d = static_cast<int>(ap_int<9>(static_cast<int>(hls::floorf(d5[4 - i] * 256.0f))));
        h_dx[i] = d;
        h_dy[i] = d;
    }
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
#pragma HLS PIPELINE II=1
            float k = p5[i] * p5[j];
            h_image[i * 5 + j] = static_cast<int>(hls::floorf(k * 65536.0f)) & 0xFFFF;
            h_time[i * 5 + j] = static_cast<int>(hls::floorf(k * 256.0f)) & 0xFF;
        }
    }
}

// Reads both frames in one process. The exported IP accesses its arrays through
// one memory port, and a separate reader for each frame can deadlock in RTL.
template <int ROWS, int COLS, int SIZE>
void read_images(const uint8_t (&image)[SIZE], const uint8_t (&delayed)[SIZE],
                 hls::stream<uint8_t>& to_smoothing, hls::stream<uint8_t>& to_difference,
                 hls::stream<uint8_t>& previous)
{
    static_assert(SIZE == ROWS * COLS, "SIZE must equal ROWS * COLS");
    for (int n = 0; n < SIZE; n++) {
#pragma HLS PIPELINE II=1
        uint8_t pixel = image[n];
        to_smoothing.write(pixel);
        to_difference.write(pixel);
        previous.write(delayed[n]);
    }
}

template <int SIZE>
void difference(hls::stream<uint8_t>& image, hls::stream<uint8_t>& previous,
                hls::stream<int16_t>& diff)
{
    for (int n = 0; n < SIZE; n++) {
#pragma HLS PIPELINE II=1
        diff.write(static_cast<int16_t>(image.read() - previous.read()));
    }
}

template <int SIZE>
void duplicate(hls::stream<uint8_t>& in, hls::stream<uint8_t>& out1, hls::stream<uint8_t>& out2)
{
    for (int n = 0; n < SIZE; n++) {
#pragma HLS PIPELINE II=1
        uint8_t value = in.read();
        out1.write(value);
        out2.write(value);
    }
}

// Scales the gradients and forms their products in 16-bit arithmetic.
template <int SIZE>
void products(hls::stream<int16_t>& dx, hls::stream<int16_t>& dy, hls::stream<int16_t>& dt,
              hls::stream<int16_t>& ix, hls::stream<int16_t>& iy, hls::stream<int16_t>& it,
              hls::stream<int16_t>& ixx, hls::stream<int16_t>& ixy, hls::stream<int16_t>& iyy,
              hls::stream<int16_t>& ixt, hls::stream<int16_t>& iyt)
{
    for (int n = 0; n < SIZE; n++) {
#pragma HLS PIPELINE II=1
        int16_t x = static_cast<int16_t>(dx.read() >> 8);
        int16_t y = static_cast<int16_t>(dy.read() >> 8);
        int16_t t = static_cast<int16_t>(dt.read() >> 8);
        ix.write(x);
        iy.write(y);
        it.write(t);
        ixx.write(static_cast<int16_t>(x * x));
        ixy.write(static_cast<int16_t>(x * y));
        iyy.write(static_cast<int16_t>(y * y));
        ixt.write(static_cast<int16_t>(x * t));
        iyt.write(static_cast<int16_t>(y * t));
    }
}

template <int SIZE>
void solve(hls::stream<int16_t>& a, hls::stream<int16_t>& b, hls::stream<int16_t>& c,
           hls::stream<int16_t>& d, hls::stream<int16_t>& e,
           hls::stream<int16_t>& ix, hls::stream<int16_t>& iy, hls::stream<int16_t>& it,
           float (&vx)[SIZE], float (&vy)[SIZE])
{
    for (int n = 0; n < SIZE; n++) {
#pragma HLS PIPELINE II=1
        int16_t av = a.read();
        int16_t bv = b.read();
        int16_t cv = c.read();
        int16_t dv = d.read();
        int16_t ev = e.read();
        int16_t x = ix.read();
        int16_t y = iy.read();
        int16_t t = it.read();
        float u, v;
        calculating_roots(av, bv, cv, dv, ev, x, y, t, u, v);
        vx[n] = u;
        vy[n] = v;
    }
}

}  // namespace lucas_kanade

template <int ROWS, int COLS, int SIZE>
void lucas_kanade_kernel(const uint8_t (&image)[SIZE], const uint8_t (&delayed)[SIZE],
                         float (&vx)[SIZE], float (&vy)[SIZE],
                         const float (&d5)[5], const float (&p5)[5])
{
#pragma HLS INTERFACE axis port=image
#pragma HLS INTERFACE axis port=delayed
#pragma HLS INTERFACE axis port=vx
#pragma HLS INTERFACE axis port=vy
#pragma HLS INTERFACE s_axilite port=d5
#pragma HLS INTERFACE s_axilite port=p5
#pragma HLS INTERFACE s_axilite port=return
#pragma HLS DATAFLOW
    // The window filters delay their outputs by up to four rows, so the FIFOs
    // between the stages hold several rows.
    static const int DEPTH = 5 * COLS;

    int h_dx[5];
    int h_dy[5];
    int h_image[25];
    int h_time[25];
#pragma HLS ARRAY_PARTITION variable=h_dx complete
#pragma HLS ARRAY_PARTITION variable=h_dy complete
#pragma HLS ARRAY_PARTITION variable=h_image complete
#pragma HLS ARRAY_PARTITION variable=h_time complete

    hls::stream<uint8_t> to_smoothing;
    hls::stream<uint8_t> to_difference;
    hls::stream<uint8_t> previous;
    hls::stream<uint8_t> smoothed;
    hls::stream<uint8_t> to_dx;
    hls::stream<uint8_t> to_dy;
    hls::stream<int16_t> diff;
    hls::stream<int16_t> dx;
    hls::stream<int16_t> dy;
    hls::stream<int16_t> dt;
    hls::stream<int16_t> ix;
    hls::stream<int16_t> iy;
    hls::stream<int16_t> it;
    hls::stream<int16_t> ixx;
    hls::stream<int16_t> ixy;
    hls::stream<int16_t> iyy;
    hls::stream<int16_t> ixt;
    hls::stream<int16_t> iyt;
    hls::stream<int16_t> a;
    hls::stream<int16_t> b;
    hls::stream<int16_t> c;
    hls::stream<int16_t> d;
    hls::stream<int16_t> e;
#pragma HLS STREAM variable=to_smoothing depth=DEPTH
#pragma HLS STREAM variable=to_difference depth=DEPTH
#pragma HLS STREAM variable=previous depth=DEPTH
#pragma HLS STREAM variable=smoothed depth=DEPTH
#pragma HLS STREAM variable=to_dx depth=DEPTH
#pragma HLS STREAM variable=to_dy depth=DEPTH
#pragma HLS STREAM variable=diff depth=DEPTH
#pragma HLS STREAM variable=dx depth=DEPTH
#pragma HLS STREAM variable=dy depth=DEPTH
#pragma HLS STREAM variable=dt depth=DEPTH
#pragma HLS STREAM variable=ix depth=DEPTH
#pragma HLS STREAM variable=iy depth=DEPTH
#pragma HLS STREAM variable=it depth=DEPTH
#pragma HLS STREAM variable=ixx depth=DEPTH
#pragma HLS STREAM variable=ixy depth=DEPTH
#pragma HLS STREAM variable=iyy depth=DEPTH
#pragma HLS STREAM variable=ixt depth=DEPTH
#pragma HLS STREAM variable=iyt depth=DEPTH
#pragma HLS STREAM variable=a depth=DEPTH
#pragma HLS STREAM variable=b depth=DEPTH
#pragma HLS STREAM variable=c depth=DEPTH
#pragma HLS STREAM variable=d depth=DEPTH
#pragma HLS STREAM variable=e depth=DEPTH

    lucas_kanade::make_coefficients(d5, p5, h_dx, h_dy, h_image, h_time);
    lucas_kanade::read_images<ROWS, COLS>(image, delayed, to_smoothing, to_difference,
                                          previous);

    // Spatial gradients of the smoothed image.
    lucas_kanade::window_filter<ROWS, COLS, 5, 5, 65536>(to_smoothing, smoothed, h_image);
    lucas_kanade::duplicate<SIZE>(smoothed, to_dx, to_dy);
    lucas_kanade::window_filter<ROWS, COLS, 1, 5, 1>(to_dx, dx, h_dx);
    lucas_kanade::window_filter<ROWS, COLS, 5, 1, 1>(to_dy, dy, h_dy);

    // Smoothed temporal difference.
    lucas_kanade::difference<SIZE>(to_difference, previous, diff);
    lucas_kanade::window_filter<ROWS, COLS, 5, 5, 1>(diff, dt, h_time);

    lucas_kanade::products<SIZE>(dx, dy, dt, ix, iy, it, ixx, ixy, iyy, ixt, iyt);
    lucas_kanade::average<ROWS, COLS>(ixx, a);
    lucas_kanade::average<ROWS, COLS>(ixy, b);
    lucas_kanade::average<ROWS, COLS>(iyy, c);
    lucas_kanade::average<ROWS, COLS>(ixt, d);
    lucas_kanade::average<ROWS, COLS>(iyt, e);
    lucas_kanade::solve<SIZE>(a, b, c, d, e, ix, iy, it, vx, vy);
}
