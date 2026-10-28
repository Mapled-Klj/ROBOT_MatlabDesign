/*
 * File: ControlLawStep.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 28-Oct-2026 12:48:33
 */

/* Include Files */
#include <math.h>
#include "rt_nonfinite.h"
#include "ControlLawStep.h"
#include "all.h"
#include "isfinite.h"
#include "any.h"

/* Variable Definitions */
static boolean_T armed;
static boolean_T armed_not_empty;
static double stopPosition[6];
static unsigned int lastApply;
static boolean_T previousSafety;
static boolean_T hasExecuted;
static boolean_T selected[6];
static unsigned char phase[6];
static double tauLast[6];
static double initialTau[6];
static double elapsed[6];
static boolean_T blocked[6];

/* Function Definitions */

/*
 * CONTROLLAWSTEP CSP/impedance, measured-torque takeover and Safety.
 * Arguments    : const double q_ref[6]
 *                const double dq_ref[6]
 *                const double ddq_ref[6]
 *                const double q_real[6]
 *                const double dq_real[6]
 *                const double ddq_real[6]
 *                const double tau_real[6]
 *                unsigned char run_mode
 *                signed char operation_mode
 *                boolean_T controller_enable
 *                unsigned int apply_sequence
 *                const boolean_T cst_selection[6]
 *                const signed char mode_real[6]
 *                const double gravity_tau[6]
 *                boolean_T gravity_valid
 *                const double cst_parameters[30]
 *                const double cst_settings[2]
 *                double Ts
 *                double q_cmd[6]
 *                double tau_cmd[6]
 *                signed char operation_mode_cmd[6]
 *                unsigned char cst_state[6]
 * Return Type  : void
 */
