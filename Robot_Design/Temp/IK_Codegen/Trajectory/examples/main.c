/*
 * File: main.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:18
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
#include "JointLinearPlanner.h"
#include "main.h"
#include "JointLinearPlanner_terminate.h"
#include "JointLinearPlanner_initialize.h"

/* Function Declarations */
static void argInit_14x1_real_T(double result[14]);
static void argInit_14x2_real_T(double result[28]);
static boolean_T argInit_boolean_T(void);
static double argInit_real_T(void);
static unsigned int argInit_uint32_T(void);
static void main_JointLinearPlanner(void);

/* Function Definitions */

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
 * Arguments    : double result[28]
 * Return Type  : void
 */
static void argInit_14x2_real_T(double result[28])
{
  int idx0;
  int idx1;

  /* Loop over the array to initialize each element. */
  for (idx0 = 0; idx0 < 14; idx0++) {
    for (idx1 = 0; idx1 < 2; idx1++) {
      /* Set the value of the array element.
         Change this value to the value that the application requires. */
      result[idx0 + 14 * idx1] = argInit_real_T();
    }
  }
}

/*
 * Arguments    : void
 * Return Type  : boolean_T
 */
static boolean_T argInit_boolean_T(void)
{
  return false;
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
 * Return Type  : unsigned int
 */
static unsigned int argInit_uint32_T(void)
{
  return 0U;
}

/*
 * Arguments    : void
 * Return Type  : void
 */
static void main_JointLinearPlanner(void)
{
  double dv0[14];
  double dv1[14];
  double dv2[14];
  double dv3[14];
  double dv4[14];
  double dv5[28];
  double q_ref[14];
  double dq_ref[14];
  double ddq_ref[14];

  /* Initialize function 'JointLinearPlanner' input arguments. */
  /* Initialize function input argument 'q_goal'. */
  /* Initialize function input argument 'q_goal_ik'. */
  /* Initialize function input argument 'q_real'. */
  /* Initialize function input argument 'dq_real'. */
  /* Initialize function input argument 'velocity_limit'. */
  /* Initialize function input argument 'chain_axis_map'. */
  /* Call the entry-point 'JointLinearPlanner'. */
  argInit_14x1_real_T(dv0);
  argInit_14x1_real_T(dv1);
  argInit_14x1_real_T(dv2);
  argInit_14x1_real_T(dv3);
  argInit_14x1_real_T(dv4);
  argInit_14x2_real_T(dv5);
  JointLinearPlanner(dv0, dv1, dv2, dv3, dv4, argInit_real_T(), argInit_real_T(),
                     argInit_real_T(), dv5, argInit_uint32_T(),
                     argInit_boolean_T(), q_ref, dq_ref, ddq_ref);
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
  JointLinearPlanner_initialize();

  /* Invoke the entry-point functions.
     You can call entry-point functions multiple times. */
  main_JointLinearPlanner();

  /* Terminate the application.
     You do not need to do this more than one time. */
  JointLinearPlanner_terminate();
  return 0;
}

/*
 * File trailer for main.c
 *
 * [EOF]
 */
