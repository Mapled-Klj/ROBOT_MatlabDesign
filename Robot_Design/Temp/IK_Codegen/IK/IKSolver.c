/*
 * File: IKSolver.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:07
 */

/* Include Files */
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>
#include "rt_defines.h"
#include "IKSolver.h"
#include "sum.h"
#include "mldivide.h"
#include "sqrt.h"
#include "isequal.h"

/* Variable Definitions */
static double cachedQ[14];
static double cachedPose[7];
static double cachedChain;
static unsigned char cacheState;
static double cachedSeed[14];
static double cachedPositionResidual;
static double cachedOrientationResidual;
static double cachedPath[220];
static boolean_T cachedPath_not_empty;
static double cachedLower[14];
static boolean_T cachedLower_not_empty;
static double cachedUpper[14];
static boolean_T cachedUpper_not_empty;

/* Function Declarations */
static boolean_T allFinite(const double values[7]);
static void applySelectedChain(double q[14], const double b_cachedQ[14], double
  chainIndex, const double pathJointCount[2], const double pathData[220]);
static boolean_T b_allFinite(const double values[14]);
static void forwardJacobian(const double q[14], double chainIndex, const double
  pathJointCount[2], const double pathData[220], double endPosition[3], double
  endRotation[9]);
static void originTransform(const double xyz[3], const double rpy[3], double
  transform[16]);
static void rotationError(const double currentRotation[9], const double
  desiredRotation[9], double error[3]);
static void rotationTransform(const double axis[3], double angle, double
  transform[16]);
static double rt_atan2d_snf(double u0, double u1);
static void solveFromSeed(double qWork[14], const double desiredPosition[3],
  const double desiredRotation[9], double chainSelection, const double
  pathJointCount[2], const double pathData[220], const double qLower[14], const
  double qUpper[14], unsigned short maxIterations, double damping, double
  positionTolerance, double orientationTolerance, double maxJointStep, double
  bestQ[14], boolean_T *converged, double *positionErrorNorm, double
  *orientationErrorNorm);
static void updateSelectedChain(double q[14], const double increment[14], double
  chainIndex, const double pathJointCount[2], const double pathData[220], const
  double qLower[14], const double qUpper[14]);

/* Function Definitions */

/*
 * Arguments    : const double values[7]
 * Return Type  : boolean_T
 */
static boolean_T allFinite(const double values[7])
{
  boolean_T b_finite;
  int valueIndex;
  b_finite = true;
  for (valueIndex = 0; valueIndex < 7; valueIndex++) {
    if (!((!rtIsInf(values[valueIndex])) && (!rtIsNaN(values[valueIndex])))) {
      b_finite = false;
    }
  }

  return b_finite;
}

/*
 * Arguments    : double q[14]
 *                const double b_cachedQ[14]
 *                double chainIndex
 *                const double pathJointCount[2]
 *                const double pathData[220]
 * Return Type  : void
 */
static void applySelectedChain(double q[14], const double b_cachedQ[14], double
  chainIndex, const double pathJointCount[2], const double pathData[220])
{
  double columnOffset;
  int pathIndex;
  double axisIndex;
  columnOffset = (chainIndex - 1.0) * 11.0;
  for (pathIndex = 0; pathIndex < (int)pathJointCount[(int)chainIndex - 1];
       pathIndex++) {
    axisIndex = floor(pathData[pathIndex + 10 * ((int)(columnOffset + 2.0) - 1)]
                      + 0.5);
    if (axisIndex > 0.0) {
      q[(int)axisIndex - 1] = b_cachedQ[(int)axisIndex - 1];
    }
  }
}

/*
 * Arguments    : const double values[14]
 * Return Type  : boolean_T
 */
static boolean_T b_allFinite(const double values[14])
{
  boolean_T b_finite;
  int valueIndex;
  b_finite = true;
  for (valueIndex = 0; valueIndex < 14; valueIndex++) {
    if (!((!rtIsInf(values[valueIndex])) && (!rtIsNaN(values[valueIndex])))) {
      b_finite = false;
    }
  }

  return b_finite;
}

/*
 * Arguments    : const double q[14]
 *                double chainIndex
 *                const double pathJointCount[2]
 *                const double pathData[220]
 *                double endPosition[3]
 *                double endRotation[9]
 * Return Type  : void
 */
