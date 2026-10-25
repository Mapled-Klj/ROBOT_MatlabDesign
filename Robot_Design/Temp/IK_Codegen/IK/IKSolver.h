/*
 * File: IKSolver.h
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:07
 */

#ifndef IKSOLVER_H
#define IKSOLVER_H

/* Include Files */
#include <stddef.h>
#include <stdlib.h>
#include "rtwtypes.h"
#include "IKSolver_types.h"

/* Function Declarations */
extern void IKSolver(const double packedInput[30], const double pathJointCount[2],
                     const double pathData[220], const double qLower[14], const
                     double qUpper[14], unsigned short maxIterations, double
                     damping, double positionTolerance, double
                     orientationTolerance, double maxJointStep, double qGoal[14],
                     boolean_T *success, double *positionResidual, double
                     *orientationResidual);
extern void IKSolver_init(void);
extern void cachedLower_not_empty_init(void);
extern void cachedPath_not_empty_init(void);
extern void cachedUpper_not_empty_init(void);

#endif

/*
 * File trailer for IKSolver.h
 *
 * [EOF]
 */
