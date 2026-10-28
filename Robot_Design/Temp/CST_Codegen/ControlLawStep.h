/*
 * File: ControlLawStep.h
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 28-Oct-2026 12:48:33
 */

#ifndef CONTROLLAWSTEP_H
#define CONTROLLAWSTEP_H

/* Include Files */
#include <stddef.h>
#include <stdlib.h>
#include "rtwtypes.h"
#include "ControlLawStep_types.h"

/* Function Declarations */
extern void ControlLawStep(const double q_ref[6], const double dq_ref[6], const
  double ddq_ref[6], const double q_real[6], const double dq_real[6], const
  double ddq_real[6], const double tau_real[6], unsigned char run_mode, signed
  char operation_mode, boolean_T controller_enable, unsigned int apply_sequence,
  const boolean_T cst_selection[6], const signed char mode_real[6], const double
  gravity_tau[6], boolean_T gravity_valid, const double cst_parameters[30],
  const double cst_settings[2], double Ts, double q_cmd[6], double tau_cmd[6],
  signed char operation_mode_cmd[6], unsigned char cst_state[6]);
extern void ControlLawStep_init(void);
extern void armed_not_empty_init(void);

#endif

/*
 * File trailer for ControlLawStep.h
 *
 * [EOF]
 */
