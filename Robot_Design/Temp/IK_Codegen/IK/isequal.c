/*
 * File: isequal.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:07
 */

/* Include Files */
#include "rt_nonfinite.h"
#include "IKSolver.h"
#include "isequal.h"

/* Function Definitions */

/*
 * Arguments    : const double varargin_1[14]
 *                const double varargin_2[14]
 * Return Type  : boolean_T
 */
boolean_T b_isequal(const double varargin_1[14], const double varargin_2[14])
{
  boolean_T p;
  boolean_T b_p;
  int k;
  boolean_T exitg1;
  p = false;
  b_p = true;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 14)) {
    if (!(varargin_1[k] == varargin_2[k])) {
      b_p = false;
      exitg1 = true;
    } else {
      k++;
    }
  }

  if (b_p) {
    p = true;
  }

  return p;
}

/*
 * Arguments    : const double varargin_1[220]
 *                const double varargin_2[220]
 * Return Type  : boolean_T
 */
boolean_T isequal(const double varargin_1[220], const double varargin_2[220])
{
  boolean_T p;
  boolean_T b_p;
  int k;
  boolean_T exitg1;
  p = false;
  b_p = true;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 220)) {
    if (!(varargin_1[k] == varargin_2[k])) {
      b_p = false;
      exitg1 = true;
    } else {
      k++;
    }
  }

  if (b_p) {
    p = true;
  }

  return p;
}

/*
 * File trailer for isequal.c
 *
 * [EOF]
 */
