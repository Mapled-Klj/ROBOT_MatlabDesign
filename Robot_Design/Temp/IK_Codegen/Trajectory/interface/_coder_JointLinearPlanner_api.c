/*
 * File: _coder_JointLinearPlanner_api.c
 *
 * MATLAB Coder version            : 4.0
 * C/C++ source code generated on  : 25-Oct-2026 11:56:18
 */

/* Include Files */
#include "tmwtypes.h"
#include "_coder_JointLinearPlanner_api.h"
#include "_coder_JointLinearPlanner_mex.h"

/* Variable Definitions */
emlrtCTX emlrtRootTLSGlobal = NULL;
emlrtContext emlrtContextGlobal = { true,/* bFirstTime */
  false,                               /* bInitialized */
  131466U,                             /* fVersionInfo */
  NULL,                                /* fErrorFunction */
  "JointLinearPlanner",                /* fFunctionName */
  NULL,                                /* fRTCallStack */
  false,                               /* bDebugMode */
  { 2045744189U, 2170104910U, 2743257031U, 4284093946U },/* fSigWrd */
  NULL                                 /* fSigMem */
};

/* Function Declarations */
static real_T (*b_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId))[14];
static real_T c_emlrt_marshallIn(const emlrtStack *sp, const mxArray *Ts, const
  char_T *identifier);
static real_T d_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId);
static real_T (*e_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *chain_axis_map, const char_T *identifier))[28];
static real_T (*emlrt_marshallIn(const emlrtStack *sp, const mxArray *q_goal,
  const char_T *identifier))[14];
static const mxArray *emlrt_marshallOut(const real_T u[14]);
static real_T (*f_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId))[28];
static uint32_T g_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *apply_sequence, const char_T *identifier);
static uint32_T h_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId);
static boolean_T i_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *controller_enable, const char_T *identifier);
static boolean_T j_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
  const emlrtMsgIdentifier *parentId);
static real_T (*k_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId))[14];
static real_T l_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src, const
  emlrtMsgIdentifier *msgId);
static real_T (*m_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId))[28];
static uint32_T n_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId);
static boolean_T o_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId);

/* Function Definitions */

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *u
 *                const emlrtMsgIdentifier *parentId
 * Return Type  : real_T (*)[14]
 */
static real_T (*b_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId))[14]
{
  real_T (*y)[14];
  y = k_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}
/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *Ts
 *                const char_T *identifier
 * Return Type  : real_T
 */
  static real_T c_emlrt_marshallIn(const emlrtStack *sp, const mxArray *Ts,
  const char_T *identifier)
{
  real_T y;
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = d_emlrt_marshallIn(sp, emlrtAlias(Ts), &thisId);
  emlrtDestroyArray(&Ts);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *u
 *                const emlrtMsgIdentifier *parentId
 * Return Type  : real_T
 */
static real_T d_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId)
{
  real_T y;
  y = l_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *chain_axis_map
 *                const char_T *identifier
 * Return Type  : real_T (*)[28]
 */
static real_T (*e_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *chain_axis_map, const char_T *identifier))[28]
{
  real_T (*y)[28];
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = f_emlrt_marshallIn(sp, emlrtAlias(chain_axis_map), &thisId);
  emlrtDestroyArray(&chain_axis_map);
  return y;
}
/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *q_goal
 *                const char_T *identifier
 * Return Type  : real_T (*)[14]
 */
  static real_T (*emlrt_marshallIn(const emlrtStack *sp, const mxArray *q_goal,
  const char_T *identifier))[14]
{
  real_T (*y)[14];
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = b_emlrt_marshallIn(sp, emlrtAlias(q_goal), &thisId);
  emlrtDestroyArray(&q_goal);
  return y;
}

/*
 * Arguments    : const real_T u[14]
 * Return Type  : const mxArray *
 */
static const mxArray *emlrt_marshallOut(const real_T u[14])
{
  const mxArray *y;
  const mxArray *m0;
  static const int32_T iv0[1] = { 0 };

  static const int32_T iv1[1] = { 14 };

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
 * Return Type  : real_T (*)[28]
 */
static real_T (*f_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId))[28]
{
  real_T (*y)[28];
  y = m_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}
