/*
 * File: ControlLawStep_initialize.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:20
 */

/* Include Files */
#include "rt_nonfinite.h"
#include "ControlLawStep.h"
#include "ControlLawStep_initialize.h"

/* Function Definitions */

/*
 * Arguments    : void
 * Return Type  : void
 */
void ControlLawStep_initialize(void)
{
  rt_InitInfAndNaN(8U);
  armed_not_empty_init();
  ControlLawStep_init();
}

/*
 * File trailer for ControlLawStep_initialize.c
 *
 * [EOF]
 */
