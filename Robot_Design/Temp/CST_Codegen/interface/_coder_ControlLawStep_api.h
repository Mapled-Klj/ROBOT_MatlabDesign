/*
 * File: _coder_ControlLawStep_api.h
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 28-Oct-2026 12:48:33
 */

#ifndef _CODER_CONTROLLAWSTEP_API_H
#define _CODER_CONTROLLAWSTEP_API_H

/* Include Files */
#include "tmwtypes.h"
#include "mex.h"
#include "emlrt.h"
#include <stddef.h>
#include <stdlib.h>
#include "_coder_ControlLawStep_api.h"

/* Variable Declarations */
extern emlrtCTX emlrtRootTLSGlobal;
extern emlrtContext emlrtContextGlobal;

/* Function Declarations */
extern void ControlLawStep(real_T q_ref[6], real_T dq_ref[6], real_T ddq_ref[6],
  real_T q_real[6], real_T dq_real[6], real_T ddq_real[6], real_T tau_real[6],
  uint8_T run_mode, int8_T operation_mode, boolean_T controller_enable, uint32_T
  apply_sequence, boolean_T cst_selection[6], int8_T mode_real[6], real_T
  gravity_tau[6], boolean_T gravity_valid, real_T cst_parameters[30], real_T
  cst_settings[2], real_T Ts, real_T q_cmd[6], real_T tau_cmd[6], int8_T
  operation_mode_cmd[6], uint8_T cst_state[6]);
extern void ControlLawStep_api(const mxArray * const prhs[18], int32_T nlhs,
  const mxArray *plhs[4]);
extern void ControlLawStep_atexit(void);
extern void ControlLawStep_initialize(void);
extern void ControlLawStep_terminate(void);
extern void ControlLawStep_xil_terminate(void);

#endif

/*
 * File trailer for _coder_ControlLawStep_api.h
 *
 * [EOF]
 */
