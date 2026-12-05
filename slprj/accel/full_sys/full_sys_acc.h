#ifndef RTW_HEADER_full_sys_acc_h_
#define RTW_HEADER_full_sys_acc_h_
#include <stddef.h>
#include <float.h>
#include <string.h>
#ifndef full_sys_acc_COMMON_INCLUDES_
#define full_sys_acc_COMMON_INCLUDES_
#include <stdlib.h>
#define S_FUNCTION_NAME simulink_only_sfcn 
#define S_FUNCTION_LEVEL 2
#define RTW_GENERATED_S_FUNCTION
#include "rtwtypes.h"
#include "simstruc.h"
#include "fixedpoint.h"
#endif
#include "full_sys_acc_types.h"
#include "multiword_types.h"
#include "mwmathutil.h"
#include "rtGetInf.h"
#include "rt_defines.h"
#include "rt_nonfinite.h"
typedef struct { real_T B_7_3_0 ; real_T B_7_5_0 ; real_T B_7_6_0 ; real_T
B_7_8_0 ; real_T B_7_11_0 ; real_T B_7_22_0 ; real_T B_7_28_0 ; real_T
B_7_35_0 ; real_T B_7_37_0 ; real_T B_7_38_0 [ 19 ] ; real_T B_7_38_1 [ 12 ]
; real_T B_7_42_0 ; real_T B_7_52_0 ; real_T B_7_53_0 ; real_T B_7_54_0 ;
real_T B_7_58_0 ; real_T B_7_59_0 ; real_T B_7_60_0 ; real_T B_7_61_0 ;
real_T B_7_62_0 ; real_T B_7_65_0 ; real_T B_7_69_0 ; real_T B_7_70_0 ;
real_T B_7_75_0 ; real_T B_7_79_0 ; real_T B_7_83_0 ; real_T B_7_90_0 ;
real_T B_7_92_0 ; real_T B_7_96_0 ; real_T B_7_115_0 ; real_T B_7_120_0 ;
real_T B_7_122_0 ; real_T B_7_125_0 ; real_T B_7_127_0 ; real_T B_7_131_0 ;
real_T B_7_135_0 ; real_T B_7_137_0 ; real_T B_7_140_0 ; real_T B_7_142_0 ;
real_T B_7_146_0 ; real_T B_7_0_0 [ 12 ] ; real_T B_7_1_0 ; real_T B_7_2_0 ;
real_T B_7_3_0_m ; real_T B_7_4_0 ; real_T B_7_5_0_c ; real_T B_7_6_0_k ;
real_T B_7_7_0 ; real_T B_7_8_0_c ; real_T B_7_9_0 ; real_T B_7_10_0 ; real_T
B_7_11_0_b ; real_T B_7_12_0 ; real_T B_7_13_0 ; real_T B_7_14_0 ; }
B_full_sys_T ; typedef struct { real_T Currentfilter_states ; real_T
inti_DSTATE ; real_T DiscreteTimeIntegrator_DSTATE ; real_T StateSpace_DSTATE
[ 6 ] ; real_T itinit1_PreviousInput ; real_T itinit_PreviousInput ; real_T
Memory2_PreviousInput ; real_T nextTime ; int64_T numCompleteCycles ; struct
{ real_T modelTStart ; } VariableTimeDelay_RWORK ; struct { void * AS ; void
* BS ; void * CS ; void * DS ; void * DX_COL ; void * BD_COL ; void * TMP1 ;
void * TMP2 ; void * XTMP ; void * SWITCH_STATUS ; void * SWITCH_STATUS_INIT
; void * SW_CHG ; void * G_STATE ; void * USWLAST ; void * XKM12 ; void *
XKP12 ; void * XLAST ; void * ULAST ; void * IDX_SW_CHG ; void * Y_SWITCH ;
void * SWITCH_TYPES ; void * IDX_OUT_SW ; void * SWITCH_TOPO_SAVED_IDX ; void
* SWITCH_MAP ; } StateSpace_PWORK ; void * INVERTER_PWORK [ 5 ] ; struct {
void * TUbufferPtrs [ 2 ] ; } VariableTimeDelay_PWORK ; void * Scope4_PWORK ;
int32_T justEnabled ; int32_T currentValue ; int32_T
TmpAtomicSubsysAtSwitch2Inport3_sysIdxToRun ; int32_T
TmpAtomicSubsysAtSwitch2Inport3_sysIdxToRun_g ; int32_T
TmpAtomicSubsysAtMultiportSwitch1Inport3_sysIdxToRun ; int32_T
TmpAtomicSubsysAtMultiportSwitch1Inport2_sysIdxToRun ; int32_T
TmpAtomicSubsysAtMultiportSwitch1Inport3_sysIdxToRun_j ; int32_T
TmpAtomicSubsysAtMultiportSwitch1Inport4_sysIdxToRun ; int32_T
TmpAtomicSubsysAtMultiportSwitch1Inport5_sysIdxToRun ; int_T StateSpace_IWORK
[ 11 ] ; struct { int_T Tail ; int_T Head ; int_T Last ; int_T
CircularBufSize ; int_T MaxNewBufSize ; } VariableTimeDelay_IWORK ; int8_T
inti_PrevResetState ; uint8_T inti_IC_LOADING ; uint8_T inti_NumInitCond ;
uint8_T DiscreteTimeIntegrator_NumInitCond ; boolean_T
RelationalOperator_Mode ; boolean_T RelationalOperator1_Mode ; char_T
pad_RelationalOperator1_Mode [ 6 ] ; } DW_full_sys_T ; typedef struct {
real_T RelationalOperator_RelopInput_ZC ; real_T
RelationalOperator1_RelopInput_ZC ; } ZCV_full_sys_T ; typedef struct {
ZCSigState RelationalOperator_RelopInput_ZCE ; ZCSigState
RelationalOperator1_RelopInput_ZCE ; } PrevZCX_full_sys_T ; typedef struct {
const real_T B_7_0_0 ; const real_T B_7_1_0 ; const real_T B_7_2_0 ; }
ConstB_full_sys_T ;
#define full_sys_rtC(S) ((ConstB_full_sys_T *) _ssGetConstBlockIO(S))
struct P_full_sys_T_ { real_T P_0 ; real_T P_1 ; real_T P_2 ; real_T P_3 ;
real_T P_4 ; real_T P_5 ; real_T P_6 ; real_T P_7 ; real_T P_8 [ 2 ] ; real_T
P_9 ; real_T P_10 ; real_T P_11 ; real_T P_12 ; real_T P_13 ; real_T P_14 ;
real_T P_15 ; real_T P_16 ; real_T P_17 ; real_T P_18 ; real_T P_19 [ 2 ] ;
real_T P_20 [ 36 ] ; real_T P_21 [ 2 ] ; real_T P_22 [ 78 ] ; real_T P_23 [ 2
] ; real_T P_24 [ 114 ] ; real_T P_25 [ 2 ] ; real_T P_26 [ 247 ] ; real_T
P_27 [ 2 ] ; real_T P_28 [ 6 ] ; real_T P_29 ; real_T P_30 ; real_T P_31 ;
real_T P_32 ; real_T P_33 ; real_T P_34 ; real_T P_35 ; real_T P_36 ; real_T
P_37 ; real_T P_38 ; real_T P_39 ; real_T P_40 ; real_T P_41 ; real_T P_42 ;
real_T P_43 ; real_T P_44 ; real_T P_45 ; real_T P_46 ; real_T P_47 ; real_T
P_48 ; real_T P_49 ; real_T P_50 ; real_T P_51 ; real_T P_52 [ 3 ] ; real_T
P_53 [ 3 ] ; real_T P_54 ; real_T P_55 ; real_T P_56 ; real_T P_57 ; real_T
P_58 [ 3 ] ; real_T P_59 [ 3 ] ; real_T P_60 [ 12 ] ; real_T P_61 ; real_T
P_62 ; real_T P_63 ; real_T P_64 ; real_T P_65 ; real_T P_66 ; real_T P_67 ;
real_T P_68 ; real_T P_69 ; real_T P_70 ; real_T P_71 ; real_T P_72 ; real_T
P_73 ; real_T P_74 ; } ; extern P_full_sys_T full_sys_rtDefaultP ; extern
const ConstB_full_sys_T full_sys_rtInvariant ;
#endif
