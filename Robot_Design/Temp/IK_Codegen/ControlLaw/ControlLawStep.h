/*
 * File: ControlLawStep.h
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:20
 */

#ifndef CONTROLLAWSTEP_H
#define CONTROLLAWSTEP_H

/* Include Files */
#include <stddef.h>
#include <stdlib.h>
#include "rtwtypes.h"
#include "ControlLawStep_types.h"

/* Function Declarations */
extern void ControlLawStep(const double q_ref[14], const double dq_ref[14],
  const double ddq_ref[14], const double q_real[14], const double dq_real[14],
  const double ddq_real[14], const double tau_real[14], unsigned char run_mode,
  signed char operation_mode, boolean_T controller_enable, unsigned int
  apply_sequence, double q_cmd[14], double tau_cmd[14], signed char
  *operation_mode_cmd);
extern void ControlLawStep_init(void);
extern void armed_not_empty_init(void);

#endif

/*
 * File trailer for ControlLawStep.h
 *
 * [EOF]
 */
