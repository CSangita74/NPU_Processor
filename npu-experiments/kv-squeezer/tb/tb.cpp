#include "Vkv_top.h"
#include "verilated.h"
#include <cmath>
#include <cstdio>
#include <random>

static int sx(unsigned v) { return (v & 0x80000) ? (int)v - 0x100000 : (int)v; }
static int clip(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

// Compress 16 values: smallest shift for which all fit in 4 bits
static int compress(const int *x, int *m) {
  for (int s = 0;; s++) {
    bool fits = true;
    for (int i = 0; i < 16; i++) {
      int r = (int)std::floor(x[i] / double(1 << s) + 0.5);
      if ((r > 7 || r < -8) && s < 4) fits = false;
      m[i] = clip(r, -8, 7);
    }
    if (fits) return s;
  }
}

int main(int argc, char **argv) {
  Verilated::commandArgs(argc, argv);
  Vkv_top d;
  std::mt19937 g(1);
  std::normal_distribution<double> n(0, 1);
  int bad = 0;
  const int N = 20000;
  FILE *f = fopen("docs/error.csv", "w");
  fprintf(f, "data,error_pct\n");
  for (int outliers = 0; outliers <= 1; outliers++) {
    double err = 0, ref2 = 0;
    for (int t = 0; t < N; t++) {
      int q[16], k[16], m[16];
      for (int i = 0; i < 16; i++) {
        q[i] = clip((int)std::lround(n(g) * 32), -128, 127);
        k[i] = clip((int)std::lround(n(g) * (outliers ? 8 : 32)), -128, 127);
      }
      if (outliers) k[g() % 16] = (g() & 1) ? 127 : -128;
      int s = compress(k, m);
      for (int w = 0; w < 4; w++) { d.q[w] = 0; d.kv[w] = 0; }
      d.m = 0;
      for (int i = 0; i < 16; i++) {
        d.q[i / 4]  |= (unsigned)(q[i] & 0xFF) << (8 * (i % 4));
        d.kv[i / 4] |= (unsigned)(k[i] & 0xFF) << (8 * (i % 4));
        d.m         |= (unsigned long long)(m[i] & 0xF) << (4 * i);
      }
      d.s = s;
      d.clk = 0; d.eval(); d.clk = 1; d.eval();
      int exact = 0, approx = 0;
      for (int i = 0; i < 16; i++) { exact += q[i] * k[i]; approx += q[i] * m[i] * (1 << s); }
      bad += sx(d.out_a) != exact || sx(d.out_b) != approx || sx(d.out_c) != approx;
      err += std::pow(sx(d.out_c) - exact, 2.0);
      ref2 += std::pow((double)exact, 2.0);
    }
    fprintf(f, "%s,%.2f\n", outliers ? "with_outliers" : "normal", 100 * std::sqrt(err / ref2));
  }
  fclose(f);
  printf("tests: %d, hardware mismatches: %d\n", 2 * N, bad);
  return bad != 0;
}
