/*
 * File: JointLinearPlanner.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:18
 */

/* Include Files */
#include <math.h>
#include <string.h>
#include "rt_nonfinite.h"
#include "JointLinearPlanner.h"

/* Variable Definitions */
static boolean_T armed;
static unsigned int lastApply;
static boolean_T lastApply_not_empty;
static boolean_T previousSafety;
static boolean_T previousSafety_not_empty;
static double selectedChain;
static double origin[14];
static boolean_T origin_not_empty;
static double destination[14];
static boolean_T destination_not_empty;
static double duration;
static double elapsed;
static double lastReference[14];
static boolean_T lastReference_not_empty;
static double previousVelocity[14];
static double plannedVelocityLimit[14];
static boolean_T plannedVelocityLimit_not_empty;

/* Function Definitions */

/*
 * JOINTLINEARPLANNER Time-driven, synchronized joint-space interpolation.
 * Arguments    : const double q_goal[14]
 *                const double q_goal_ik[14]
 *                const double q_real[14]
 *                const double dq_real[14]
 *                const double velocity_limit[14]
 *                double Ts
 *                double command_mode
 *                double chain_selection
 *                const double chain_axis_map[28]
 *                unsigned int apply_sequence
 *                boolean_T controller_enable
 *                double q_ref[14]
 *                double dq_ref[14]
 *                double ddq_ref[14]
 * Return Type  : void
 */
