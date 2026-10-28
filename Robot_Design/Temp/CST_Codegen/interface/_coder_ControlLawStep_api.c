/*
 * File: _coder_ControlLawStep_api.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 28-Oct-2026 12:48:33
 */

/* Include Files */
#include "tmwtypes.h"
#include "_coder_ControlLawStep_api.h"
#include "_coder_ControlLawStep_mex.h"

/* Variable Definitions */
emlrtCTX emlrtRootTLSGlobal = NULL;
emlrtContext emlrtContextGlobal = { true,/* bFirstTime */
  false,                               /* bInitialized */
  131466U,                             /* fVersionInfo */
  NULL,                                /* fErrorFunction */
  "ControlLawStep",                    /* fFunctionName */
  NULL,                                /* fRTCallStack */
  false,                               /* bDebugMode */
  { 2045744189U, 2170104910U, 2743257031U, 4284093946U },/* fSigWrd */
  NULL                                 /* fSigMem */
};

/* Function Declarations */
static boolean_T (*ab_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId))[6];
static real_T (*b_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId))[6];
static const mxArray *b_emlrt_marshallOut(const int8_T u[6]);
static int8_T (*bb_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId))[6];
static uint8_T c_emlrt_marshallIn(const emlrtStack *sp, const mxArray *run_mode,
  const char_T *identifier);
static const mxArray *c_emlrt_marshallOut(const uint8_T u[6]);
static real_T (*cb_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId))[30];
static uint8_T d_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId);
static real_T (*db_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId))[2];
static int8_T e_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *operation_mode, const char_T *identifier);
static real_T eb_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId);
static real_T (*emlrt_marshallIn(const emlrtStack *sp, const mxArray *q_ref,
  const char_T *identifier))[6];
static const mxArray *emlrt_marshallOut(const real_T u[6]);
static int8_T f_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId);
static boolean_T g_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *controller_enable, const char_T *identifier);
static boolean_T h_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
  const emlrtMsgIdentifier *parentId);
static uint32_T i_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *apply_sequence, const char_T *identifier);
static uint32_T j_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId);
static boolean_T (*k_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *cst_selection, const char_T *identifier))[6];
static boolean_T (*l_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
  const emlrtMsgIdentifier *parentId))[6];
static int8_T (*m_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *mode_real, const char_T *identifier))[6];
static int8_T (*n_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId))[6];
static real_T (*o_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *cst_parameters, const char_T *identifier))[30];
static real_T (*p_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId))[30];
static real_T (*q_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *cst_settings, const char_T *identifier))[2];
static real_T (*r_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId))[2];
static real_T s_emlrt_marshallIn(const emlrtStack *sp, const mxArray *Ts, const
  char_T *identifier);
static real_T t_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId);
static real_T (*u_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId))[6];
static uint8_T v_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId);
static int8_T w_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src, const
  emlrtMsgIdentifier *msgId);
static boolean_T x_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId);
static uint32_T y_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId);

/* Function Definitions */

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 * Return Type  : boolean_T (*)[6]
 */
static boolean_T (*ab_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId))[6]
{
  boolean_T (*ret)[6];
  static const int32_T dims[1] = { 6 };

  emlrtCheckBuiltInR2012b(sp, msgId, src, "logical", false, 1U, dims);
  ret = (boolean_T (*)[6])emlrtMxGetData(src);
  emlrtDestroyArray(&src);
  return ret;
}
/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *u
 *                const emlrtMsgIdentifier *parentId
 * Return Type  : real_T (*)[6]
 */
  static real_T (*b_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
  const emlrtMsgIdentifier *parentId))[6]
{
  real_T (*y)[6];
  y = u_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

/*
 * Arguments    : const int8_T u[6]
 * Return Type  : const mxArray *
 */
static const mxArray *b_emlrt_marshallOut(const int8_T u[6])
{
  const mxArray *y;
  const mxArray *m1;
  static const int32_T iv2[1] = { 0 };

  static const int32_T iv3[1] = { 6 };

  y = NULL;
  m1 = emlrtCreateNumericArray(1, iv2, mxINT8_CLASS, mxREAL);
  emlrtMxSetData((mxArray *)m1, (void *)&u[0]);
  emlrtSetDimensions((mxArray *)m1, iv3, 1);
  emlrtAssign(&y, m1);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 * Return Type  : int8_T (*)[6]
 */
static int8_T (*bb_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId))[6]
{
  int8_T (*ret)[6];
  static const int32_T dims[1] = { 6 };

  emlrtCheckBuiltInR2012b(sp, msgId, src, "int8", false, 1U, dims);
  ret = (int8_T (*)[6])emlrtMxGetData(src);
  emlrtDestroyArray(&src);
  return ret;
}
/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *run_mode
 *                const char_T *identifier
 * Return Type  : uint8_T
 */
  static uint8_T c_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *run_mode, const char_T *identifier)
{
  uint8_T y;
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = d_emlrt_marshallIn(sp, emlrtAlias(run_mode), &thisId);
  emlrtDestroyArray(&run_mode);
  return y;
}

