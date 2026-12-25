#include "Vsystolic4.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>

static void tick(Vsystolic4 &d) { d.clk = 0; d.eval(); d.clk = 1; d.eval(); }

static int result(Vsystolic4 &d, int idx) {
  int v = 0;
  for (int k = 0; k < 20; k++) {
    int bit = 20 * idx + k;
    v |= ((d.c_flat[bit / 32] >> (bit % 32)) & 1) << k;
  }
  return (v & 0x80000) ? v - 0x100000 : v;
}

// Runs one multiplication. Returns the number of wrong results.
static int run(Vsystolic4 &d, int A[4][4], int B[4][4], int &macs, int &skips, FILE *tr) {
  d.rst = 1; d.va_left = 0; d.vb_top = 0; d.a_left = 0; d.b_top = 0; tick(d); d.rst = 0;
  for (int t = 0; t < 10; t++) {
    unsigned al = 0, bt = 0, va = 0, vb = 0;
    for (int i = 0; i < 4; i++) {
      int k = t - i;                       // skewed input
      if (k < 0 || k > 3) continue;
      al |= (A[i][k] & 0xFF) << (8 * i); va |= 1u << i;
      bt |= (B[k][i] & 0xFF) << (8 * i); vb |= 1u << i;
    }
    d.clk = 0; d.a_left = al; d.b_top = bt; d.va_left = va; d.vb_top = vb; d.eval();
    int m = d.mac_map, s = d.skip_map;
    macs += __builtin_popcount(m); skips += __builtin_popcount(s);
    d.clk = 1; d.eval();
    if (tr) {
      fprintf(tr, "%d %d %d", t, m, s);
      for (int n = 0; n < 16; n++) fprintf(tr, " %d", result(d, n));
      fprintf(tr, "\n");
    }
  }
  int bad = 0;
  for (int i = 0; i < 4; i++)
    for (int j = 0; j < 4; j++) {
      int ref = 0;
      for (int k = 0; k < 4; k++) ref += A[i][k] * B[k][j];
      bad += result(d, 4 * i + j) != ref;
    }
  return bad;
}

static int rnd(int zero_pct) { return (rand() % 100 < zero_pct) ? 0 : (rand() % 256) - 128; }

int main(int argc, char **argv) {
  Verilated::commandArgs(argc, argv);
  Vsystolic4 d;
  int A[4][4], B[4][4], errors = 0;
  srand(1);

  // corner case: largest magnitude
  for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) A[i][j] = B[i][j] = -128;
  int m = 0, s = 0; errors += run(d, A, B, m, s, nullptr);

  FILE *csv = fopen("docs/sparsity.csv", "w");
  fprintf(csv, "zero_pct,skipped_pct\n");
  for (int z = 0; z <= 90; z += 10) {      // z = share of zeros in A and B
    int macs = 0, skips = 0;
    for (int n = 0; n < 1000; n++) {
      for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) { A[i][j] = rnd(z); B[i][j] = rnd(z); }
      errors += run(d, A, B, macs, skips, nullptr);
    }
    fprintf(csv, "%d,%.1f\n", z, 100.0 * skips / (macs + skips));
  }
  fclose(csv);

  // one example, recorded for the animation
  for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) { A[i][j] = rnd(50); B[i][j] = rnd(50); }
  FILE *tr = fopen("docs/trace.txt", "w");
  for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) fprintf(tr, "%d ", A[i][j]);
  for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) fprintf(tr, "%d ", B[i][j]);
  fprintf(tr, "\n");
  m = s = 0; errors += run(d, A, B, m, s, tr);
  fclose(tr);

  printf("tests: 10002, wrong results: %d\n", errors);
  return errors != 0;
}
