/*
 * File: JointLinearPlanner_initialize.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:18
 */

/* Include Files */
#include "rt_nonfinite.h"
#include "JointLinearPlanner.h"
#include "JointLinearPlanner_initialize.h"

/* Function Definitions */

/*
 * Arguments    : void
 * Return Type  : void
 */
void JointLinearPlanner_initialize(void)
{
  rt_InitInfAndNaN(8U);
  c_plannedVelocityLimit_not_empt();
  lastReference_not_empty_init();
  destination_not_empty_init();
  origin_not_empty_init();
  previousSafety_not_empty_init();
  lastApply_not_empty_init();
  JointLinearPlanner_init();
}

/*
 * File trailer for JointLinearPlanner_initialize.c
 *
 * [EOF]
 */
