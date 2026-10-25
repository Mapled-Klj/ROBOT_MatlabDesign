/*
 * File: ControlLawStep.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:20
 */

/* Include Files */
#include <string.h>
#include "rt_nonfinite.h"
#include "ControlLawStep.h"

/* Variable Definitions */
static boolean_T armed;
static boolean_T armed_not_empty;
static double stopPosition[14];
static unsigned int lastApply;
static boolean_T previousSafety;
static boolean_T hasExecuted;

/* Function Definitions */

/*
 * CONTROLLAWSTEP Own motion re-arming, stop-position memory and mode selection.
 * Arguments    : const double q_ref[14]
 *                const double dq_ref[14]
 *                const double ddq_ref[14]
 *                const double q_real[14]
 *                const double dq_real[14]
 *                const double ddq_real[14]
 *                const double tau_real[14]
 *                unsigned char run_mode
 *                signed char operation_mode
 *                boolean_T controller_enable
 *                unsigned int apply_sequence
 *                double q_cmd[14]
 *                double tau_cmd[14]
 *                signed char *operation_mode_cmd
 * Return Type  : void
 */
void ControlLawStep(const double q_ref[14], const double dq_ref[14], const
                    double ddq_ref[14], const double q_real[14], const double
                    dq_real[14], const double ddq_real[14], const double
                    tau_real[14], unsigned char run_mode, signed char
                    operation_mode, boolean_T controller_enable, unsigned int
                    apply_sequence, double q_cmd[14], double tau_cmd[14], signed
                    char *operation_mode_cmd)
{
  boolean_T applyRequested;
  (void)dq_ref;
  (void)ddq_ref;
  (void)dq_real;
  (void)ddq_real;
  (void)tau_real;
  (void)run_mode;

  /*  Application sends a requested mode. Controller sends the effective mode */
  /*  to Interface. Safety supplies only a Boolean permission. Hardware torque */
  /*  control remains reserved. CSP uses the same reference on both backends. */
  if (!armed_not_empty) {
    armed_not_empty = true;
    memcpy(&stopPosition[0], &q_real[0], 14U * sizeof(double));
    lastApply = apply_sequence;
    previousSafety = controller_enable;
  }

  applyRequested = (apply_sequence != lastApply);
  lastApply = apply_sequence;
  if (!controller_enable) {
    if (previousSafety || armed) {
      memcpy(&stopPosition[0], &q_real[0], 14U * sizeof(double));
    }

    armed = false;
  } else if (!previousSafety) {
    /*  Clear grants permission but never executes a stale or simultaneous Apply. */
    armed = false;
  } else {
    if (applyRequested) {
      armed = true;
      hasExecuted = true;
    }
  }

  previousSafety = controller_enable;
  memset(&tau_cmd[0], 0, 14U * sizeof(double));
  if ((!controller_enable) || (!armed)) {
    if (controller_enable && (!hasExecuted)) {
      /*  Track startup feedback until first Apply; never command stored zero. */
      memcpy(&stopPosition[0], &q_real[0], 14U * sizeof(double));
    }

    memcpy(&q_cmd[0], &stopPosition[0], 14U * sizeof(double));
    *operation_mode_cmd = 8;
  } else {
    *operation_mode_cmd = operation_mode;
    memcpy(&q_cmd[0], &q_real[0], 14U * sizeof(double));
    if (operation_mode == 8) {
      memcpy(&q_cmd[0], &q_ref[0], 14U * sizeof(double));
    }

    /*  Preserve the common Controller boundary for later control-law algorithms. */
  }
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void ControlLawStep_init(void)
{
  armed = false;
  hasExecuted = false;
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void armed_not_empty_init(void)
{
  armed_not_empty = false;
}

/*
 * File trailer for ControlLawStep.c
 *
 * [EOF]
 */
