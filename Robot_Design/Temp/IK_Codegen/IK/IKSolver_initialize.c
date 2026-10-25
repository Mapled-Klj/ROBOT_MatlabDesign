/*
 * File: IKSolver_initialize.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:07
 */

/* Include Files */
#include "rt_nonfinite.h"
#include "IKSolver.h"
#include "IKSolver_initialize.h"

/* Function Definitions */

/*
 * Arguments    : void
 * Return Type  : void
 */
void IKSolver_initialize(void)
{
  rt_InitInfAndNaN(8U);
  cachedUpper_not_empty_init();
  cachedLower_not_empty_init();
  cachedPath_not_empty_init();
  IKSolver_init();
}

/*
 * File trailer for IKSolver_initialize.c
 *
 * [EOF]
 */
