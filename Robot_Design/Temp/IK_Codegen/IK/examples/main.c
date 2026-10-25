/*
 * File: main.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:07
 */

/*************************************************************************/
/* This automatically generated example C main file shows how to call    */
/* entry-point functions that MATLAB Coder generated. You must customize */
/* this file for your application. Do not modify this file directly.     */
/* Instead, make a copy of this file, modify it, and integrate it into   */
/* your development environment.                                         */
/*                                                                       */
/* This file initializes entry-point function arguments to a default     */
/* size and value before calling the entry-point functions. It does      */
/* not store or use any values returned from the entry-point functions.  */
/* If necessary, it does pre-allocate memory for returned values.        */
/* You can use this file as a starting point for a main function that    */
/* you can deploy in your application.                                   */
/*                                                                       */
/* After you copy the file, and before you deploy it, you must make the  */
/* following changes:                                                    */
/* * For variable-size function arguments, change the example sizes to   */
/* the sizes that your application requires.                             */
/* * Change the example values of function arguments to the values that  */
/* your application requires.                                            */
/* * If the entry-point functions return values, store these values or   */
/* otherwise use them as required by your application.                   */
/*                                                                       */
/*************************************************************************/
/* Include Files */
#include "rt_nonfinite.h"
#include "IKSolver.h"
#include "main.h"
#include "IKSolver_terminate.h"
#include "IKSolver_initialize.h"

/* Function Declarations */
static void argInit_10x22_real_T(double result[220]);
static void argInit_14x1_real_T(double result[14]);
static void argInit_2x1_real_T(double result[2]);
static void argInit_30x1_real_T(double result[30]);
static double argInit_real_T(void);
static unsigned short argInit_uint16_T(void);
static void main_IKSolver(void);

/* Function Definitions */

/*
 * Arguments    : double result[220]
 * Return Type  : void
 */
static void argInit_10x22_real_T(double result[220])
{
  int idx0;
  int idx1;

  /* Loop over the array to initialize each element. */
  for (idx0 = 0; idx0 < 10; idx0++) {
    for (idx1 = 0; idx1 < 22; idx1++) {
      /* Set the value of the array element.
         Change this value to the value that the application requires. */
      result[idx0 + 10 * idx1] = argInit_real_T();
    }
  }
}

/*
 * Arguments    : double result[14]
 * Return Type  : void
 */
static void argInit_14x1_real_T(double result[14])
{
  int idx0;

  /* Loop over the array to initialize each element. */
  for (idx0 = 0; idx0 < 14; idx0++) {
    /* Set the value of the array element.
       Change this value to the value that the application requires. */
    result[idx0] = argInit_real_T();
  }
}

/*
 * Arguments    : double result[2]
 * Return Type  : void
 */
static void argInit_2x1_real_T(double result[2])
{
  int idx0;

  /* Loop over the array to initialize each element. */
  for (idx0 = 0; idx0 < 2; idx0++) {
    /* Set the value of the array element.
       Change this value to the value that the application requires. */
    result[idx0] = argInit_real_T();
  }
}

/*
 * Arguments    : double result[30]
 * Return Type  : void
 */
static void argInit_30x1_real_T(double result[30])
{
  int idx0;

  /* Loop over the array to initialize each element. */
  for (idx0 = 0; idx0 < 30; idx0++) {
    /* Set the value of the array element.
       Change this value to the value that the application requires. */
    result[idx0] = argInit_real_T();
  }
}

/*
 * Arguments    : void
 * Return Type  : double
 */
static double argInit_real_T(void)
{
  return 0.0;
}

/*
 * Arguments    : void
 * Return Type  : unsigned short
 */
static unsigned short argInit_uint16_T(void)
{
  return 0U;
}

/*
 * Arguments    : void
 * Return Type  : void
 */
static void main_IKSolver(void)
{
  double dv1[30];
  double dv2[2];
  double dv3[220];
  double dv4[14];
  double dv5[14];
  double qGoal[14];
  boolean_T success;
  double positionResidual;
  double orientationResidual;

  /* Initialize function 'IKSolver' input arguments. */
  /* Initialize function input argument 'packedInput'. */
  /* Initialize function input argument 'pathJointCount'. */
  /* Initialize function input argument 'pathData'. */
  /* Initialize function input argument 'qLower'. */
  /* Initialize function input argument 'qUpper'. */
  /* Call the entry-point 'IKSolver'. */
  argInit_30x1_real_T(dv1);
  argInit_2x1_real_T(dv2);
  argInit_10x22_real_T(dv3);
  argInit_14x1_real_T(dv4);
  argInit_14x1_real_T(dv5);
  IKSolver(dv1, dv2, dv3, dv4, dv5, argInit_uint16_T(), argInit_real_T(),
           argInit_real_T(), argInit_real_T(), argInit_real_T(), qGoal, &success,
           &positionResidual, &orientationResidual);
}

/*
 * Arguments    : int argc
 *                const char * const argv[]
 * Return Type  : int
 */
int main(int argc, const char * const argv[])
{
  (void)argc;
  (void)argv;

  /* Initialize the application.
     You do not need to do this more than one time. */
  IKSolver_initialize();

  /* Invoke the entry-point functions.
     You can call entry-point functions multiple times. */
  main_IKSolver();

  /* Terminate the application.
     You do not need to do this more than one time. */
  IKSolver_terminate();
  return 0;
}

/*
 * File trailer for main.c
 *
 * [EOF]
 */
