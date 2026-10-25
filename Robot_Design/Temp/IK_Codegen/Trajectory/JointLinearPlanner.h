/*
 * File: JointLinearPlanner.h
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:18
 */

#ifndef JOINTLINEARPLANNER_H
#define JOINTLINEARPLANNER_H

/* Include Files */
#include <stddef.h>
#include <stdlib.h>
#include "rtwtypes.h"
#include "JointLinearPlanner_types.h"

/* Function Declarations */
extern void JointLinearPlanner(const double q_goal[14], const double q_goal_ik
  [14], const double q_real[14], const double dq_real[14], const double
  velocity_limit[14], double Ts, double command_mode, double chain_selection,
  const double chain_axis_map[28], unsigned int apply_sequence, boolean_T
  controller_enable, double q_ref[14], double dq_ref[14], double ddq_ref[14]);
extern void JointLinearPlanner_init(void);
extern void c_plannedVelocityLimit_not_empt(void);
extern void destination_not_empty_init(void);
extern void lastApply_not_empty_init(void);
extern void lastReference_not_empty_init(void);
extern void origin_not_empty_init(void);
extern void previousSafety_not_empty_init(void);

#endif

/*
 * File trailer for JointLinearPlanner.h
 *
 * [EOF]
 */
