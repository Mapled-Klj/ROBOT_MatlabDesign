/*
 * File: main.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 28-Oct-2026 12:48:33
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
#include "ControlLawStep.h"
#include "main.h"
#include "ControlLawStep_terminate.h"
#include "ControlLawStep_initialize.h"

/* Function Declarations */
static void argInit_2x1_real_T(double result[2]);
static void argInit_6x1_boolean_T(boolean_T result[6]);
static void argInit_6x1_int8_T(signed char result[6]);
static void argInit_6x1_real_T(double result[6]);
static void argInit_6x5_real_T(double result[30]);
static boolean_T argInit_boolean_T(void);
static signed char argInit_int8_T(void);
static double argInit_real_T(void);
static unsigned int argInit_uint32_T(void);
static unsigned char argInit_uint8_T(void);
static void main_ControlLawStep(void);

/* Function Definitions */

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
 * Arguments    : boolean_T result[6]
 * Return Type  : void
 */
static void argInit_6x1_boolean_T(boolean_T result[6])
{
  int idx0;

  /* Loop over the array to initialize each element. */
  for (idx0 = 0; idx0 < 6; idx0++) {
    /* Set the value of the array element.
       Change this value to the value that the application requires. */
    result[idx0] = argInit_boolean_T();
  }
}

/*
 * Arguments    : signed char result[6]
 * Return Type  : void
 */
static void argInit_6x1_int8_T(signed char result[6])
{
  int idx0;

  /* Loop over the array to initialize each element. */
  for (idx0 = 0; idx0 < 6; idx0++) {
    /* Set the value of the array element.
       Change this value to the value that the application requires. */
    result[idx0] = argInit_int8_T();
  }
}

/*
 * Arguments    : double result[6]
 * Return Type  : void
 */
static void argInit_6x1_real_T(double result[6])
{
  int idx0;

  /* Loop over the array to initialize each element. */
  for (idx0 = 0; idx0 < 6; idx0++) {
    /* Set the value of the array element.
       Change this value to the value that the application requires. */
    result[idx0] = argInit_real_T();
  }
}

/*
 * Arguments    : double result[30]
 * Return Type  : void
 */
static void argInit_6x5_real_T(double result[30])
{
  int idx0;
  int idx1;

  /* Loop over the array to initialize each element. */
  for (idx0 = 0; idx0 < 6; idx0++) {
    for (idx1 = 0; idx1 < 5; idx1++) {
      /* Set the value of the array element.
         Change this value to the value that the application requires. */
      result[idx0 + 6 * idx1] = argInit_real_T();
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
 * Return Type  : signed char
 */
static signed char argInit_int8_T(void)
{
  return 0;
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
 * Return Type  : unsigned char
 */
static unsigned char argInit_uint8_T(void)
{
  return 0U;
}

/*
 * Arguments    : void
 * Return Type  : void
 */
static void main_ControlLawStep(void)
{
  double q_ref[6];
  double dq_ref[6];
  double ddq_ref[6];
  double q_real[6];
  double dq_real[6];
  double ddq_real[6];
  double dv0[6];
  boolean_T bv7[6];
  signed char iv0[6];
  double dv1[6];
  double dv2[30];
  double dv3[2];
  double q_cmd[6];
  double tau_cmd[6];
  signed char operation_mode_cmd[6];
  unsigned char cst_state[6];

  /* Initialize function 'ControlLawStep' input arguments. */
  /* Initialize function input argument 'q_ref'. */
  argInit_6x1_real_T(q_ref);

  /* Initialize function input argument 'dq_ref'. */
  argInit_6x1_real_T(dq_ref);

  /* Initialize function input argument 'ddq_ref'. */
  argInit_6x1_real_T(ddq_ref);

  /* Initialize function input argument 'q_real'. */
  argInit_6x1_real_T(q_real);

  /* Initialize function input argument 'dq_real'. */
  argInit_6x1_real_T(dq_real);

  /* Initialize function input argument 'ddq_real'. */
  argInit_6x1_real_T(ddq_real);

  /* Initialize function input argument 'tau_real'. */
  /* Initialize function input argument 'cst_selection'. */
  /* Initialize function input argument 'mode_real'. */
  /* Initialize function input argument 'gravity_tau'. */
  /* Initialize function input argument 'cst_parameters'. */
  /* Initialize function input argument 'cst_settings'. */
  /* Call the entry-point 'ControlLawStep'. */
  argInit_6x1_real_T(dv0);
  argInit_6x1_boolean_T(bv7);
  argInit_6x1_int8_T(iv0);
  argInit_6x1_real_T(dv1);
  argInit_6x5_real_T(dv2);
  argInit_2x1_real_T(dv3);
  ControlLawStep(q_ref, dq_ref, ddq_ref, q_real, dq_real, ddq_real, dv0,
                 argInit_uint8_T(), argInit_int8_T(), argInit_boolean_T(),
                 argInit_uint32_T(), bv7, iv0, dv1, argInit_boolean_T(), dv2,
                 dv3, argInit_real_T(), q_cmd, tau_cmd, operation_mode_cmd,
                 cst_state);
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
  ControlLawStep_initialize();

  /* Invoke the entry-point functions.
     You can call entry-point functions multiple times. */
  main_ControlLawStep();

  /* Terminate the application.
     You do not need to do this more than one time. */
  ControlLawStep_terminate();
  return 0;
}

/*
 * File trailer for main.c
 *
 * [EOF]
 */