void JointLinearPlanner(const double q_goal[14], const double q_goal_ik[14],
  const double q_real[14], const double dq_real[14], const double
  velocity_limit[14], double Ts, double command_mode, double chain_selection,
  const double chain_axis_map[28], unsigned int apply_sequence, boolean_T
  controller_enable, double q_ref[14], double dq_ref[14], double ddq_ref[14])
{
  int i;
  boolean_T applyRequested;
  boolean_T b;
  boolean_T guard1 = false;
  boolean_T b_guard1 = false;
  double requestedChain;
  double mode;
  boolean_T x[2];
  boolean_T exitg3;
  double target[14];
  double b_q_ref;
  int exitg1;
  int exitg2;
  (void)dq_real;

  /*  Apply captures measured q_real ONCE. Reference position/derivatives then */
  /*  advance using their own elapsed time, even when feedback updates slower. */
  /*  The common duration respects every selected joint's configured velocity. */
  /*  Safety clears the internal arm state; Clear alone never restarts motion. */
  /*  Modes 1/2 use joint/IK goals. Continuous Cartesian generation is reserved. */
  for (i = 0; i < 14; i++) {
    q_ref[i] = q_real[i];
    dq_ref[i] = 0.0;
    ddq_ref[i] = 0.0;
  }

  if (!lastApply_not_empty) {
    lastApply = apply_sequence;
    lastApply_not_empty = true;
  }

  if (!previousSafety_not_empty) {
    previousSafety = controller_enable;
    previousSafety_not_empty = true;
  }

  if (!origin_not_empty) {
    memcpy(&origin[0], &q_real[0], 14U * sizeof(double));
    origin_not_empty = true;
  }

  if (!destination_not_empty) {
    memcpy(&destination[0], &q_real[0], 14U * sizeof(double));
    destination_not_empty = true;
  }

  if (!lastReference_not_empty) {
    memcpy(&lastReference[0], &q_real[0], 14U * sizeof(double));
    lastReference_not_empty = true;
  }

  if (!plannedVelocityLimit_not_empty) {
    memcpy(&plannedVelocityLimit[0], &velocity_limit[0], 14U * sizeof(double));
    plannedVelocityLimit_not_empty = true;
  }

  applyRequested = (apply_sequence != lastApply);
  lastApply = apply_sequence;
  b = ((!rtIsInf(Ts)) && (!rtIsNaN(Ts)));
  if ((!b) || (Ts <= 0.0) || (!controller_enable) || (!previousSafety)) {
    armed = false;
    for (i = 0; i < 14; i++) {
      origin[i] = q_real[i];
      destination[i] = q_real[i];
      lastReference[i] = q_real[i];
      previousVelocity[i] = 0.0;
    }

    previousSafety = controller_enable;
  } else {
    previousSafety = true;
    guard1 = false;
    b_guard1 = false;
    if (applyRequested) {
      requestedChain = floor(chain_selection);
      mode = floor(command_mode);
      if ((requestedChain < 1.0) || (requestedChain > 2.0)) {
        armed = false;
      } else {
        for (i = 0; i < 2; i++) {
          x[i] = (mode == 1.0 + (double)i);
        }

        applyRequested = false;
        i = 0;
        exitg3 = false;
        while ((!exitg3) && (i < 2)) {
          if (x[i]) {
            applyRequested = true;
            exitg3 = true;
          } else {
            i++;
          }
        }

        if (!applyRequested) {
          armed = false;
        } else {
          if (mode == 1.0) {
            memcpy(&target[0], &q_goal[0], 14U * sizeof(double));
          } else {
            memcpy(&target[0], &q_goal_ik[0], 14U * sizeof(double));
          }

          selectedChain = requestedChain;
          duration = 0.0;
          elapsed = 0.0;
          for (i = 0; i < 14; i++) {
            origin[i] = q_real[i];
            destination[i] = q_real[i];
            lastReference[i] = q_real[i];
            previousVelocity[i] = 0.0;
            plannedVelocityLimit[i] = velocity_limit[i];
          }

          armed = true;
          i = 0;
          do {
            exitg2 = 0;
            if (i < 14) {
              if (chain_axis_map[i + 14 * ((int)selectedChain - 1)] == 0.0) {
                i++;
              } else if ((!((!rtIsInf(target[i])) && (!rtIsNaN(target[i])))) ||
                         (!((!rtIsInf(origin[i])) && (!rtIsNaN(origin[i])))) ||
                         (!((!rtIsInf(velocity_limit[i])) && (!rtIsNaN
                            (velocity_limit[i])))) || (velocity_limit[i] <= 0.0))
              {
                armed = false;
                exitg2 = 1;
              } else {
                destination[i] = target[i];
                requestedChain = fabs(target[i] - origin[i]) / velocity_limit[i];
                if (!((duration > requestedChain) || rtIsNaN(requestedChain))) {
                  duration = requestedChain;
                }

                i++;
              }
            } else {
              exitg2 = 2;
            }
          } while (exitg2 == 0);

          if (exitg2 == 1) {
          } else {
            b_guard1 = true;
          }
        }
      }
    } else {
      b_guard1 = true;
    }

    if (b_guard1) {
      if (!armed) {
        for (i = 0; i < 14; i++) {
          lastReference[i] = q_real[i];
          previousVelocity[i] = 0.0;
        }
      } else {
        /*  If an explicit configuration refresh changes limits, retime the remaining */
        /*  REFERENCE segment. Do not repeatedly reset its origin to measured q_real. */
        applyRequested = false;
        for (i = 0; i < 14; i++) {
          if (velocity_limit[i] != plannedVelocityLimit[i]) {
            applyRequested = true;
          }
        }

        if (applyRequested) {
          duration = 0.0;
          elapsed = 0.0;
          memcpy(&origin[0], &lastReference[0], 14U * sizeof(double));
          memcpy(&plannedVelocityLimit[0], &velocity_limit[0], 14U * sizeof
                 (double));
          i = 0;
          do {
            exitg1 = 0;
            if (i < 14) {
              if (chain_axis_map[i + 14 * ((int)selectedChain - 1)] == 0.0) {
                i++;
              } else if ((!((!rtIsInf(velocity_limit[i])) && (!rtIsNaN
                            (velocity_limit[i])))) || (velocity_limit[i] <= 0.0))
              {
                armed = false;
                exitg1 = 1;
              } else {
                requestedChain = fabs(destination[i] - origin[i]) /
                  velocity_limit[i];
                if (!((duration > requestedChain) || rtIsNaN(requestedChain))) {
                  duration = requestedChain;
                }

                i++;
              }
            } else {
              guard1 = true;
              exitg1 = 1;
            }
          } while (exitg1 == 0);
        } else {
          guard1 = true;
        }
      }
    }

    if (guard1) {
      requestedChain = elapsed + Ts;
      if ((duration < requestedChain) || rtIsNaN(requestedChain)) {
        elapsed = duration;
      } else {
        elapsed = requestedChain;
      }

      requestedChain = 1.0;
      if (duration > 0.0) {
        requestedChain = elapsed / duration;
      }

      for (i = 0; i < 14; i++) {
        mode = dq_ref[i];
        b_q_ref = q_ref[i];
        if (!(chain_axis_map[i + 14 * ((int)selectedChain - 1)] == 0.0)) {
          b_q_ref = origin[i] + requestedChain * (destination[i] - origin[i]);
          mode = (b_q_ref - lastReference[i]) / Ts;
          ddq_ref[i] = (mode - previousVelocity[i]) / Ts;
        }

        lastReference[i] = b_q_ref;
        previousVelocity[i] = mode;
        q_ref[i] = b_q_ref;
        dq_ref[i] = mode;
      }

      /*  dq_real remains a common planner input for algorithms needing a measured */
      /*  initial velocity; linear interpolation has no acceleration/jerk blending. */
    }
  }
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void JointLinearPlanner_init(void)
{
  armed = false;
  selectedChain = 1.0;
  duration = 0.0;
  elapsed = 0.0;
  memset(&previousVelocity[0], 0, 14U * sizeof(double));
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void c_plannedVelocityLimit_not_empt(void)
{
  plannedVelocityLimit_not_empty = false;
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void destination_not_empty_init(void)
{
  destination_not_empty = false;
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void lastApply_not_empty_init(void)
{
  lastApply_not_empty = false;
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void lastReference_not_empty_init(void)
{
  lastReference_not_empty = false;
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void origin_not_empty_init(void)
{
  origin_not_empty = false;
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void previousSafety_not_empty_init(void)
{
  previousSafety_not_empty = false;
}

/*
 * File trailer for JointLinearPlanner.c
 *
 * [EOF]
 */