/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *apply_sequence
 *                const char_T *identifier
 * Return Type  : uint32_T
 */
  static uint32_T g_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *apply_sequence, const char_T *identifier)
{
  uint32_T y;
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = h_emlrt_marshallIn(sp, emlrtAlias(apply_sequence), &thisId);
  emlrtDestroyArray(&apply_sequence);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *u
 *                const emlrtMsgIdentifier *parentId
 * Return Type  : uint32_T
 */
static uint32_T h_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u, const
  emlrtMsgIdentifier *parentId)
{
  uint32_T y;
  y = n_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *controller_enable
 *                const char_T *identifier
 * Return Type  : boolean_T
 */
static boolean_T i_emlrt_marshallIn(const emlrtStack *sp, const mxArray
  *controller_enable, const char_T *identifier)
{
  boolean_T y;
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  y = j_emlrt_marshallIn(sp, emlrtAlias(controller_enable), &thisId);
  emlrtDestroyArray(&controller_enable);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *u
 *                const emlrtMsgIdentifier *parentId
 * Return Type  : boolean_T
 */
static boolean_T j_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
  const emlrtMsgIdentifier *parentId)
{
  boolean_T y;
  y = o_emlrt_marshallIn(sp, emlrtAlias(u), parentId);
  emlrtDestroyArray(&u);
  return y;
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 * Return Type  : real_T (*)[14]
 */
static real_T (*k_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId))[14]
{
  real_T (*ret)[14];
  static const int32_T dims[1] = { 14 };

  emlrtCheckBuiltInR2012b(sp, msgId, src, "double", false, 1U, dims);
  ret = (real_T (*)[14])emlrtMxGetData(src);
  emlrtDestroyArray(&src);
  return ret;
}
/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 * Return Type  : real_T
 */
  static real_T l_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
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
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 * Return Type  : real_T (*)[28]
 */
static real_T (*m_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
  const emlrtMsgIdentifier *msgId))[28]
{
  real_T (*ret)[28];
  static const int32_T dims[2] = { 14, 2 };

  emlrtCheckBuiltInR2012b(sp, msgId, src, "double", false, 2U, dims);
  ret = (real_T (*)[28])emlrtMxGetData(src);
  emlrtDestroyArray(&src);
  return ret;
}
/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 * Return Type  : uint32_T
 */
  static uint32_T n_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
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
 * Arguments    : const emlrtStack *sp
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 * Return Type  : boolean_T
 */
static boolean_T o_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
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
 * Arguments    : const mxArray * const prhs[11]
 *                int32_T nlhs
 *                const mxArray *plhs[3]
 * Return Type  : void
 */
void JointLinearPlanner_api(const mxArray * const prhs[11], int32_T nlhs, const
  mxArray *plhs[3])
{
  real_T (*q_ref)[14];
  real_T (*dq_ref)[14];
  real_T (*ddq_ref)[14];
  real_T (*q_goal)[14];
  real_T (*q_goal_ik)[14];
  real_T (*q_real)[14];
  real_T (*dq_real)[14];
  real_T (*velocity_limit)[14];
  real_T Ts;
  real_T command_mode;
  real_T chain_selection;
  real_T (*chain_axis_map)[28];
  uint32_T apply_sequence;
  boolean_T controller_enable;
  emlrtStack st = { NULL,              /* site */
    NULL,                              /* tls */
    NULL                               /* prev */
  };

  st.tls = emlrtRootTLSGlobal;
  q_ref = (real_T (*)[14])mxMalloc(sizeof(real_T [14]));
  dq_ref = (real_T (*)[14])mxMalloc(sizeof(real_T [14]));
  ddq_ref = (real_T (*)[14])mxMalloc(sizeof(real_T [14]));

  /* Marshall function inputs */
  q_goal = emlrt_marshallIn(&st, emlrtAlias(prhs[0]), "q_goal");
  q_goal_ik = emlrt_marshallIn(&st, emlrtAlias(prhs[1]), "q_goal_ik");
  q_real = emlrt_marshallIn(&st, emlrtAlias(prhs[2]), "q_real");
  dq_real = emlrt_marshallIn(&st, emlrtAlias(prhs[3]), "dq_real");
  velocity_limit = emlrt_marshallIn(&st, emlrtAlias(prhs[4]), "velocity_limit");
  Ts = c_emlrt_marshallIn(&st, emlrtAliasP(prhs[5]), "Ts");
  command_mode = c_emlrt_marshallIn(&st, emlrtAliasP(prhs[6]), "command_mode");
  chain_selection = c_emlrt_marshallIn(&st, emlrtAliasP(prhs[7]),
    "chain_selection");
  chain_axis_map = e_emlrt_marshallIn(&st, emlrtAlias(prhs[8]), "chain_axis_map");
  apply_sequence = g_emlrt_marshallIn(&st, emlrtAliasP(prhs[9]),
    "apply_sequence");
  controller_enable = i_emlrt_marshallIn(&st, emlrtAliasP(prhs[10]),
    "controller_enable");

  /* Invoke the target function */
  JointLinearPlanner(*q_goal, *q_goal_ik, *q_real, *dq_real, *velocity_limit, Ts,
                     command_mode, chain_selection, *chain_axis_map,
                     apply_sequence, controller_enable, *q_ref, *dq_ref,
                     *ddq_ref);

  /* Marshall function outputs */
  plhs[0] = emlrt_marshallOut(*q_ref);
  if (nlhs > 1) {
    plhs[1] = emlrt_marshallOut(*dq_ref);
  }

  if (nlhs > 2) {
    plhs[2] = emlrt_marshallOut(*ddq_ref);
  }
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void JointLinearPlanner_atexit(void)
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
  JointLinearPlanner_xil_terminate();
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void JointLinearPlanner_initialize(void)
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
void JointLinearPlanner_terminate(void)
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
 * File trailer for _coder_JointLinearPlanner_api.c
 *
 * [EOF]
 */
