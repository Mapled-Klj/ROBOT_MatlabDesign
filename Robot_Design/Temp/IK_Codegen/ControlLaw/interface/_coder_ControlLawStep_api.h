/*
 * File: _coder_ControlLawStep_api.h
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:20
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
extern void ControlLawStep(real_T q_ref[14], real_T dq_ref[14], real_T ddq_ref
  [14], real_T q_real[14], real_T dq_real[14], real_T ddq_real[14], real_T
  tau_real[14], uint8_T run_mode, int8_T operation_mode, boolean_T
  controller_enable, uint32_T apply_sequence, real_T q_cmd[14], real_T tau_cmd
  [14], int8_T *operation_mode_cmd);
extern void ControlLawStep_api(const mxArray * const prhs[11], int32_T nlhs,
  const mxArray *plhs[3]);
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