/*
 * Arguments    : const uint8_T u[6]
 * Return Type  : const mxArray *
 */
static const mxArray *c_emlrt_marshallOut(const uint8_T u[6])
{
  const mxArray *y;
  const mxArray *m2;
  static const int32_T iv4[1] = { 0 };

  static const int32_T iv5[1] = { 6 };

  y = NULL;
  m2 = emlrtCreateNumericArray(1, iv4, mxUINT8_CLASS, mxREAL);
  emlrtMxSetData((mxArray *)m2, (void *)&u[0]);
  emlrtSetDimensions((mxArray *)m2, iv5, 1);
  emlrtAssign(&y, m2);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 * Return Type  : real_T (*)[30]
 */
static real_T (*cb_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId))[30]
{
  real_T (*ret)[30];
  static const int32_T dims[2] = { 6, 5 };

  emlrtCheckBuiltInR2012b(sp, msgId, src, "double", false, 2U, dims);
  ret = (real_T (*)[30])emlrtMxGetData(src);
  emlrtDestroyArray(&src);
  return ret;
}
/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *u
 *                const emlrtMsgIdentifier *parentId
 * Return Type  : uint8_T
 */
  static uint8_T d_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
  const emlrtMsgIdentifier *parentId)
{
  uint8_T y;
  y = v_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 * Return Type  : real_T (*)[2]
 */
static real_T (*db_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId))[2]
{
  real_T (*ret)[2];
  static const int32_T dims[1] = { 2 };

  emlrtCheckBuiltInR2012b(sp, msgId, src, "double", false, 1U, dims);
  ret = (real_T (*)[2])emlrtMxGetData(src);
  emlrtDestroyArray(&src);
  return ret;
}
/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *operation_mode
 *                const char_T *identifier
 * Return Type  : int8_T
 */
  static int8_T e_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *operation_mode, const char_T *identifier)
{
  int8_T y;
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = f_emlrt_marshallIn(sp, emlrtAlias(operation_mode), &thisId);
  emlrtDestroyArray(&operation_mode);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 * Return Type  : real_T
 */
static real_T eb_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId)
{
  real_T ret;
  static const int32_T dims = 0;
  emlrtCheckBuiltInR2012b(sp, msgId, src, "double", false, 0U, &dims);
  ret = *(real_T *)emlrtMxGetData(src);
  emlrtDestroyArray(&src);
  return ret;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *q_ref
 *                const char_T *identifier
 * Return Type  : real_T (*)[6]
 */
static real_T (*emlrt_marshallIn(const emlrtStack *sp, const mxArray *q_ref,
  const char_T *identifier))[6]
{
  real_T (*y)[6];
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = b_emlrt_marshallIn(sp, emlrtAlias(q_ref), &thisId);
  emlrtDestroyArray(&q_ref);
  return y;
}
/*
 * Arguments    : const real_T u[6]
 * Return Type  : const mxArray *
 */
  static const mxArray *emlrt_marshallOut(const real_T u[6])
{
  const mxArray *y;
  const mxArray *m0;
  static const int32_T iv0[1] = { 0 };

  static const int32_T iv1[1] = { 6 };

  y = NULL;
  m0 = emlrtCreateNumericArray(1, iv0, mxDOUBLE_CLASS, mxREAL);
  emlrtMxSetData((mxArray *)m0, (void *)&u[0]);
  emlrtSetDimensions((mxArray *)m0, iv1, 1);
  emlrtAssign(&y, m0);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *u
 *                const emlrtMsgIdentifier *parentId
 * Return Type  : int8_T
 */
static int8_T f_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId)
{
  int8_T y;
  y = w_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *controller_enable
 *                const char_T *identifier
 * Return Type  : boolean_T
 */
static boolean_T g_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *controller_enable, const char_T *identifier)
{
  boolean_T y;
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = h_emlrt_marshallIn(sp, emlrtAlias(controller_enable), &thisId);
  emlrtDestroyArray(&controller_enable);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *u
 *                const emlrtMsgIdentifier *parentId
 * Return Type  : boolean_T
 */
static boolean_T h_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
  const emlrtMsgIdentifier *parentId)
{
  boolean_T y;
  y = x_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *apply_sequence
 *                const char_T *identifier
 * Return Type  : uint32_T
 */
static uint32_T i_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *apply_sequence, const char_T *identifier)
{
  uint32_T y;
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = j_emlrt_marshallIn(sp, emlrtAlias(apply_sequence), &thisId);
  emlrtDestroyArray(&apply_sequence);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *u
 *                const emlrtMsgIdentifier *parentId
 * Return Type  : uint32_T
 */
static uint32_T j_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId)
{
  uint32_T y;
  y = y_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *cst_selection
 *                const char_T *identifier
 * Return Type  : boolean_T (*)[6]
 */
static boolean_T (*k_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *cst_selection, const char_T *identifier))[6]
{
  boolean_T (*y)[6];
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = l_emlrt_marshallIn(sp, emlrtAlias(cst_selection), &thisId);
  emlrtDestroyArray(&cst_selection);
  return y;
}
/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *u
 *                const emlrtMsgIdentifier *parentId
 * Return Type  : boolean_T (*)[6]
 */
  static boolean_T (*l_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
  const emlrtMsgIdentifier *parentId))[6]
{
  boolean_T (*y)[6];
  y = ab_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *mode_real
 *                const char_T *identifier
 * Return Type  : int8_T (*)[6]
 */
static int8_T (*m_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *mode_real, const char_T *identifier))[6]
{
  int8_T (*y)[6];
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = n_emlrt_marshallIn(sp, emlrtAlias(mode_real), &thisId);
  emlrtDestroyArray(&mode_real);
  return y;
}
/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *u
 *                const emlrtMsgIdentifier *parentId
 * Return Type  : int8_T (*)[6]
 */
  static int8_T (*n_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
  const emlrtMsgIdentifier *parentId))[6]
{
  int8_T (*y)[6];
  y = bb_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *cst_parameters
 *                const char_T *identifier
 * Return Type  : real_T (*)[30]
 */
static real_T (*o_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *cst_parameters, const char_T *identifier))[30]
{
  real_T (*y)[30];
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = p_emlrt_marshallIn(sp, emlrtAlias(cst_parameters), &thisId);
  emlrtDestroyArray(&cst_parameters);
  return y;
}
/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *u
 *                const emlrtMsgIdentifier *parentId
 * Return Type  : real_T (*)[30]
 */
  static real_T (*p_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
  const emlrtMsgIdentifier *parentId))[30]
{
  real_T (*y)[30];
  y = cb_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *cst_settings
 *                const char_T *identifier
 * Return Type  : real_T (*)[2]
 */
static real_T (*q_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *cst_settings, const char_T *identifier))[2]
{
  real_T (*y)[2];
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = r_emlrt_marshallIn(sp, emlrtAlias(cst_settings), &thisId);
  emlrtDestroyArray(&cst_settings);
  return y;
}
/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *u
 *                const emlrtMsgIdentifier *parentId
 * Return Type  : real_T (*)[2]
 */
  static real_T (*r_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
  const emlrtMsgIdentifier *parentId))[2]
{
  real_T (*y)[2];
  y = db_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *Ts
 *                const char_T *identifier
 * Return Type  : real_T
 */
static real_T s_emlrt_marshallIn(const emlrtStack *sp, const mxArray *Ts, const
  char_T *identifier)
{
  real_T y;
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = t_emlrt_marshallIn(sp, emlrtAlias(Ts), &thisId);
  emlrtDestroyArray(&Ts);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *u
 *                const emlrtMsgIdentifier *parentId
 * Return Type  : real_T
 */
static real_T t_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId)
{
  real_T y;
  y = eb_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 * Return Type  : real_T (*)[6]
 */
static real_T (*u_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId))[6]
{
  real_T (*ret)[6];
  static const int32_T dims[1] = { 6 };

  emlrtCheckBuiltInR2012b(sp, msgId, src, "double", false, 1U, dims);
  ret = (real_T (*)[6])emlrtMxGetData(src);
  emlrtDestroyArray(&src);
  return ret;
}
/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 * Return Type  : uint8_T
 */
  static uint8_T v_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId)
{
  uint8_T ret;
  static const int32_T dims = 0;
  emlrtCheckBuiltInR2012b(sp, msgId, src, "uint8", false, 0U, &dims);
  ret = *(uint8_T *)emlrtMxGetData(src);
  emlrtDestroyArray(&src);
  return ret;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 * Return Type  : int8_T
 */
static int8_T w_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src, const
  emlrtMsgIdentifier *msgId)
{
  int8_T ret;
  static const int32_T dims = 0;
  emlrtCheckBuiltInR2012b(sp, msgId, src, "int8", false, 0U, &dims);
  ret = *(int8_T *)emlrtMxGetData(src);
  emlrtDestroyArray(&src);
  return ret;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 * Return Type  : boolean_T
 */
static boolean_T x_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId)
{
  boolean_T ret;
  static const int32_T dims = 0;
  emlrtCheckBuiltInR2012b(sp, msgId, src, "logical", false, 0U, &dims);
  ret = *emlrtMxGetLogicals(src);
  emlrtDestroyArray(&src);
  return ret;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 * Return Type  : uint32_T
 */
static uint32_T y_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId)
{
  uint32_T ret;
  static const int32_T dims = 0;
  emlrtCheckBuiltInR2012b(sp, msgId, src, "uint32", false, 0U, &dims);
  ret = *(uint32_T *)emlrtMxGetData(src);
  emlrtDestroyArray(&src);
  return ret;
}

