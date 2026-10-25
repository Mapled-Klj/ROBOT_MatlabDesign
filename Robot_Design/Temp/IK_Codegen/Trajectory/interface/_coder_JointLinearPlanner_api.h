/*
 * File: _coder_JointLinearPlanner_api.h
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:18
 */

#ifndef _CODER_JOINTLINEARPLANNER_API_H
#define _CODER_JOINTLINEARPLANNER_API_H

/* Include Files */
#include "tmwtypes.h"
#include "mex.h"
#include "emlrt.h"
#include <stddef.h>
#include <stdlib.h>
#include "_coder_JointLinearPlanner_api.h"

/* Variable Declarations */
extern emlrtCTX emlrtRootTLSGlobal;
extern emlrtContext emlrtContextGlobal;

/* Function Declarations */
extern void JointLinearPlanner(real_T q_goal[14], real_T q_goal_ik[14], real_T
  q_real[14], real_T dq_real[14], real_T velocity_limit[14], real_T Ts, real_T
  command_mode, real_T chain_selection, real_T chain_axis_map[28], uint32_T
  apply_sequence, boolean_T controller_enable, real_T q_ref[14], real_T dq_ref
  [14], real_T ddq_ref[14]);
extern void JointLinearPlanner_api(const mxArray * const prhs[11], int32_T nlhs,
  const mxArray *plhs[3]);
extern void JointLinearPlanner_atexit(void);
extern void JointLinearPlanner_initialize(void);
extern void JointLinearPlanner_terminate(void);
extern void JointLinearPlanner_xil_terminate(void);

#endif

/*
 * File trailer for _coder_JointLinearPlanner_api.h
 *
 * [EOF]
 */
