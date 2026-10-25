/*
 * File: _coder_IKSolver_api.h
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:07
 */

#ifndef _CODER_IKSOLVER_API_H
#define _CODER_IKSOLVER_API_H

/* Include Files */
#include "tmwtypes.h"
#include "mex.h"
#include "emlrt.h"
#include <stddef.h>
#include <stdlib.h>
#include "_coder_IKSolver_api.h"

/* Variable Declarations */
extern emlrtCTX emlrtRootTLSGlobal;
extern emlrtContext emlrtContextGlobal;

/* Function Declarations */
extern void IKSolver(real_T packedInput[30], real_T pathJointCount[2], real_T
                     pathData[220], real_T qLower[14], real_T qUpper[14],
                     uint16_T maxIterations, real_T damping, real_T
                     positionTolerance, real_T orientationTolerance, real_T
                     maxJointStep, real_T qGoal[14], boolean_T *success, real_T *
                     positionResidual, real_T *orientationResidual);
extern void IKSolver_api(const mxArray * const prhs[10], int32_T nlhs, const
  mxArray *plhs[4]);
extern void IKSolver_atexit(void);
extern void IKSolver_initialize(void);
extern void IKSolver_terminate(void);
extern void IKSolver_xil_terminate(void);

#endif

/*
 * File trailer for _coder_IKSolver_api.h
 *
 * [EOF]
 */