static void forwardJacobian(const double q[14], double chainIndex, const double
  pathJointCount[2], const double pathData[220], double endPosition[3], double
  endRotation[9])
{
  double transform[16];
  int k;
  double columnOffset;
  int pathIndex;
  double typeCode;
  double axisIndex;
  int i3;
  double xyz[3];
  double rpy[3];
  double b_transform[16];
  double localAxis[3];
  double c_transform[16];
  int i4;
  memset(&transform[0], 0, sizeof(double) << 4);
  for (k = 0; k < 4; k++) {
    transform[k + (k << 2)] = 1.0;
  }

  columnOffset = (chainIndex - 1.0) * 11.0;
  for (pathIndex = 0; pathIndex < (int)pathJointCount[(int)chainIndex - 1];
       pathIndex++) {
    typeCode = floor(pathData[pathIndex + 10 * ((int)(columnOffset + 1.0) - 1)]
                     + 0.5);
    axisIndex = floor(pathData[pathIndex + 10 * ((int)(columnOffset + 2.0) - 1)]
                      + 0.5);
    for (k = 0; k < 3; k++) {
      xyz[k] = pathData[pathIndex + 10 * ((int)(columnOffset + (3.0 + (double)k))
        - 1)];
      rpy[k] = pathData[pathIndex + 10 * ((int)(columnOffset + (6.0 + (double)k))
        - 1)];
      localAxis[k] = pathData[pathIndex + 10 * ((int)(columnOffset + (9.0 +
        (double)k)) - 1)];
    }

    originTransform(xyz, rpy, b_transform);
    for (k = 0; k < 4; k++) {
      for (i3 = 0; i3 < 4; i3++) {
        c_transform[k + (i3 << 2)] = 0.0;
        for (i4 = 0; i4 < 4; i4++) {
          c_transform[k + (i3 << 2)] += transform[k + (i4 << 2)] *
            b_transform[i4 + (i3 << 2)];
        }
      }
    }

    for (k = 0; k < 4; k++) {
      for (i3 = 0; i3 < 4; i3++) {
        transform[i3 + (k << 2)] = c_transform[i3 + (k << 2)];
      }
    }

    if ((typeCode == 1.0) || (typeCode == 2.0)) {
      if (typeCode == 1.0) {
        rotationTransform(localAxis, q[(int)axisIndex - 1], b_transform);
        for (k = 0; k < 4; k++) {
          for (i3 = 0; i3 < 4; i3++) {
            c_transform[k + (i3 << 2)] = 0.0;
            for (i4 = 0; i4 < 4; i4++) {
              c_transform[k + (i3 << 2)] += transform[k + (i4 << 2)] *
                b_transform[i4 + (i3 << 2)];
            }
          }
        }

        for (k = 0; k < 4; k++) {
          for (i3 = 0; i3 < 4; i3++) {
            transform[i3 + (k << 2)] = c_transform[i3 + (k << 2)];
          }
        }
      } else {
        memset(&b_transform[0], 0, sizeof(double) << 4);
        for (k = 0; k < 4; k++) {
          b_transform[k + (k << 2)] = 1.0;
        }

        for (k = 0; k < 3; k++) {
          b_transform[12 + k] = localAxis[k] * q[(int)axisIndex - 1];
        }

        for (k = 0; k < 4; k++) {
          for (i3 = 0; i3 < 4; i3++) {
            c_transform[k + (i3 << 2)] = 0.0;
            for (i4 = 0; i4 < 4; i4++) {
              c_transform[k + (i3 << 2)] += transform[k + (i4 << 2)] *
                b_transform[i4 + (i3 << 2)];
            }
          }
        }

        for (k = 0; k < 4; k++) {
          for (i3 = 0; i3 < 4; i3++) {
            transform[i3 + (k << 2)] = c_transform[i3 + (k << 2)];
          }
        }
      }
    }
  }

  for (k = 0; k < 3; k++) {
    endPosition[k] = transform[12 + k];
    for (i3 = 0; i3 < 3; i3++) {
      endRotation[i3 + 3 * k] = transform[i3 + (k << 2)];
    }
  }
}

/*
 * Arguments    : const double xyz[3]
 *                const double rpy[3]
 *                double transform[16]
 * Return Type  : void
 */
static void originTransform(const double xyz[3], const double rpy[3], double
  transform[16])
{
  double cr;
  double sr;
  double cp;
  double sp;
  double cy;
  double sy;
  int k;
  cr = cos(rpy[0]);
  sr = sin(rpy[0]);
  cp = cos(rpy[1]);
  sp = sin(rpy[1]);
  cy = cos(rpy[2]);
  sy = sin(rpy[2]);
  memset(&transform[0], 0, sizeof(double) << 4);
  for (k = 0; k < 4; k++) {
    transform[k + (k << 2)] = 1.0;
  }

  transform[0] = cy * cp;
  transform[4] = cy * sp * sr - sy * cr;
  transform[8] = cy * sp * cr + sy * sr;
  transform[1] = sy * cp;
  transform[5] = sy * sp * sr + cy * cr;
  transform[9] = sy * sp * cr - cy * sr;
  transform[2] = -sp;
  transform[6] = cp * sr;
  transform[10] = cp * cr;
  for (k = 0; k < 3; k++) {
    transform[12 + k] = xyz[k];
  }
}

/*
 * SO(3) logarithm in the base frame. The former cross-product expression
 *  equals sin(angle)*axis and incorrectly vanishes at a 180-degree error.
 * Arguments    : const double currentRotation[9]
 *                const double desiredRotation[9]
 *                double error[3]
 * Return Type  : void
 */