void ControlLawStep(const double q_ref[6], const double dq_ref[6], const double
                    ddq_ref[6], const double q_real[6], const double dq_real[6],
                    const double ddq_real[6], const double tau_real[6], unsigned
                    char run_mode, signed char operation_mode, boolean_T
                    controller_enable, unsigned int apply_sequence, const
                    boolean_T cst_selection[6], const signed char mode_real[6],
                    const double gravity_tau[6], boolean_T gravity_valid, const
                    double cst_parameters[30], const double cst_settings[2],
                    double Ts, double q_cmd[6], double tau_cmd[6], signed char
                    operation_mode_cmd[6], unsigned char cst_state[6])
{
  boolean_T applyRequested;
  int i;
  boolean_T requestedCst;
  boolean_T configValid;
  boolean_T bv0[6];
  int k;
  boolean_T bv1[6];
  boolean_T bv2[6];
  boolean_T bv3[6];
  boolean_T guard1 = false;
  boolean_T y;
  boolean_T bv4[5];
  boolean_T guard2 = false;
  boolean_T bv5[5];
  boolean_T bv6[2];
  boolean_T exitg1;
  double impedance;
  double maxval;
  double b_cst_parameters;
  double s;
  double c_cst_parameters;
  double delta;
  double varargin_1;
  (void)dq_ref;
  (void)ddq_ref;
  (void)ddq_real;
  (void)run_mode;

  /*  Numeric rows: [Kp Kd physicalTorqueLimit torqueRate impedanceTorqueLimit]. */
  /*  Settings: [blend time; mode confirmation timeout], seconds. */
  /*  State: 0=CSP, 1=await CST, 2=blend, 3=CST, 4=return CSP, 5=rejected. */
  /*  Legacy 11-input calls remain CSP-only; CST timing always uses input Ts. */
  if (!armed_not_empty) {
    armed_not_empty = true;
    for (i = 0; i < 6; i++) {
      stopPosition[i] = q_real[i];
    }

    lastApply = apply_sequence;
    previousSafety = controller_enable;
  }

  applyRequested = (apply_sequence != lastApply);
  lastApply = apply_sequence;
  requestedCst = (operation_mode == 10);
  if ((!requestedCst) && any(selected) && (!applyRequested)) {
    armed = false;
    for (i = 0; i < 6; i++) {
      selected[i] = false;
      stopPosition[i] = q_real[i];
    }
  }

  if (gravity_valid && b_isfinite(Ts) && (Ts > 0.0)) {
    c_isfinite(gravity_tau, bv0);
    if (all(bv0)) {
      c_isfinite(q_real, bv1);
      if (all(bv1)) {
        c_isfinite(dq_real, bv2);
        if (all(bv2)) {
          c_isfinite(tau_real, bv3);
          if (all(bv3)) {
            d_isfinite(cst_settings, bv6);
            if (b_all(bv6)) {
              y = true;
              k = 0;
              exitg1 = false;
              while ((!exitg1) && (k < 2)) {
                if (!(cst_settings[k] > 0.0)) {
                  y = false;
                  exitg1 = true;
                } else {
                  k++;
                }
              }

              if (y) {
                configValid = true;
              } else {
                configValid = false;
              }
            } else {
              configValid = false;
            }
          } else {
            configValid = false;
          }
        } else {
          configValid = false;
        }
      } else {
        configValid = false;
      }
    } else {
      configValid = false;
    }
  } else {
    configValid = false;
  }

  for (k = 0; k < 6; k++) {
    if (configValid) {
      for (i = 0; i < 5; i++) {
        bv4[i] = !rtIsInf(cst_parameters[k + 6 * i]);
        bv5[i] = !rtIsNaN(cst_parameters[k + 6 * i]);
      }

      y = true;
      i = 0;
      exitg1 = false;
      while ((!exitg1) && (i < 5)) {
        if (!(bv4[i] && bv5[i])) {
          y = false;
          exitg1 = true;
        } else {
          i++;
        }
      }

      if (y && (cst_parameters[k] >= 0.0) && (cst_parameters[6 + k] >= 0.0) &&
          (cst_parameters[12 + k] > 0.0) && (cst_parameters[18 + k] > 0.0) &&
          (cst_parameters[24 + k] > 0.0)) {
        configValid = true;
      } else {
        configValid = false;
      }
    } else {
      configValid = false;
    }
  }

  if (!controller_enable) {
    if (previousSafety || armed) {
      for (i = 0; i < 6; i++) {
        stopPosition[i] = q_real[i];
      }
    }

    armed = false;
    for (i = 0; i < 6; i++) {
      selected[i] = false;
    }
  } else if (!previousSafety) {
    /*  Clear never executes a stale or simultaneous Apply. */
    armed = false;
    for (i = 0; i < 6; i++) {
      selected[i] = false;
    }
  } else {
    if (applyRequested) {
      guard1 = false;
      guard2 = false;
      if (!requestedCst) {
        y = false;
        k = 0;
        exitg1 = false;
        while ((!exitg1) && (k < 6)) {
          if (mode_real[k] == 10) {
            y = true;
            exitg1 = true;
          } else {
            k++;
          }
        }

        if (y) {
          /*  Do not resume an old/new position trajectory before CSP feedback. */
          armed = false;
          for (i = 0; i < 6; i++) {
            selected[i] = false;
            stopPosition[i] = q_real[i];
          }
        } else {
          guard2 = true;
        }
      } else {
        guard2 = true;
      }

      if (guard2) {
        if (requestedCst) {
          if (configValid) {
            y = false;
            k = 0;
            exitg1 = false;
            while ((!exitg1) && (k < 6)) {
              if (cst_selection[k]) {
                y = true;
                exitg1 = true;
              } else {
                k++;
              }
            }

            if (y) {
              armed = true;
              hasExecuted = true;
              for (k = 0; k < 6; k++) {
                stopPosition[k] = q_real[k];
                selected[k] = cst_selection[k];
                if (mode_real[k] == 8) {
                  blocked[k] = false;
                }
              }
            } else {
              guard1 = true;
            }
          } else {
            guard1 = true;
          }
        } else {
          armed = true;
          hasExecuted = true;
          for (i = 0; i < 6; i++) {
            selected[i] = false;
          }
        }
      }

      if (guard1) {
        armed = false;
        for (k = 0; k < 6; k++) {
          selected[k] = false;
          stopPosition[k] = q_real[k];
          if (cst_selection[k]) {
            blocked[k] = true;
          }
        }
      }
    }
  }

  previousSafety = controller_enable;
  if (controller_enable && (!hasExecuted) && (!armed)) {
    for (i = 0; i < 6; i++) {
      stopPosition[i] = q_real[i];
    }
  }

  for (i = 0; i < 6; i++) {
    q_cmd[i] = stopPosition[i];
  }

  if (controller_enable && armed && (!requestedCst)) {
    for (i = 0; i < 6; i++) {
      q_cmd[i] = q_ref[i];
    }
  }

  for (k = 0; k < 6; k++) {
    impedance = 0.0;
    operation_mode_cmd[k] = 8;
    if (controller_enable && armed && requestedCst && selected[k] && configValid
        && (!blocked[k])) {
      applyRequested = true;
    } else {
      applyRequested = false;
    }

    if (applyRequested && (phase[k] == 4)) {
      if (mode_real[k] == 8) {
        phase[k] = 0U;
      } else {
        applyRequested = false;
      }
    }

    if (applyRequested && (phase[k] == 0)) {
      if ((mode_real[k] == 8) && (fabs(tau_real[k]) <= cst_parameters[12 + k]))
      {
        initialTau[k] = tau_real[k];
        tauLast[k] = tau_real[k];
        elapsed[k] = 0.0;
        phase[k] = 1U;
      } else {
        blocked[k] = true;
        applyRequested = false;
      }
    }

    if (applyRequested) {
      operation_mode_cmd[k] = 10;
      if (phase[k] == 1) {
        if (mode_real[k] == 8) {
          if (fabs(tau_real[k]) <= cst_parameters[12 + k]) {
            initialTau[k] = tau_real[k];
            tauLast[k] = tau_real[k];
          } else {
            blocked[k] = true;
            applyRequested = false;
          }
        }

        impedance = initialTau[k];
        if (mode_real[k] == 10) {
          phase[k] = 2U;
          elapsed[k] = 0.0;
        } else {
          elapsed[k] += Ts;
          if (elapsed[k] >= cst_settings[1]) {
            blocked[k] = true;
            applyRequested = false;
          }
        }
      } else if (mode_real[k] != 10) {
        blocked[k] = true;
        applyRequested = false;
      } else {
        impedance = cst_parameters[k] * (stopPosition[k] - q_real[k]) -
          cst_parameters[6 + k] * dq_real[k];
        if ((-cst_parameters[24 + k] > impedance) || rtIsNaN(impedance)) {
          maxval = -cst_parameters[24 + k];
        } else {
          maxval = impedance;
        }

        if ((cst_parameters[24 + k] < maxval) || rtIsNaN(maxval)) {
          b_cst_parameters = cst_parameters[24 + k];
        } else {
          b_cst_parameters = maxval;
        }

        impedance = gravity_tau[k] + b_cst_parameters;
        if ((-cst_parameters[12 + k] > impedance) || rtIsNaN(impedance)) {
          maxval = -cst_parameters[12 + k];
        } else {
          maxval = impedance;
        }

        impedance = elapsed[k] + Ts;
        if ((cst_settings[0] < impedance) || rtIsNaN(impedance)) {
          elapsed[k] = cst_settings[0];
        } else {
          elapsed[k] = impedance;
        }

        if (elapsed[k] >= cst_settings[0] - Ts * 1.0E-6) {
          elapsed[k] = cst_settings[0];
        }

        s = elapsed[k] / cst_settings[0];
        impedance = s * s * s * (10.0 + s * (-15.0 + 6.0 * s));
        if ((cst_parameters[12 + k] < maxval) || rtIsNaN(maxval)) {
          c_cst_parameters = cst_parameters[12 + k];
        } else {
          c_cst_parameters = maxval;
        }

        impedance = (1.0 - impedance) * initialTau[k] + impedance *
          c_cst_parameters;
        delta = cst_parameters[18 + k] * Ts;
        varargin_1 = tauLast[k] - delta;
        if ((varargin_1 > impedance) || rtIsNaN(impedance)) {
          maxval = varargin_1;
        } else {
          maxval = impedance;
        }

        varargin_1 = tauLast[k] + delta;
        if ((varargin_1 < maxval) || rtIsNaN(maxval)) {
          impedance = varargin_1;
        } else {
          impedance = maxval;
        }

        if ((-cst_parameters[12 + k] > impedance) || rtIsNaN(impedance)) {
          maxval = -cst_parameters[12 + k];
        } else {
          maxval = impedance;
        }

        if ((cst_parameters[12 + k] < maxval) || rtIsNaN(maxval)) {
          impedance = cst_parameters[12 + k];
        } else {
          impedance = maxval;
        }

        if (s >= 1.0) {
          phase[k] = 3U;
        }
      }
    }

    if (!applyRequested) {
      operation_mode_cmd[k] = 8;
      if (mode_real[k] == 10) {
        /*  Preserve bounded support torque until the drive confirms CSP. */
        if (phase[k] == 0) {
          tauLast[k] = tau_real[k];
        }

        if ((cst_parameters[12 + k] > 0.0) && ((!rtIsInf(tauLast[k])) &&
             (!rtIsNaN(tauLast[k])))) {
          if ((-cst_parameters[12 + k] > tauLast[k]) || rtIsNaN(tauLast[k])) {
            maxval = -cst_parameters[12 + k];
          } else {
            maxval = tauLast[k];
          }

          if ((cst_parameters[12 + k] < maxval) || rtIsNaN(maxval)) {
            impedance = cst_parameters[12 + k];
          } else {
            impedance = maxval;
          }
        }

        phase[k] = 4U;
      } else {
        impedance = 0.0;
        phase[k] = 0U;
      }
    }

    tauLast[k] = impedance;
    cst_state[k] = phase[k];
    if (blocked[k] && (phase[k] == 0)) {
      cst_state[k] = 5U;
    }

    tau_cmd[k] = impedance;
  }
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void ControlLawStep_init(void)
{
  int i;
  for (i = 0; i < 6; i++) {
    selected[i] = false;
    phase[i] = 0U;
    tauLast[i] = 0.0;
    initialTau[i] = 0.0;
    elapsed[i] = 0.0;
    blocked[i] = false;
  }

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
