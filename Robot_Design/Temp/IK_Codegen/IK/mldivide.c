/*
 * File: mldivide.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:07
 */

/* Include Files */
#include <math.h>
#include <string.h>
#include "rt_nonfinite.h"
#include "IKSolver.h"
#include "mldivide.h"

/* Function Definitions */

/*
 * Arguments    : const double A[36]
 *                double B[6]
 * Return Type  : void
 */
void mldivide(const double A[36], double B[6])
{
  double b_A[36];
  int i5;
  int j;
  signed char ipiv[6];
  int k;
  int c;
  int iy;
  int ix;
  double smax;
  int jy;
  double s;
  int ijA;
  memcpy(&b_A[0], &A[0], 36U * sizeof(double));
  for (i5 = 0; i5 < 6; i5++) {
    ipiv[i5] = (signed char)(1 + i5);
  }

  for (j = 0; j < 5; j++) {
    c = j * 7;
    iy = 0;
    ix = c;
    smax = fabs(b_A[c]);
    for (k = 2; k <= 6 - j; k++) {
      ix++;
      s = fabs(b_A[ix]);
      if (s > smax) {
        iy = k - 1;
        smax = s;
      }
    }

    if (b_A[c + iy] != 0.0) {
      if (iy != 0) {
        ipiv[j] = (signed char)((j + iy) + 1);
        ix = j;
        iy += j;
        for (k = 0; k < 6; k++) {
          smax = b_A[ix];
          b_A[ix] = b_A[iy];
          b_A[iy] = smax;
          ix += 6;
          iy += 6;
        }
      }

      i5 = (c - j) + 6;
      for (jy = c + 1; jy < i5; jy++) {
        b_A[jy] /= b_A[c];
      }
    }

    iy = c;
    jy = c + 6;
    for (k = 1; k <= 5 - j; k++) {
      smax = b_A[jy];
      if (b_A[jy] != 0.0) {
        ix = c + 1;
        i5 = (iy - j) + 12;
        for (ijA = 7 + iy; ijA < i5; ijA++) {
          b_A[ijA] += b_A[ix] * -smax;
          ix++;
        }
      }

      jy += 6;
      iy += 6;
    }

    if (ipiv[j] != j + 1) {
      smax = B[j];
      B[j] = B[ipiv[j] - 1];
      B[ipiv[j] - 1] = smax;
    }
  }

  for (k = 0; k < 6; k++) {
    iy = 6 * k;
    if (B[k] != 0.0) {
      for (jy = k + 1; jy + 1 < 7; jy++) {
        B[jy] -= B[k] * b_A[jy + iy];
      }
    }
  }

  for (k = 5; k >= 0; k--) {
    iy = 6 * k;
    if (B[k] != 0.0) {
      B[k] /= b_A[k + iy];
      for (jy = 0; jy < k; jy++) {
        B[jy] -= B[k] * b_A[jy + iy];
      }
    }
  }
}

/*
 * File trailer for mldivide.c
 *
 * [EOF]
 */