static void rotationError(const double currentRotation[9], const double
  desiredRotation[9], double error[3])
{
  int i;
  double traceValue;
  int i1;
  double rotation[9];
  int i2;
  double quaternion[4];
  double d0;
  double d1;
  double d2;
  double b_quaternion[4];
  double c_quaternion[3];
  double d3;
  for (i = 0; i < 3; i++) {
    for (i1 = 0; i1 < 3; i1++) {
      rotation[i + 3 * i1] = 0.0;
      for (i2 = 0; i2 < 3; i2++) {
        rotation[i + 3 * i1] += desiredRotation[i + 3 * i2] * currentRotation[i1
          + 3 * i2];
      }
    }
  }

  traceValue = 0.0;
  for (i = 0; i < 3; i++) {
    traceValue += rotation[i + 3 * i];
  }

  if (traceValue > 0.0) {
    traceValue = 2.0 * sqrt(traceValue + 1.0);
    quaternion[0] = 0.25 * traceValue;
    quaternion[1] = (rotation[5] - rotation[7]) / traceValue;
    quaternion[2] = (rotation[6] - rotation[2]) / traceValue;
    quaternion[3] = (rotation[1] - rotation[3]) / traceValue;
  } else if ((rotation[0] >= rotation[4]) && (rotation[0] >= rotation[8])) {
    traceValue = ((1.0 + rotation[0]) - rotation[4]) - rotation[8];
    if ((1.0E-24 > traceValue) || rtIsNaN(traceValue)) {
      d0 = 1.0E-24;
    } else {
      d0 = traceValue;
    }

    traceValue = 2.0 * sqrt(d0);
    quaternion[0] = (rotation[5] - rotation[7]) / traceValue;
    quaternion[1] = 0.25 * traceValue;
    quaternion[2] = (rotation[3] + rotation[1]) / traceValue;
    quaternion[3] = (rotation[6] + rotation[2]) / traceValue;
  } else if (rotation[4] >= rotation[8]) {
    traceValue = ((1.0 + rotation[4]) - rotation[0]) - rotation[8];
    if ((1.0E-24 > traceValue) || rtIsNaN(traceValue)) {
      d2 = 1.0E-24;
    } else {
      d2 = traceValue;
    }

    traceValue = 2.0 * sqrt(d2);
    quaternion[0] = (rotation[6] - rotation[2]) / traceValue;
    quaternion[1] = (rotation[3] + rotation[1]) / traceValue;
    quaternion[2] = 0.25 * traceValue;
    quaternion[3] = (rotation[7] + rotation[5]) / traceValue;
  } else {
    traceValue = ((1.0 + rotation[8]) - rotation[0]) - rotation[4];
    if ((1.0E-24 > traceValue) || rtIsNaN(traceValue)) {
      d1 = 1.0E-24;
    } else {
      d1 = traceValue;
    }

    traceValue = 2.0 * sqrt(d1);
    quaternion[0] = (rotation[1] - rotation[3]) / traceValue;
    quaternion[1] = (rotation[6] + rotation[2]) / traceValue;
    quaternion[2] = (rotation[7] + rotation[5]) / traceValue;
    quaternion[3] = 0.25 * traceValue;
  }

  for (i = 0; i < 4; i++) {
    b_quaternion[i] = quaternion[i] * quaternion[i];
  }

  traceValue = sqrt(sum(b_quaternion));
  for (i = 0; i < 4; i++) {
    quaternion[i] /= traceValue;
  }

  if (quaternion[0] < 0.0) {
    for (i = 0; i < 4; i++) {
      quaternion[i] = -quaternion[i];
    }
  }

  for (i = 0; i < 3; i++) {
    c_quaternion[i] = quaternion[i + 1] * quaternion[i + 1];
  }

  traceValue = sqrt(b_sum(c_quaternion));
  if (traceValue < 1.0E-12) {
    for (i = 0; i < 3; i++) {
      error[i] = 2.0 * quaternion[i + 1];
    }
  } else {
    if (rtIsNaN(quaternion[0])) {
      d3 = 0.0;
    } else {
      d3 = quaternion[0];
    }

    traceValue = 2.0 * rt_atan2d_snf(traceValue, d3) / traceValue;
    for (i = 0; i < 3; i++) {
      error[i] = quaternion[i + 1] * traceValue;
    }
  }
}

/*
 * Arguments    : const double axis[3]
 *                double angle
 *                double transform[16]
 * Return Type  : void
 */
static void rotationTransform(const double axis[3], double angle, double
  transform[16])
{
  int i;
  double axisNorm;
  double unitAxis[3];
  double s;
  for (i = 0; i < 3; i++) {
    unitAxis[i] = axis[i] * axis[i];
  }

  axisNorm = sqrt(b_sum(unitAxis));
  for (i = 0; i < 3; i++) {
    unitAxis[i] = axis[i] / axisNorm;
  }

  axisNorm = cos(angle);
  s = sin(angle);
  memset(&transform[0], 0, sizeof(double) << 4);
  for (i = 0; i < 4; i++) {
    transform[i + (i << 2)] = 1.0;
  }

  transform[0] = unitAxis[0] * unitAxis[0] * (1.0 - axisNorm) + axisNorm;
  transform[4] = unitAxis[0] * unitAxis[1] * (1.0 - axisNorm) - unitAxis[2] * s;
  transform[8] = unitAxis[0] * unitAxis[2] * (1.0 - axisNorm) + unitAxis[1] * s;
  transform[1] = unitAxis[1] * unitAxis[0] * (1.0 - axisNorm) + unitAxis[2] * s;
  transform[5] = unitAxis[1] * unitAxis[1] * (1.0 - axisNorm) + axisNorm;
  transform[9] = unitAxis[1] * unitAxis[2] * (1.0 - axisNorm) - unitAxis[0] * s;
  transform[2] = unitAxis[2] * unitAxis[0] * (1.0 - axisNorm) - unitAxis[1] * s;
  transform[6] = unitAxis[2] * unitAxis[1] * (1.0 - axisNorm) + unitAxis[0] * s;
  transform[10] = unitAxis[2] * unitAxis[2] * (1.0 - axisNorm) + axisNorm;
}

/*
 * Arguments    : double u0
 *                double u1
 * Return Type  : double
 */
static double rt_atan2d_snf(double u0, double u1)
{
  double y;
  int b_u0;
  int b_u1;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = rtNaN;
  } else if (rtIsInf(u0) && rtIsInf(u1)) {
    if (u0 > 0.0) {
      b_u0 = 1;
    } else {
      b_u0 = -1;
    }

    if (u1 > 0.0) {
      b_u1 = 1;
    } else {
      b_u1 = -1;
    }

    y = atan2(b_u0, b_u1);
  } else if (u1 == 0.0) {
    if (u0 > 0.0) {
      y = RT_PI / 2.0;
    } else if (u0 < 0.0) {
      y = -(RT_PI / 2.0);
    } else {
      y = 0.0;
    }
  } else {
    y = atan2(u0, u1);
  }

  return y;
}

/*
 * Arguments    : double qWork[14]
 *                const double desiredPosition[3]
 *                const double desiredRotation[9]
 *                double chainSelection
 *                const double pathJointCount[2]
 *                const double pathData[220]
 *                const double qLower[14]
 *                const double qUpper[14]
 *                unsigned short maxIterations
 *                double damping
 *                double positionTolerance
 *                double orientationTolerance
 *                double maxJointStep
 *                double bestQ[14]
 *                boolean_T *converged
 *                double *positionErrorNorm
 *                double *orientationErrorNorm
 * Return Type  : void
 */
