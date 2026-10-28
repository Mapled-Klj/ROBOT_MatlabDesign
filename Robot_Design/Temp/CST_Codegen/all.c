/*
 * File: all.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 28-Oct-2026 12:48:33
 */

/* Include Files */
#include "rt_nonfinite.h"
#include "ControlLawStep.h"
#include "all.h"

/* Function Definitions */

/*
 * Arguments    : const boolean_T x[6]
 * Return Type  : boolean_T
 */
boolean_T all(const boolean_T x[6])
{
  boolean_T y;
  int k;
  boolean_T exitg1;
  y = true;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 6)) {
    if (!x[k]) {
      y = false;
      exitg1 = true;
    } else {
      k++;
    }
  }

  return y;
}

/*
 * Arguments    : const boolean_T x[2]
 * Return Type  : boolean_T
 */
boolean_T b_all(const boolean_T x[2])
{
  boolean_T y;
  int k;
  boolean_T exitg1;
  y = true;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 2)) {
    if (!x[k]) {
      y = false;
      exitg1 = true;
    } else {
      k++;
    }
  }

  return y;
}

/*
 * File trailer for all.c
 *
 * [EOF]
 */
