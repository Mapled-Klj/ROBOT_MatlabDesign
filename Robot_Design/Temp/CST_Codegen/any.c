/*
 * File: any.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 28-Oct-2026 12:48:33
 */

/* Include Files */
#include "rt_nonfinite.h"
#include "ControlLawStep.h"
#include "any.h"

/* Function Definitions */

/*
 * Arguments    : const boolean_T x[6]
 * Return Type  : boolean_T
 */
boolean_T any(const boolean_T x[6])
{
  boolean_T y;
  int k;
  boolean_T exitg1;
  y = false;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 6)) {
    if (x[k]) {
      y = true;
      exitg1 = true;
    } else {
      k++;
    }
  }

  return y;
}

/*
 * File trailer for any.c
 *
 * [EOF]
 */
