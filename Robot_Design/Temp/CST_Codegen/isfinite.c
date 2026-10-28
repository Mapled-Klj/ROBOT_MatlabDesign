/*
 * File: isfinite.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 28-Oct-2026 12:48:33
 */

/* Include Files */
#include "rt_nonfinite.h"
#include "ControlLawStep.h"
#include "isfinite.h"

/* Function Definitions */

/*
 * Arguments    : double x
 * Return Type  : boolean_T
 */
boolean_T b_isfinite(double x)
{
  return (!rtIsInf(x)) && (!rtIsNaN(x));
}

/*
 * Arguments    : const double x[6]
 *                boolean_T b[6]
 * Return Type  : void
 */
void c_isfinite(const double x[6], boolean_T b[6])
{
  int i;
  for (i = 0; i < 6; i++) {
    b[i] = ((!rtIsInf(x[i])) && (!rtIsNaN(x[i])));
  }
}

/*
 * Arguments    : const double x[2]
 *                boolean_T b[2]
 * Return Type  : void
 */
void d_isfinite(const double x[2], boolean_T b[2])
{
  int i;
  for (i = 0; i < 2; i++) {
    b[i] = ((!rtIsInf(x[i])) && (!rtIsNaN(x[i])));
  }
}

/*
 * File trailer for isfinite.c
 *
 * [EOF]
 */