static void solveFromSeed(double qWork[14], const double desiredPosition[3],
  const double desiredRotation[9], double chainSelection, const double
  pathJointCount[2], const double pathData[220], const double qLower[14], const
  double qUpper[14], unsigned short maxIterations, double damping, double
  positionTolerance, double orientationTolerance, double maxJointStep, double
  bestQ[14], boolean_T *converged, double *positionErrorNorm, double
  *orientationErrorNorm)
{
  double bestMetric;
  double lambda;
  unsigned short iteration;
  boolean_T exitg1;
  double jointOrigin[42];
  double positionError[3];
  double transform[9];
  double jointAxis[42];
  int i0;
  double jointType[14];
  double b_transform[16];
  double orientationError[3];
  int k;
  int i;
  double columnOffset;
  double localAxis[3];
  double b_orientationError[3];
  int pathIndex;
  double jacobian[84];
  double typeCode;
  double metric;
  double c_transform[16];
  double d_transform[16];
  double dv0[6];
  double b_jacobian[36];
  boolean_T accepted;
  double jointIncrement[14];
  static const signed char b[36] = { 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1,
    0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1 };

  boolean_T exitg2;
  double b_jointIncrement[14];
  memcpy(&bestQ[0], &qWork[0], 14U * sizeof(double));
  bestMetric = 1.7976931348623157E+308;
  *converged = false;
  if ((1.0E-6 > damping) || rtIsNaN(damping)) {
    lambda = 1.0E-6;
  } else {
    lambda = damping;
  }

  *positionErrorNorm = rtInf;
  *orientationErrorNorm = rtInf;
  iteration = 1U;
  exitg1 = false;
  while ((!exitg1) && (iteration <= maxIterations)) {
    memset(&jointOrigin[0], 0, 42U * sizeof(double));
    memset(&jointAxis[0], 0, 42U * sizeof(double));
    memset(&jointType[0], 0, 14U * sizeof(double));
    memset(&b_transform[0], 0, sizeof(double) << 4);
    for (k = 0; k < 4; k++) {
      b_transform[k + (k << 2)] = 1.0;
    }

    columnOffset = (chainSelection - 1.0) * 11.0;
    for (pathIndex = 0; pathIndex < (int)pathJointCount[(int)chainSelection - 1];
         pathIndex++) {
      typeCode = floor(pathData[pathIndex + 10 * ((int)(columnOffset + 1.0) - 1)]
                       + 0.5);
      metric = floor(pathData[pathIndex + 10 * ((int)(columnOffset + 2.0) - 1)]
                     + 0.5);
      for (i0 = 0; i0 < 3; i0++) {
        positionError[i0] = pathData[pathIndex + 10 * ((int)(columnOffset + (3.0
          + (double)i0)) - 1)];
        orientationError[i0] = pathData[pathIndex + 10 * ((int)(columnOffset +
          (6.0 + (double)i0)) - 1)];
        localAxis[i0] = pathData[pathIndex + 10 * ((int)(columnOffset + (9.0 +
          (double)i0)) - 1)];
      }

      originTransform(positionError, orientationError, c_transform);
      for (i0 = 0; i0 < 4; i0++) {
        for (i = 0; i < 4; i++) {
          d_transform[i0 + (i << 2)] = 0.0;
          for (k = 0; k < 4; k++) {
            d_transform[i0 + (i << 2)] += b_transform[i0 + (k << 2)] *
              c_transform[k + (i << 2)];
          }
        }
      }

      for (i0 = 0; i0 < 4; i0++) {
        for (i = 0; i < 4; i++) {
          b_transform[i + (i0 << 2)] = d_transform[i + (i0 << 2)];
        }
      }

      if ((typeCode == 1.0) || (typeCode == 2.0)) {
        for (i0 = 0; i0 < 3; i0++) {
          jointOrigin[i0 + 3 * ((int)metric - 1)] = b_transform[12 + i0];
          jointAxis[i0 + 3 * ((int)metric - 1)] = 0.0;
          for (i = 0; i < 3; i++) {
            jointAxis[i0 + 3 * ((int)metric - 1)] += b_transform[i0 + (i << 2)] *
              localAxis[i];
          }
        }

        jointType[(int)metric - 1] = typeCode;
        if (typeCode == 1.0) {
          rotationTransform(localAxis, qWork[(int)metric - 1], c_transform);
          for (i0 = 0; i0 < 4; i0++) {
            for (i = 0; i < 4; i++) {
              d_transform[i0 + (i << 2)] = 0.0;
              for (k = 0; k < 4; k++) {
                d_transform[i0 + (i << 2)] += b_transform[i0 + (k << 2)] *
                  c_transform[k + (i << 2)];
              }
            }
          }

          for (i0 = 0; i0 < 4; i0++) {
            for (i = 0; i < 4; i++) {
              b_transform[i + (i0 << 2)] = d_transform[i + (i0 << 2)];
            }
          }
        } else {
          memset(&c_transform[0], 0, sizeof(double) << 4);
          for (k = 0; k < 4; k++) {
            c_transform[k + (k << 2)] = 1.0;
          }

          for (i0 = 0; i0 < 3; i0++) {
            c_transform[12 + i0] = localAxis[i0] * qWork[(int)metric - 1];
          }

          for (i0 = 0; i0 < 4; i0++) {
            for (i = 0; i < 4; i++) {
              d_transform[i0 + (i << 2)] = 0.0;
              for (k = 0; k < 4; k++) {
                d_transform[i0 + (i << 2)] += b_transform[i0 + (k << 2)] *
                  c_transform[k + (i << 2)];
              }
            }
          }

          for (i0 = 0; i0 < 4; i0++) {
            for (i = 0; i < 4; i++) {
              b_transform[i + (i0 << 2)] = d_transform[i + (i0 << 2)];
            }
          }
        }
      }
    }

    memset(&jacobian[0], 0, 84U * sizeof(double));
    for (i = 0; i < 14; i++) {
      if (jointType[i] == 1.0) {
        for (i0 = 0; i0 < 3; i0++) {
          positionError[i0] = b_transform[12 + i0] - jointOrigin[i0 + 3 * i];
          jacobian[(i0 + 6 * i) + 3] = jointAxis[i0 + 3 * i];
        }

        jacobian[6 * i] = jointAxis[1 + 3 * i] * positionError[2] - jointAxis[2
          + 3 * i] * positionError[1];
        jacobian[1 + 6 * i] = jointAxis[2 + 3 * i] * positionError[0] -
          jointAxis[3 * i] * positionError[2];
        jacobian[2 + 6 * i] = jointAxis[3 * i] * positionError[1] - jointAxis[1
          + 3 * i] * positionError[0];
      } else {
        if (jointType[i] == 2.0) {
          for (i0 = 0; i0 < 3; i0++) {
            jacobian[i0 + 6 * i] = jointAxis[i0 + 3 * i];
          }
        }
      }
    }

    for (i0 = 0; i0 < 3; i0++) {
      positionError[i0] = desiredPosition[i0] - b_transform[12 + i0];
      for (i = 0; i < 3; i++) {
        transform[i + 3 * i0] = b_transform[i + (i0 << 2)];
      }
    }

    rotationError(transform, desiredRotation, orientationError);
    for (i = 0; i < 3; i++) {
      localAxis[i] = positionError[i] * positionError[i];
    }

    *positionErrorNorm = sqrt(b_sum(localAxis));
    for (i = 0; i < 3; i++) {
      b_orientationError[i] = orientationError[i] * orientationError[i];
    }

    *orientationErrorNorm = sqrt(b_sum(b_orientationError));
    metric = *positionErrorNorm * *positionErrorNorm + *orientationErrorNorm *
      *orientationErrorNorm;
    if (metric < bestMetric) {
      bestMetric = metric;
      memcpy(&bestQ[0], &qWork[0], 14U * sizeof(double));
    }

    if ((*positionErrorNorm <= positionTolerance) && (*orientationErrorNorm <=
         orientationTolerance)) {
      *converged = true;
      memcpy(&bestQ[0], &qWork[0], 14U * sizeof(double));
      exitg1 = true;
    } else {
      columnOffset = lambda * lambda;
      for (i = 0; i < 3; i++) {
        dv0[i] = positionError[i];
        dv0[i + 3] = orientationError[i];
      }

      for (i0 = 0; i0 < 6; i0++) {
        for (i = 0; i < 6; i++) {
          typeCode = 0.0;
          for (k = 0; k < 14; k++) {
            typeCode += jacobian[i0 + 6 * k] * jacobian[i + 6 * k];
          }

          b_jacobian[i0 + 6 * i] = typeCode + columnOffset * (double)b[i0 + 6 *
            i];
        }
      }

      mldivide(b_jacobian, dv0);
      accepted = true;
      for (i = 0; i < 14; i++) {
        jointIncrement[i] = 0.0;
        for (i0 = 0; i0 < 6; i0++) {
          jointIncrement[i] += jacobian[i0 + 6 * i] * dv0[i0];
        }

        if (!((!rtIsInf(jointIncrement[i])) && (!rtIsNaN(jointIncrement[i])))) {
          accepted = false;
        }
      }

      if (!accepted) {
        exitg1 = true;
      } else {
        for (k = 0; k < 14; k++) {
          jointType[k] = fabs(jointIncrement[k]);
        }

        if (!rtIsNaN(jointType[0])) {
          i = 1;
        } else {
          i = 0;
          k = 2;
          exitg2 = false;
          while ((!exitg2) && (k < 15)) {
            if (!rtIsNaN(jointType[k - 1])) {
              i = k;
              exitg2 = true;
            } else {
              k++;
            }
          }
        }

        if (i == 0) {
          columnOffset = jointType[0];
        } else {
          columnOffset = jointType[i - 1];
          while (i + 1 < 15) {
            if (columnOffset < jointType[i]) {
              columnOffset = jointType[i];
            }

            i++;
          }
        }

        if (columnOffset > maxJointStep) {
          columnOffset = maxJointStep / columnOffset;
          for (i0 = 0; i0 < 14; i0++) {
            jointIncrement[i0] *= columnOffset;
          }
        }

        /*  Project to URDF limits, then backtrack rather than accepting a step */
        /*  which increases task error near singularities or joint limits. */
        accepted = false;
        columnOffset = 1.0;
        k = 0;
        exitg2 = false;
        while ((!exitg2) && (k < 6)) {
          for (i = 0; i < 14; i++) {
            jointType[i] = qWork[i];
            b_jointIncrement[i] = jointIncrement[i] * columnOffset;
          }

          updateSelectedChain(jointType, b_jointIncrement, chainSelection,
                              pathJointCount, pathData, qLower, qUpper);
          forwardJacobian(jointType, chainSelection, pathJointCount, pathData,
                          positionError, transform);
          for (i0 = 0; i0 < 3; i0++) {
            positionError[i0] = desiredPosition[i0] - positionError[i0];
          }

          rotationError(transform, desiredRotation, orientationError);
          for (i = 0; i < 3; i++) {
            localAxis[i] = positionError[i] * positionError[i];
            b_orientationError[i] = orientationError[i] * orientationError[i];
          }

          if (b_sum(localAxis) + b_sum(b_orientationError) < metric) {
            memcpy(&qWork[0], &jointType[0], 14U * sizeof(double));
            columnOffset = lambda * 0.7;
            if ((1.0E-6 > columnOffset) || rtIsNaN(columnOffset)) {
              lambda = 1.0E-6;
            } else {
              lambda = columnOffset;
            }

            accepted = true;
            exitg2 = true;
          } else {
            columnOffset *= 0.5;
            k++;
          }
        }

        if (!accepted) {
          columnOffset = lambda * 4.0;
          if ((10.0 < columnOffset) || rtIsNaN(columnOffset)) {
            lambda = 10.0;
          } else {
            lambda = columnOffset;
          }
        }

        iteration++;
      }
    }
  }

  if (!*converged) {
    forwardJacobian(qWork, chainSelection, pathJointCount, pathData,
                    positionError, transform);
    for (i0 = 0; i0 < 3; i0++) {
      positionError[i0] = desiredPosition[i0] - positionError[i0];
    }

    rotationError(transform, desiredRotation, orientationError);
    for (i = 0; i < 3; i++) {
      localAxis[i] = positionError[i] * positionError[i];
      b_orientationError[i] = orientationError[i] * orientationError[i];
    }

    if (b_sum(localAxis) + b_sum(b_orientationError) < bestMetric) {
      memcpy(&bestQ[0], &qWork[0], 14U * sizeof(double));
    }

    forwardJacobian(bestQ, chainSelection, pathJointCount, pathData,
                    positionError, transform);
    for (i0 = 0; i0 < 3; i0++) {
      positionError[i0] = desiredPosition[i0] - positionError[i0];
    }

    rotationError(transform, desiredRotation, orientationError);
    for (i = 0; i < 3; i++) {
      localAxis[i] = positionError[i] * positionError[i];
    }

    *positionErrorNorm = sqrt(b_sum(localAxis));
    for (i = 0; i < 3; i++) {
      b_orientationError[i] = orientationError[i] * orientationError[i];
    }

    *orientationErrorNorm = sqrt(b_sum(b_orientationError));

    /*  Never silently relax the requested tolerances tenfold. */
    if ((*positionErrorNorm <= positionTolerance) && (*orientationErrorNorm <=
         orientationTolerance)) {
      *converged = true;
    } else {
      *converged = false;
    }
  }
}