/*
 * Arguments    : const mxArray * const prhs[18]
 *                int32_T nlhs
 *                const mxArray *plhs[4]
 * Return Type  : void
 */
void ControlLawStep_api(const mxArray * const prhs[18], int32_T nlhs, const
  mxArray *plhs[4])
{
  real_T (*q_cmd)[6];
  real_T (*tau_cmd)[6];
  int8_T (*operation_mode_cmd)[6];
  uint8_T (*cst_state)[6];
  real_T (*q_ref)[6];
  real_T (*dq_ref)[6];
  real_T (*ddq_ref)[6];
  real_T (*q_real)[6];
  real_T (*dq_real)[6];
  real_T (*ddq_real)[6];
  real_T (*tau_real)[6];
  uint8_T run_mode;
  int8_T operation_mode;
  boolean_T controller_enable;
  uint32_T apply_sequence;
  boolean_T (*cst_selection)[6];
  int8_T (*mode_real)[6];
  real_T (*gravity_tau)[6];
  boolean_T gravity_valid;
  real_T (*cst_parameters)[30];
  real_T (*cst_settings)[2];
  real_T Ts;
  emlrtStack st = { NULL,              /* site */
    NULL,                              /* tls */
    NULL                               /* prev */
  };

  st.tls = emlrtRootTLSGlobal;
  q_cmd = (real_T (*)[6])mxMalloc(sizeof(real_T [6]));
  tau_cmd = (real_T (*)[6])mxMalloc(sizeof(real_T [6]));
  operation_mode_cmd = (int8_T (*)[6])mxMalloc(sizeof(int8_T [6]));
  cst_state = (uint8_T (*)[6])mxMalloc(sizeof(uint8_T [6]));

  /* Marshall function inputs */
  q_ref = emlrt_marshallIn(&st, emlrtAlias(prhs[0]), "q_ref");
  dq_ref = emlrt_marshallIn(&st, emlrtAlias(prhs[1]), "dq_ref");
  ddq_ref = emlrt_marshallIn(&st, emlrtAlias(prhs[2]), "ddq_ref");
  q_real = emlrt_marshallIn(&st, emlrtAlias(prhs[3]), "q_real");
  dq_real = emlrt_marshallIn(&st, emlrtAlias(prhs[4]), "dq_real");
  ddq_real = emlrt_marshallIn(&st, emlrtAlias(prhs[5]), "ddq_real");
  tau_real = emlrt_marshallIn(&st, emlrtAlias(prhs[6]), "tau_real");
  run_mode = c_emlrt_marshallIn(&st, emlrtAliasP(prhs[7]), "run_mode");
  operation_mode = e_emlrt_marshallIn(&st, emlrtAliasP(prhs[8]),
    "operation_mode");
  controller_enable = g_emlrt_marshallIn(&st, emlrtAliasP(prhs[9]),
    "controller_enable");
  apply_sequence = i_emlrt_marshallIn(&st, emlrtAliasP(prhs[10]),
    "apply_sequence");
  cst_selection = k_emlrt_marshallIn(&st, emlrtAlias(prhs[11]), "cst_selection");
  mode_real = m_emlrt_marshallIn(&st, emlrtAlias(prhs[12]), "mode_real");
  gravity_tau = emlrt_marshallIn(&st, emlrtAlias(prhs[13]), "gravity_tau");
  gravity_valid = g_emlrt_marshallIn(&st, emlrtAliasP(prhs[14]), "gravity_valid");
  cst_parameters = o_emlrt_marshallIn(&st, emlrtAlias(prhs[15]),
    "cst_parameters");
  cst_settings = q_emlrt_marshallIn(&st, emlrtAlias(prhs[16]), "cst_settings");
  Ts = s_emlrt_marshallIn(&st, emlrtAliasP(prhs[17]), "Ts");

  /* Invoke the target function */
  ControlLawStep(*q_ref, *dq_ref, *ddq_ref, *q_real, *dq_real, *ddq_real,
                 *tau_real, run_mode, operation_mode, controller_enable,
                 apply_sequence, *cst_selection, *mode_real, *gravity_tau,
                 gravity_valid, *cst_parameters, *cst_settings, Ts, *q_cmd,
                 *tau_cmd, *operation_mode_cmd, *cst_state);

  /* Marshall function outputs */
  plhs[0] = emlrt_marshallOut(*q_cmd);
  if (nlhs > 1) {
    plhs[1] = emlrt_marshallOut(*tau_cmd);
  }

  if (nlhs > 2) {
    plhs[2] = b_emlrt_marshallOut(*operation_mode_cmd);
  }

  if (nlhs > 3) {
    plhs[3] = c_emlrt_marshallOut(*cst_state);
  }
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void ControlLawStep_atexit(void)
{
  emlrtStack st = { NULL,              /* site */
    NULL,                              /* tls */
    NULL                               /* prev */
  };

  mexFunctionCreateRootTLS();
  st.tls = emlrtRootTLSGlobal;
  emlrtEnterRtStackR2012b(&st);
  emlrtLeaveRtStackR2012b(&st);
  emlrtDestroyRootTLS(&emlrtRootTLSGlobal);
  ControlLawStep_xil_terminate();
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void ControlLawStep_initialize(void)
{
  emlrtStack st = { NULL,              /* site */
    NULL,                              /* tls */
    NULL                               /* prev */
  };

  mexFunctionCreateRootTLS();
  st.tls = emlrtRootTLSGlobal;
  emlrtClearAllocCountR2012b(&st, false, 0U, 0);
  emlrtEnterRtStackR2012b(&st);
  emlrtFirstTimeR2012b(emlrtRootTLSGlobal);
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void ControlLawStep_terminate(void)
{
  emlrtStack st = { NULL,              /* site */
    NULL,                              /* tls */
    NULL                               /* prev */
  };

  st.tls = emlrtRootTLSGlobal;
  emlrtLeaveRtStackR2012b(&st);
  emlrtDestroyRootTLS(&emlrtRootTLSGlobal);
}

/*
 * File trailer for _coder_ControlLawStep_api.c
 *
 * [EOF]
 */
