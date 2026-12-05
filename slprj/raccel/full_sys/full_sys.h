#ifndef RTW_HEADER_full_sys_h_
#define RTW_HEADER_full_sys_h_
#include <stddef.h>
#include <float.h>
#include <string.h>
#include "rtw_modelmap.h"
#ifndef full_sys_COMMON_INCLUDES_
#define full_sys_COMMON_INCLUDES_
#include <stdlib.h>
#include "rtwtypes.h"
#include "simtarget/slSimTgtSigstreamRTW.h"
#include "simtarget/slSimTgtSlioCoreRTW.h"
#include "simtarget/slSimTgtSlioClientsRTW.h"
#include "simtarget/slSimTgtSlioSdiRTW.h"
#include "sigstream_rtw.h"
#include "simstruc.h"
#include "fixedpoint.h"
#include "raccel.h"
#include "slsv_diagnostic_codegen_c_api.h"
#include "rt_logging.h"
#include "dt_info.h"
#include "ext_work.h"
#endif
#include "full_sys_types.h"
#include "multiword_types.h"
#include "mwmathutil.h"
#include "rtGetInf.h"
#include "rt_defines.h"
#include "rt_nonfinite.h"
#define MODEL_NAME full_sys
#define NSAMPLE_TIMES (5) 
#define NINPUTS (0)       
#define NOUTPUTS (0)     
#define NBLOCKIO (38) 
#define NUM_ZC_EVENTS (0) 
#ifndef NCSTATES
#define NCSTATES (0)   
#elif NCSTATES != 0
#error Invalid specification of NCSTATES defined in compiler command
#endif
#ifndef rtmGetDataMapInfo
#define rtmGetDataMapInfo(rtm) (*rt_dataMapInfoPtr)
#endif
#ifndef rtmSetDataMapInfo
#define rtmSetDataMapInfo(rtm, val) (rt_dataMapInfoPtr = &val)
#endif
#ifndef IN_RACCEL_MAIN
#endif
typedef struct { real_T li3sjxy4us ; real_T k5nbgdao23 ; real_T jm0fepi5hy ;
real_T jv5ez2v0jg ; real_T jopvyc0gv2 ; real_T gjfne5j4k4 ; real_T a554efmfhn
; real_T ej0kjicomg ; real_T ak32cdspnf ; real_T pzbu3qld2d [ 19 ] ; real_T
epaqtk3cja [ 12 ] ; real_T jpckkkfzax ; real_T bhdace0fwy ; real_T lrowvh1vz5
; real_T jvdkfyqgfr ; real_T ivdydyjay5 ; real_T jtceafxzhe ; real_T
ff14xrgbyc ; real_T a3yghnp13h ; real_T l2xc1zs2cs ; real_T a3u11f1k3e ;
real_T lmwx5pbjmm ; real_T gx50s4441o ; real_T kiv3pkk1kn ; real_T ckh3c5i4lj
; real_T afgvqcd1sf ; real_T lklzs2hass ; real_T p1mco2igwb ; real_T
cnj0q32jqr ; real_T in0hdnitgm ; real_T cte4udvwnz ; real_T cwlkyq0h1t ;
real_T ngerahvzgz ; real_T ovc5h2apbk ; real_T nb1iuvxsan ; real_T ibcg32icm5
; real_T gqwjymnck4 ; real_T fhzakorsbe ; } B ; typedef struct { real_T
en0plv4k2c ; real_T fkjvoa3cjk ; real_T lkl5kb0aas ; real_T lc3ksudrjg [ 6 ]
; real_T eha0ncbp1n ; real_T c5ajlc0mfe ; real_T lk0mznfi2g ; real_T
mlafn5tdws ; int64_T ld1h5zmwhf ; struct { real_T modelTStart ; } hgk5bsgydi
; struct { void * AS ; void * BS ; void * CS ; void * DS ; void * DX_COL ;
void * BD_COL ; void * TMP1 ; void * TMP2 ; void * XTMP ; void *
SWITCH_STATUS ; void * SWITCH_STATUS_INIT ; void * SW_CHG ; void * G_STATE ;
void * USWLAST ; void * XKM12 ; void * XKP12 ; void * XLAST ; void * ULAST ;
void * IDX_SW_CHG ; void * Y_SWITCH ; void * SWITCH_TYPES ; void * IDX_OUT_SW
; void * SWITCH_TOPO_SAVED_IDX ; void * SWITCH_MAP ; } acravwmzrm ; struct {
void * TUbufferPtrs [ 2 ] ; } md5dd0ek23 ; struct { void * LoggedData ; }
kfu3roezn1 ; struct { void * LoggedData [ 5 ] ; } i5pyrxx1ol ; int32_T
hrhrz5nx05 ; int32_T hfz4qdsjaw ; int_T jvaf50dxpe [ 11 ] ; struct { int_T
Tail ; int_T Head ; int_T Last ; int_T CircularBufSize ; int_T MaxNewBufSize
; } oa20ztgur3 ; int8_T nnrtmdoux2 ; uint8_T pynvh21dnt ; boolean_T
ke5ctgsdl2 ; boolean_T fg2k1klecc ; } DW ; typedef struct { real_T esthz3dzfe
; real_T f5exq0x5pw ; } ZCV ; typedef struct { rtwCAPI_ModelMappingInfo mmi ;
} DataMapInfo ; struct P_ { real_T Battery2_BatType ; real_T
RepeatingSequence_rep_seq_y [ 3 ] ; real_T RepeatingSequence1_rep_seq_y [ 3 ]
; real_T Saturation_UpperSat ; real_T Saturation_LowerSat ; real_T
Constant_Value ; real_T Constant_Value_lr2ifdmtg1 ; real_T
Constant_Value_hk5l1gxrlr ; real_T itinit1_InitialCondition ; real_T R2_Gain
; real_T Currentfilter_NumCoef ; real_T Currentfilter_DenCoef [ 2 ] ; real_T
Currentfilter_InitialStates ; real_T itinit_InitialCondition ; real_T
inti_gainval ; real_T inti_UpperSat ; real_T inti_LowerSat ; real_T Gain_Gain
; real_T R3_Gain ; real_T DiscreteTimeIntegrator_gainval ; real_T
DiscreteTimeIntegrator_IC ; real_T Memory2_InitialCondition ; real_T
StateSpace_AS_param [ 36 ] ; real_T StateSpace_BS_param [ 78 ] ; real_T
StateSpace_CS_param [ 114 ] ; real_T StateSpace_DS_param [ 247 ] ; real_T
StateSpace_X0_param [ 6 ] ; real_T donotdeletethisgain_Gain ; real_T
Gain4_Gain ; real_T Gain1_Gain ; real_T Gain2_Gain ; real_T R1_Gain ; real_T
PulseGenerator_Amp ; real_T PulseGenerator_Period ; real_T
PulseGenerator_Duty ; real_T PulseGenerator_PhaseDelay ; real_T
VariableTimeDelay_MaxDelay ; real_T VariableTimeDelay_InitOutput ; real_T
donotdeletethisgain_Gain_fg4io11mnq ; real_T SineWave_Amp ; real_T
SineWave_Bias ; real_T SineWave_Freq ; real_T SineWave_Phase ; real_T
LookUpTable1_bp01Data [ 3 ] ; real_T donotdeletethisgain_Gain_kxf3va355p ;
real_T donotdeletethisgain_Gain_l3rtocophr ; real_T
donotdeletethisgain_Gain_nx3bdh4cen ; real_T
donotdeletethisgain_Gain_bjr1sf4d2g ; real_T
donotdeletethisgain_Gain_efauxqft4s ; real_T SineWave1_Amp ; real_T
SineWave1_Bias ; real_T SineWave1_Freq ; real_T SineWave1_Phase ; real_T
LookUpTable1_bp01Data_lwonzggafw [ 3 ] ; real_T SwitchCurrents_Value [ 12 ] ;
real_T Constant_Value_dojkfbmc2g ; real_T Constant1_Value ; real_T
Constant12_Value ; real_T Constant9_Value ; real_T Constant1_Value_i2yuqnswll
; real_T Constant2_Value ; real_T Constant3_Value ; real_T Constant4_Value ;
real_T Constant_Value_j0j5kt5zqt ; real_T Gain_Gain_legxhnnfof ; real_T
Constant_Value_feerddwv2v ; real_T Constant_Value_btsdtqrts3 ; } ; extern
const char * RT_MEMORY_ALLOCATION_ERROR ; extern B rtB ; extern DW rtDW ;
extern P rtP ; extern const rtwCAPI_ModelMappingStaticInfo *
full_sys_GetCAPIStaticMap ( void ) ; extern SimStruct * const rtS ; extern
const int_T gblNumToFiles ; extern const int_T gblNumFrFiles ; extern const
int_T gblNumFrWksBlocks ; extern rtInportTUtable * gblInportTUtables ; extern
const char * gblInportFileName ; extern const int_T gblNumRootInportBlks ;
extern const int_T gblNumModelInputs ; extern const int_T
gblInportDataTypeIdx [ ] ; extern const int_T gblInportDims [ ] ; extern
const int_T gblInportComplex [ ] ; extern const int_T gblInportInterpoFlag [
] ; extern const int_T gblInportContinuous [ ] ; extern const int_T
gblParameterTuningTid ; extern DataMapInfo * rt_dataMapInfoPtr ; extern
rtwCAPI_ModelMappingInfo * rt_modelMapInfoPtr ; void MdlOutputs ( int_T tid )
; void MdlOutputsParameterSampleTime ( int_T tid ) ; void MdlUpdate ( int_T
tid ) ; void MdlTerminate ( void ) ; void MdlInitializeSizes ( void ) ; void
MdlInitializeSampleTimes ( void ) ; SimStruct * raccel_register_model ( void
) ;
#endif