/*
 * Arguments    : double q[14]
 *                const double increment[14]
 *                double chainIndex
 *                const double pathJointCount[2]
 *                const double pathData[220]
 *                const double qLower[14]
 *                const double qUpper[14]
 * Return Type  : void
 */
static void updateSelectedChain(double q[14], const double increment[14], double
  chainIndex, const double pathJointCount[2], const double pathData[220], const
  double qLower[14], const double qUpper[14])
{
  double columnOffset;
  int pathIndex;
  double axisIndex;
  double value;
  columnOffset = (chainIndex - 1.0) * 11.0;
  for (pathIndex = 0; pathIndex < (int)pathJointCount[(int)chainIndex - 1];
       pathIndex++) {
    axisIndex = floor(pathData[pathIndex + 10 * ((int)(columnOffset + 2.0) - 1)]
                      + 0.5);
    if (axisIndex > 0.0) {
      value = q[(int)axisIndex - 1] + increment[(int)axisIndex - 1];
      if (value < qLower[(int)axisIndex - 1]) {
        value = qLower[(int)axisIndex - 1];
      } else {
        if (value > qUpper[(int)axisIndex - 1]) {
          value = qUpper[(int)axisIndex - 1];
        }
      }

      q[(int)axisIndex - 1] = value;
    }
  }
}

/*
 * IKSOLVER Code-generation compatible serial-chain inverse kinematics.
 *
 *  This function contains only fixed-size numeric operations supported by a
 *  Simulink MATLAB Function block. URDF parsing and chain construction are
 *  completed by ControllerModule before code generation. pathData stores one
 *  11-column record per URDF path joint and configured chain:
 *    [type axisIndex xyz(1:3) rpy(1:3) axis(1:3)]
 *
 *  packedInput is:
 *    [pose_goal(:); q_real(:); command_mode; chain_selection]
 *  pose_goal uses [x y z qw qx qy qz] for each configured chain.
 * Arguments    : const double packedInput[30]
 *                const double pathJointCount[2]
 *                const double pathData[220]
 *                const double qLower[14]
 *                const double qUpper[14]
 *                unsigned short maxIterations
 *                double damping
 *                double positionTolerance
 *                double orientationTolerance
 *                double maxJointStep
 *                double qGoal[14]
 *                boolean_T *success
 *                double *positionResidual
 *                double *orientationResidual
 * Return Type  : void
 */
void IKSolver(const double packedInput[30], const double pathJointCount[2],
              const double pathData[220], const double qLower[14], const double
              qUpper[14], unsigned short maxIterations, double damping, double
              positionTolerance, double orientationTolerance, double
              maxJointStep, double qGoal[14], boolean_T *success, double
              *positionResidual, double *orientationResidual)
{
  double commandMode;
  int i;
  double chainSelection;
  double poseOffset;
  double selectedPose[7];
  double quaternion[4];
  boolean_T targetChanged;
  double columnOffset;
  double axisIndex;
  double desiredRotation[9];
  double qWork[14];
  double b_qWork[14];
  double bestQ[14];
  boolean_T converged;
  memcpy(&qGoal[0], &packedInput[14], 14U * sizeof(double));
  *success = false;
  *positionResidual = rtInf;
  *orientationResidual = rtInf;

  /*  R2018a Coder requires each persistent to be assigned before any use other */
  /*  than its own isempty check (including uses in short-circuit conditions). */
  if (!cachedPath_not_empty) {
    memcpy(&cachedPath[0], &pathData[0], 220U * sizeof(double));
    cachedPath_not_empty = true;
  }

  if (!cachedLower_not_empty) {
    memcpy(&cachedLower[0], &qLower[0], 14U * sizeof(double));
    cachedLower_not_empty = true;
  }

  if (!cachedUpper_not_empty) {
    memcpy(&cachedUpper[0], &qUpper[0], 14U * sizeof(double));
    cachedUpper_not_empty = true;
  }

  if ((!isequal(cachedPath, pathData)) || (!b_isequal(cachedLower, qLower)) || (
       !b_isequal(cachedUpper, qUpper))) {
    memset(&cachedQ[0], 0, 14U * sizeof(double));
    for (i = 0; i < 7; i++) {
      cachedPose[i] = 0.0;
    }

    cachedChain = 0.0;
    cacheState = 0U;
    memset(&cachedSeed[0], 0, 14U * sizeof(double));
    cachedPositionResidual = rtInf;
    cachedOrientationResidual = rtInf;
    memcpy(&cachedPath[0], &pathData[0], 220U * sizeof(double));
    memcpy(&cachedLower[0], &qLower[0], 14U * sizeof(double));
    memcpy(&cachedUpper[0], &qUpper[0], 14U * sizeof(double));
  }

  commandMode = floor(packedInput[28] + 0.5);
  chainSelection = floor(packedInput[29] + 0.5);
  if (((commandMode != 2.0) && (commandMode != 3.0)) || (chainSelection < 1.0) ||
      (chainSelection > 2.0)) {
    cachedChain = 0.0;
    cacheState = 0U;
  } else {
    poseOffset = (chainSelection - 1.0) * 7.0;
    for (i = 0; i < 7; i++) {
      selectedPose[i] = packedInput[(int)(poseOffset + (1.0 + (double)i)) - 1];
    }

    for (i = 0; i < 4; i++) {
      quaternion[i] = selectedPose[i + 3] * selectedPose[i + 3];
    }

    commandMode = sum(quaternion);
    b_sqrt(&commandMode);
    if ((!((!rtIsInf(commandMode)) && (!rtIsNaN(commandMode)))) || (commandMode <
         1.0E-12) || (!allFinite(selectedPose)) || (!b_allFinite(qGoal))) {
    } else {
      for (i = 0; i < 4; i++) {
        quaternion[i] = selectedPose[i + 3] / commandMode;
      }

      if (quaternion[0] < 0.0) {
        for (i = 0; i < 4; i++) {
          quaternion[i] = -quaternion[i];
        }
      }

      for (i = 0; i < 4; i++) {
        selectedPose[i + 3] = quaternion[i];
      }

      targetChanged = (cachedChain != chainSelection);
      for (i = 0; i < 7; i++) {
        if (fabs(selectedPose[i] - cachedPose[i]) > 1.0E-12) {
          targetChanged = true;
        }
      }

      /*  A failed local solve must be retried after the measured seed changes. */
      /*  Repeating the same failure every control tick would waste real-time CPU. */
      if (cacheState == 2) {
        columnOffset = (chainSelection - 1.0) * 11.0;
        for (i = 0; i < (int)pathJointCount[(int)chainSelection - 1]; i++) {
          axisIndex = floor(pathData[i + 10 * ((int)(columnOffset + 2.0) - 1)] +
                            0.5);
          if ((axisIndex > 0.0) && (fabs(qGoal[(int)axisIndex - 1] - cachedSeed
                [(int)axisIndex - 1]) > 0.0001)) {
            targetChanged = true;
          }
        }
      }

      if (!targetChanged) {
        if (cacheState == 1) {
          applySelectedChain(qGoal, cachedQ, chainSelection, pathJointCount,
                             pathData);
          *success = true;
        }

        *positionResidual = cachedPositionResidual;
        *orientationResidual = cachedOrientationResidual;
      } else {
        for (i = 0; i < 7; i++) {
          cachedPose[i] = selectedPose[i];
        }

        cachedChain = chainSelection;
        cacheState = 2U;

        /*  Invalid until convergence. */
        /*  Quaternion order is [qw qx qy qz]. */
        desiredRotation[0] = 1.0 - 2.0 * (quaternion[2] * quaternion[2] +
          quaternion[3] * quaternion[3]);
        desiredRotation[3] = 2.0 * (quaternion[1] * quaternion[2] - quaternion[3]
          * quaternion[0]);
        desiredRotation[6] = 2.0 * (quaternion[1] * quaternion[3] + quaternion[2]
          * quaternion[0]);
        desiredRotation[1] = 2.0 * (quaternion[1] * quaternion[2] + quaternion[3]
          * quaternion[0]);
        desiredRotation[4] = 1.0 - 2.0 * (quaternion[1] * quaternion[1] +
          quaternion[3] * quaternion[3]);
        desiredRotation[7] = 2.0 * (quaternion[2] * quaternion[3] - quaternion[1]
          * quaternion[0]);
        desiredRotation[2] = 2.0 * (quaternion[1] * quaternion[3] - quaternion[2]
          * quaternion[0]);
        desiredRotation[5] = 2.0 * (quaternion[2] * quaternion[3] + quaternion[1]
          * quaternion[0]);
        desiredRotation[8] = 1.0 - 2.0 * (quaternion[1] * quaternion[1] +
          quaternion[2] * quaternion[2]);
        memcpy(&cachedSeed[0], &qGoal[0], 14U * sizeof(double));
        memcpy(&qWork[0], &qGoal[0], 14U * sizeof(double));
        memset(&b_qWork[0], 0, 14U * sizeof(double));
        updateSelectedChain(qWork, b_qWork, chainSelection, pathJointCount,
                            pathData, qLower, qUpper);
        memcpy(&b_qWork[0], &qWork[0], 14U * sizeof(double));
        solveFromSeed(b_qWork, *(double (*)[3])&selectedPose[0], desiredRotation,
                      chainSelection, pathJointCount, pathData, qLower, qUpper,
                      maxIterations, damping, positionTolerance,
                      orientationTolerance, maxJointStep, bestQ, &converged,
                      positionResidual, orientationResidual);
        if (!converged) {
          /*  A straight-arm seed may lead to the wrong joint-limit branch. Try a */
          /*  deterministic bounded secondary seed; never replace measured qSeed */
          /*  itself, which remains the hold output if no valid solution is found. */
          columnOffset = (chainSelection - 1.0) * 11.0;
          for (i = 0; i < (int)pathJointCount[(int)chainSelection - 1]; i++) {
            axisIndex = floor(pathData[i + 10 * ((int)(columnOffset + 2.0) - 1)]
                              + 0.5);
            if ((axisIndex > 0.0) && ((!rtIsInf(qLower[(int)axisIndex - 1])) &&
                 (!rtIsNaN(qLower[(int)axisIndex - 1]))) && ((!rtIsInf(qUpper
                   [(int)axisIndex - 1])) && (!rtIsNaN(qUpper[(int)axisIndex - 1]))))
            {
              qWork[(int)axisIndex - 1] = 0.5 * qWork[(int)axisIndex - 1] + 0.5 *
                (0.5 * (qLower[(int)axisIndex - 1] + qUpper[(int)axisIndex - 1]));
            }
          }

          targetChanged = false;
          for (i = 0; i < 14; i++) {
            if (fabs(qWork[i] - qGoal[i]) > 1.0E-12) {
              targetChanged = true;
            }
          }

          if (!targetChanged) {
            /*  Symmetric limits can put the midpoint at the same straight-arm */
            /*  singularity. Avoid an identical second attempt, deterministically. */
            poseOffset = 1.0;
            for (i = 0; i < (int)pathJointCount[(int)chainSelection - 1]; i++) {
              axisIndex = floor(pathData[i + 10 * ((int)(columnOffset + 2.0) - 1)]
                                + 0.5);
              if (!(axisIndex <= 0.0)) {
                commandMode = 0.5 * maxJointStep;
                if ((floor(pathData[i + 10 * ((int)(columnOffset + 1.0) - 1)] +
                           0.5) == 2.0) && ((!rtIsInf(qLower[(int)axisIndex - 1]))
                     && (!rtIsNaN(qLower[(int)axisIndex - 1]))) && ((!rtIsInf
                      (qUpper[(int)axisIndex - 1])) && (!rtIsNaN(qUpper[(int)
                       axisIndex - 1])))) {
                  commandMode = 0.03 * (qUpper[(int)axisIndex - 1] - qLower[(int)
                                        axisIndex - 1]);
                }

                commandMode = qWork[(int)axisIndex - 1] + poseOffset *
                  commandMode;
                if ((qLower[(int)axisIndex - 1] > commandMode) || rtIsNaN
                    (commandMode)) {
                  commandMode = qLower[(int)axisIndex - 1];
                }

                if ((qUpper[(int)axisIndex - 1] < commandMode) || rtIsNaN
                    (commandMode)) {
                  qWork[(int)axisIndex - 1] = qUpper[(int)axisIndex - 1];
                } else {
                  qWork[(int)axisIndex - 1] = commandMode;
                }

                poseOffset = -poseOffset;
              }
            }
          }

          solveFromSeed(qWork, *(double (*)[3])&selectedPose[0], desiredRotation,
                        chainSelection, pathJointCount, pathData, qLower, qUpper,
                        maxIterations, damping, positionTolerance,
                        orientationTolerance, maxJointStep, b_qWork,
                        &targetChanged, &commandMode, &poseOffset);
          if (targetChanged || (commandMode * commandMode + poseOffset *
                                poseOffset < *positionResidual *
                                *positionResidual + *orientationResidual *
                                *orientationResidual)) {
            memcpy(&bestQ[0], &b_qWork[0], 14U * sizeof(double));
            converged = targetChanged;
            *positionResidual = commandMode;
            *orientationResidual = poseOffset;
          }
        }

        cachedPositionResidual = *positionResidual;
        cachedOrientationResidual = *orientationResidual;
        if (converged) {
          memcpy(&cachedQ[0], &bestQ[0], 14U * sizeof(double));
          cacheState = 1U;
          *success = true;
          columnOffset = (chainSelection - 1.0) * 11.0;
          for (i = 0; i < (int)pathJointCount[(int)chainSelection - 1]; i++) {
            axisIndex = floor(pathData[i + 10 * ((int)(columnOffset + 2.0) - 1)]
                              + 0.5);
            if (axisIndex > 0.0) {
              qGoal[(int)axisIndex - 1] = cachedQ[(int)axisIndex - 1];
            }
          }
        }
      }
    }
  }
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void IKSolver_init(void)
{
  int i;
  memset(&cachedQ[0], 0, 14U * sizeof(double));
  for (i = 0; i < 7; i++) {
    cachedPose[i] = 0.0;
  }

  cachedChain = 0.0;
  cacheState = 0U;
  memset(&cachedSeed[0], 0, 14U * sizeof(double));
  cachedPositionResidual = rtInf;
  cachedOrientationResidual = rtInf;
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void cachedLower_not_empty_init(void)
{
  cachedLower_not_empty = false;
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void cachedPath_not_empty_init(void)
{
  cachedPath_not_empty = false;
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void cachedUpper_not_empty_init(void)
{
  cachedUpper_not_empty = false;
}

/*
 * File trailer for IKSolver.c
 *
 * [EOF]
 */
