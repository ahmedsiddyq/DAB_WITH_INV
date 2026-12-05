#include "rtw_capi.h"
#ifdef HOST_CAPI_BUILD
#include "full_sys_capi_host.h"
#define sizeof(s) ((size_t)(0xFFFF))
#undef rt_offsetof
#define rt_offsetof(s,el) ((uint16_T)(0xFFFF))
#define TARGET_CONST
#define TARGET_STRING(s) (s)    
#ifndef SS_INT64
#define SS_INT64  16
#endif
#ifndef SS_UINT64
#define SS_UINT64  17
#endif
#else
#include "builtin_typeid_types.h"
#include "full_sys.h"
#include "full_sys_capi.h"
#include "full_sys_private.h"
#ifdef LIGHT_WEIGHT_CAPI
#define TARGET_CONST                  
#define TARGET_STRING(s)               (NULL)                    
#else
#define TARGET_CONST                   const
#define TARGET_STRING(s)               (s)
#endif
#endif
static const rtwCAPI_Signals rtBlockSignals [ ] = { { 0 , 0 , TARGET_STRING (
"full_sys/Pulse Generator" ) , TARGET_STRING ( "" ) , 0 , 0 , 0 , 0 , 0 } , {
1 , 0 , TARGET_STRING ( "full_sys/Gain" ) , TARGET_STRING ( "" ) , 0 , 0 , 0
, 0 , 1 } , { 2 , 0 , TARGET_STRING ( "full_sys/Sine Wave" ) , TARGET_STRING
( "" ) , 0 , 0 , 0 , 0 , 2 } , { 3 , 0 , TARGET_STRING (
"full_sys/Sine Wave1" ) , TARGET_STRING ( "" ) , 0 , 0 , 0 , 0 , 2 } , { 4 ,
0 , TARGET_STRING ( "full_sys/Variable Time Delay" ) , TARGET_STRING ( "" ) ,
0 , 0 , 0 , 0 , 2 } , { 5 , 0 , TARGET_STRING (
"full_sys/Current Measurement2/do not delete this gain" ) , TARGET_STRING (
"" ) , 0 , 0 , 0 , 0 , 3 } , { 6 , 0 , TARGET_STRING (
"full_sys/Repeating Sequence/Look-Up Table1" ) , TARGET_STRING ( "" ) , 0 , 0
, 0 , 0 , 2 } , { 7 , 0 , TARGET_STRING (
"full_sys/Repeating Sequence1/Look-Up Table1" ) , TARGET_STRING ( "" ) , 0 ,
0 , 0 , 0 , 2 } , { 8 , 0 , TARGET_STRING (
"full_sys/Voltage Measurement/do not delete this gain" ) , TARGET_STRING ( ""
) , 0 , 0 , 0 , 0 , 3 } , { 9 , 0 , TARGET_STRING (
"full_sys/Voltage Measurement1/do not delete this gain" ) , TARGET_STRING (
"" ) , 0 , 0 , 0 , 0 , 3 } , { 10 , 0 , TARGET_STRING (
"full_sys/Voltage Measurement2/do not delete this gain" ) , TARGET_STRING (
"" ) , 0 , 0 , 0 , 0 , 3 } , { 11 , 0 , TARGET_STRING (
"full_sys/Voltage Measurement3/do not delete this gain" ) , TARGET_STRING (
"" ) , 0 , 0 , 0 , 0 , 3 } , { 12 , 0 , TARGET_STRING (
"full_sys/Voltage Measurement4/do not delete this gain" ) , TARGET_STRING (
"" ) , 0 , 0 , 0 , 0 , 3 } , { 13 , 0 , TARGET_STRING (
"full_sys/Battery2/Current Measurement/do not delete this gain" ) ,
TARGET_STRING ( "" ) , 0 , 0 , 0 , 0 , 3 } , { 14 , 0 , TARGET_STRING (
"full_sys/Battery2/Model/Data Type Conversion1" ) , TARGET_STRING ( "" ) , 0
, 0 , 0 , 0 , 3 } , { 15 , 0 , TARGET_STRING (
"full_sys/Battery2/Model/Data Type Conversion2" ) , TARGET_STRING ( "" ) , 0
, 0 , 0 , 0 , 3 } , { 16 , 0 , TARGET_STRING ( "full_sys/Battery2/Model/Gain"
) , TARGET_STRING ( "" ) , 0 , 0 , 0 , 0 , 3 } , { 17 , 0 , TARGET_STRING (
"full_sys/Battery2/Model/Gain2" ) , TARGET_STRING ( "" ) , 0 , 0 , 0 , 0 , 4
} , { 18 , 0 , TARGET_STRING ( "full_sys/Battery2/Model/R1" ) , TARGET_STRING
( "" ) , 0 , 0 , 0 , 0 , 3 } , { 19 , 0 , TARGET_STRING (
"full_sys/Battery2/Model/Memory2" ) , TARGET_STRING ( "" ) , 0 , 0 , 0 , 0 ,
3 } , { 20 , 0 , TARGET_STRING ( "full_sys/Battery2/Model/it init" ) ,
TARGET_STRING ( "" ) , 0 , 0 , 0 , 0 , 4 } , { 21 , 0 , TARGET_STRING (
"full_sys/Battery2/Model/Current filter" ) , TARGET_STRING ( "" ) , 0 , 0 , 0
, 0 , 3 } , { 22 , 0 , TARGET_STRING (
"full_sys/IGBT//Diode/Model/Data Type Conversion" ) , TARGET_STRING ( "" ) ,
0 , 0 , 0 , 0 , 4 } , { 23 , 0 , TARGET_STRING (
"full_sys/IGBT//Diode1/Model/Data Type Conversion" ) , TARGET_STRING ( "" ) ,
0 , 0 , 0 , 0 , 4 } , { 24 , 0 , TARGET_STRING (
"full_sys/IGBT//Diode11/Model/Data Type Conversion" ) , TARGET_STRING ( "" )
, 0 , 0 , 0 , 0 , 4 } , { 25 , 0 , TARGET_STRING (
"full_sys/IGBT//Diode2/Model/Data Type Conversion" ) , TARGET_STRING ( "" ) ,
0 , 0 , 0 , 0 , 4 } , { 26 , 0 , TARGET_STRING (
"full_sys/IGBT//Diode3/Model/Data Type Conversion" ) , TARGET_STRING ( "" ) ,
0 , 0 , 0 , 0 , 4 } , { 27 , 0 , TARGET_STRING (
"full_sys/IGBT//Diode4/Model/Data Type Conversion" ) , TARGET_STRING ( "" ) ,
0 , 0 , 0 , 0 , 4 } , { 28 , 0 , TARGET_STRING (
"full_sys/IGBT//Diode5/Model/Data Type Conversion" ) , TARGET_STRING ( "" ) ,
0 , 0 , 0 , 0 , 4 } , { 29 , 0 , TARGET_STRING (
"full_sys/IGBT//Diode6/Model/Data Type Conversion" ) , TARGET_STRING ( "" ) ,
0 , 0 , 0 , 0 , 4 } , { 30 , 0 , TARGET_STRING (
"full_sys/IGBT//Diode8/Model/Data Type Conversion" ) , TARGET_STRING ( "" ) ,
0 , 0 , 0 , 0 , 2 } , { 31 , 0 , TARGET_STRING (
"full_sys/IGBT//Diode9/Model/Data Type Conversion" ) , TARGET_STRING ( "" ) ,
0 , 0 , 0 , 0 , 2 } , { 32 , 0 , TARGET_STRING (
"full_sys/powergui1/EquivalentModel1/State-Space" ) , TARGET_STRING ( "" ) ,
0 , 0 , 1 , 0 , 3 } , { 33 , 0 , TARGET_STRING (
"full_sys/powergui1/EquivalentModel1/State-Space" ) , TARGET_STRING ( "" ) ,
1 , 0 , 2 , 0 , 3 } , { 34 , 0 , TARGET_STRING (
"full_sys/Battery2/Model/Exp/Discrete-Time Integrator" ) , TARGET_STRING ( ""
) , 0 , 0 , 0 , 0 , 3 } , { 35 , 0 , TARGET_STRING (
"full_sys/Battery2/Model/Exp/Gain1" ) , TARGET_STRING ( "" ) , 0 , 0 , 0 , 0
, 3 } , { 36 , 0 , TARGET_STRING (
"full_sys/Battery2/Model/Saturation Dynamic/Switch2" ) , TARGET_STRING ( "" )
, 0 , 0 , 0 , 0 , 4 } , { 37 , 0 , TARGET_STRING (
"full_sys/Battery2/Model/Saturation Dynamic1/Switch" ) , TARGET_STRING ( "" )
, 0 , 0 , 0 , 0 , 3 } , { 0 , 0 , ( NULL ) , ( NULL ) , 0 , 0 , 0 , 0 , 0 } }
; static const rtwCAPI_BlockParameters rtBlockParameters [ ] = { { 38 ,
TARGET_STRING ( "full_sys/Battery2" ) , TARGET_STRING ( "BatType" ) , 0 , 0 ,
0 } , { 39 , TARGET_STRING ( "full_sys/Repeating Sequence" ) , TARGET_STRING
( "rep_seq_y" ) , 0 , 3 , 0 } , { 40 , TARGET_STRING (
"full_sys/Repeating Sequence1" ) , TARGET_STRING ( "rep_seq_y" ) , 0 , 3 , 0
} , { 41 , TARGET_STRING ( "full_sys/Constant" ) , TARGET_STRING ( "Value" )
, 0 , 0 , 0 } , { 42 , TARGET_STRING ( "full_sys/Pulse Generator" ) ,
TARGET_STRING ( "Amplitude" ) , 0 , 0 , 0 } , { 43 , TARGET_STRING (
"full_sys/Pulse Generator" ) , TARGET_STRING ( "Period" ) , 0 , 0 , 0 } , {
44 , TARGET_STRING ( "full_sys/Pulse Generator" ) , TARGET_STRING (
"PulseWidth" ) , 0 , 0 , 0 } , { 45 , TARGET_STRING (
"full_sys/Pulse Generator" ) , TARGET_STRING ( "PhaseDelay" ) , 0 , 0 , 0 } ,
{ 46 , TARGET_STRING ( "full_sys/Gain" ) , TARGET_STRING ( "Gain" ) , 0 , 0 ,
0 } , { 47 , TARGET_STRING ( "full_sys/Sine Wave" ) , TARGET_STRING (
"Amplitude" ) , 0 , 0 , 0 } , { 48 , TARGET_STRING ( "full_sys/Sine Wave" ) ,
TARGET_STRING ( "Bias" ) , 0 , 0 , 0 } , { 49 , TARGET_STRING (
"full_sys/Sine Wave" ) , TARGET_STRING ( "Frequency" ) , 0 , 0 , 0 } , { 50 ,
TARGET_STRING ( "full_sys/Sine Wave" ) , TARGET_STRING ( "Phase" ) , 0 , 0 ,
0 } , { 51 , TARGET_STRING ( "full_sys/Sine Wave1" ) , TARGET_STRING (
"Amplitude" ) , 0 , 0 , 0 } , { 52 , TARGET_STRING ( "full_sys/Sine Wave1" )
, TARGET_STRING ( "Bias" ) , 0 , 0 , 0 } , { 53 , TARGET_STRING (
"full_sys/Sine Wave1" ) , TARGET_STRING ( "Frequency" ) , 0 , 0 , 0 } , { 54
, TARGET_STRING ( "full_sys/Sine Wave1" ) , TARGET_STRING ( "Phase" ) , 0 , 0
, 0 } , { 55 , TARGET_STRING ( "full_sys/Variable Time Delay" ) ,
TARGET_STRING ( "MaximumDelay" ) , 0 , 0 , 0 } , { 56 , TARGET_STRING (
"full_sys/Variable Time Delay" ) , TARGET_STRING ( "InitialOutput" ) , 0 , 0
, 0 } , { 57 , TARGET_STRING (
"full_sys/Current Measurement2/do not delete this gain" ) , TARGET_STRING (
"Gain" ) , 0 , 0 , 0 } , { 58 , TARGET_STRING (
"full_sys/Repeating Sequence/Constant" ) , TARGET_STRING ( "Value" ) , 0 , 0
, 0 } , { 59 , TARGET_STRING ( "full_sys/Repeating Sequence/Look-Up Table1" )
, TARGET_STRING ( "BreakpointsForDimension1" ) , 0 , 3 , 0 } , { 60 ,
TARGET_STRING ( "full_sys/Repeating Sequence1/Constant" ) , TARGET_STRING (
"Value" ) , 0 , 0 , 0 } , { 61 , TARGET_STRING (
"full_sys/Repeating Sequence1/Look-Up Table1" ) , TARGET_STRING (
"BreakpointsForDimension1" ) , 0 , 3 , 0 } , { 62 , TARGET_STRING (
"full_sys/Voltage Measurement/do not delete this gain" ) , TARGET_STRING (
"Gain" ) , 0 , 0 , 0 } , { 63 , TARGET_STRING (
"full_sys/Voltage Measurement1/do not delete this gain" ) , TARGET_STRING (
"Gain" ) , 0 , 0 , 0 } , { 64 , TARGET_STRING (
"full_sys/Voltage Measurement2/do not delete this gain" ) , TARGET_STRING (
"Gain" ) , 0 , 0 , 0 } , { 65 , TARGET_STRING (
"full_sys/Voltage Measurement3/do not delete this gain" ) , TARGET_STRING (
"Gain" ) , 0 , 0 , 0 } , { 66 , TARGET_STRING (
"full_sys/Voltage Measurement4/do not delete this gain" ) , TARGET_STRING (
"Gain" ) , 0 , 0 , 0 } , { 67 , TARGET_STRING (
"full_sys/Battery2/Current Measurement/do not delete this gain" ) ,
TARGET_STRING ( "Gain" ) , 0 , 0 , 0 } , { 68 , TARGET_STRING (
"full_sys/Battery2/Model/Constant" ) , TARGET_STRING ( "Value" ) , 0 , 0 , 0
} , { 69 , TARGET_STRING ( "full_sys/Battery2/Model/Constant1" ) ,
TARGET_STRING ( "Value" ) , 0 , 0 , 0 } , { 70 , TARGET_STRING (
"full_sys/Battery2/Model/Constant12" ) , TARGET_STRING ( "Value" ) , 0 , 0 ,
0 } , { 71 , TARGET_STRING ( "full_sys/Battery2/Model/Constant9" ) ,
TARGET_STRING ( "Value" ) , 0 , 0 , 0 } , { 72 , TARGET_STRING (
"full_sys/Battery2/Model/int(i)" ) , TARGET_STRING ( "gainval" ) , 0 , 0 , 0
} , { 73 , TARGET_STRING ( "full_sys/Battery2/Model/int(i)" ) , TARGET_STRING
( "UpperSaturationLimit" ) , 0 , 0 , 0 } , { 74 , TARGET_STRING (
"full_sys/Battery2/Model/int(i)" ) , TARGET_STRING ( "LowerSaturationLimit" )
, 0 , 0 , 0 } , { 75 , TARGET_STRING ( "full_sys/Battery2/Model/Gain" ) ,
TARGET_STRING ( "Gain" ) , 0 , 0 , 0 } , { 76 , TARGET_STRING (
"full_sys/Battery2/Model/Gain2" ) , TARGET_STRING ( "Gain" ) , 0 , 0 , 0 } ,
{ 77 , TARGET_STRING ( "full_sys/Battery2/Model/R1" ) , TARGET_STRING (
"Gain" ) , 0 , 0 , 0 } , { 78 , TARGET_STRING ( "full_sys/Battery2/Model/R2"
) , TARGET_STRING ( "Gain" ) , 0 , 0 , 0 } , { 79 , TARGET_STRING (
"full_sys/Battery2/Model/R3" ) , TARGET_STRING ( "Gain" ) , 0 , 0 , 0 } , {
80 , TARGET_STRING ( "full_sys/Battery2/Model/Memory2" ) , TARGET_STRING (
"InitialCondition" ) , 0 , 0 , 0 } , { 81 , TARGET_STRING (
"full_sys/Battery2/Model/it init" ) , TARGET_STRING ( "InitialCondition" ) ,
0 , 0 , 0 } , { 82 , TARGET_STRING ( "full_sys/Battery2/Model/it init1" ) ,
TARGET_STRING ( "InitialCondition" ) , 0 , 0 , 0 } , { 83 , TARGET_STRING (
"full_sys/Battery2/Model/Current filter" ) , TARGET_STRING ( "Numerator" ) ,
0 , 0 , 0 } , { 84 , TARGET_STRING ( "full_sys/Battery2/Model/Current filter"
) , TARGET_STRING ( "Denominator" ) , 0 , 4 , 0 } , { 85 , TARGET_STRING (
"full_sys/Battery2/Model/Current filter" ) , TARGET_STRING ( "InitialStates"
) , 0 , 0 , 0 } , { 86 , TARGET_STRING (
"full_sys/powergui1/EquivalentModel1/State-Space" ) , TARGET_STRING (
"AS_param" ) , 0 , 5 , 0 } , { 87 , TARGET_STRING (
"full_sys/powergui1/EquivalentModel1/State-Space" ) , TARGET_STRING (
"BS_param" ) , 0 , 6 , 0 } , { 88 , TARGET_STRING (
"full_sys/powergui1/EquivalentModel1/State-Space" ) , TARGET_STRING (
"CS_param" ) , 0 , 7 , 0 } , { 89 , TARGET_STRING (
"full_sys/powergui1/EquivalentModel1/State-Space" ) , TARGET_STRING (
"DS_param" ) , 0 , 8 , 0 } , { 90 , TARGET_STRING (
"full_sys/powergui1/EquivalentModel1/State-Space" ) , TARGET_STRING (
"X0_param" ) , 0 , 9 , 0 } , { 91 , TARGET_STRING (
"full_sys/Battery2/Model/Compare To Zero/Constant" ) , TARGET_STRING (
"Value" ) , 0 , 0 , 0 } , { 92 , TARGET_STRING (
"full_sys/Battery2/Model/Compare To Zero2/Constant" ) , TARGET_STRING (
"Value" ) , 0 , 0 , 0 } , { 93 , TARGET_STRING (
"full_sys/Battery2/Model/E_dyn Charge/Constant1" ) , TARGET_STRING ( "Value"
) , 0 , 0 , 0 } , { 94 , TARGET_STRING (
"full_sys/Battery2/Model/E_dyn Charge/Constant2" ) , TARGET_STRING ( "Value"
) , 0 , 0 , 0 } , { 95 , TARGET_STRING (
"full_sys/Battery2/Model/E_dyn Charge/Constant3" ) , TARGET_STRING ( "Value"
) , 0 , 0 , 0 } , { 96 , TARGET_STRING (
"full_sys/Battery2/Model/E_dyn Charge/Constant4" ) , TARGET_STRING ( "Value"
) , 0 , 0 , 0 } , { 97 , TARGET_STRING (
"full_sys/Battery2/Model/Exp/Discrete-Time Integrator" ) , TARGET_STRING (
"gainval" ) , 0 , 0 , 0 } , { 98 , TARGET_STRING (
"full_sys/Battery2/Model/Exp/Discrete-Time Integrator" ) , TARGET_STRING (
"InitialCondition" ) , 0 , 0 , 0 } , { 99 , TARGET_STRING (
"full_sys/Battery2/Model/Exp/Gain1" ) , TARGET_STRING ( "Gain" ) , 0 , 0 , 0
} , { 100 , TARGET_STRING ( "full_sys/Battery2/Model/Exp/Gain4" ) ,
TARGET_STRING ( "Gain" ) , 0 , 0 , 0 } , { 101 , TARGET_STRING (
"full_sys/Battery2/Model/Exp/Saturation" ) , TARGET_STRING ( "UpperLimit" ) ,
0 , 0 , 0 } , { 102 , TARGET_STRING (
"full_sys/Battery2/Model/Exp/Saturation" ) , TARGET_STRING ( "LowerLimit" ) ,
0 , 0 , 0 } , { 103 , TARGET_STRING (
"full_sys/powergui1/EquivalentModel1/Sources/SwitchCurrents" ) ,
TARGET_STRING ( "Value" ) , 0 , 2 , 0 } , { 104 , TARGET_STRING (
"full_sys/Battery2/Model/Exp/Compare To Zero2/Constant" ) , TARGET_STRING (
"Value" ) , 0 , 0 , 0 } , { 0 , ( NULL ) , ( NULL ) , 0 , 0 , 0 } } ; static
const rtwCAPI_ModelParameters rtModelParameters [ ] = { { 0 , ( NULL ) , 0 ,
0 , 0 } } ;
#ifndef HOST_CAPI_BUILD
static void * rtDataAddrMap [ ] = { & rtB . ivdydyjay5 , & rtB . fhzakorsbe ,
& rtB . ckh3c5i4lj , & rtB . ovc5h2apbk , & rtB . a3u11f1k3e , & rtB .
kiv3pkk1kn , & rtB . afgvqcd1sf , & rtB . nb1iuvxsan , & rtB . cnj0q32jqr , &
rtB . cwlkyq0h1t , & rtB . ngerahvzgz , & rtB . cte4udvwnz , & rtB .
in0hdnitgm , & rtB . jpckkkfzax , & rtB . gjfne5j4k4 , & rtB . k5nbgdao23 , &
rtB . jv5ez2v0jg , & rtB . lrowvh1vz5 , & rtB . jvdkfyqgfr , & rtB .
ej0kjicomg , & rtB . jm0fepi5hy , & rtB . li3sjxy4us , & rtB . ibcg32icm5 , &
rtB . lklzs2hass , & rtB . jtceafxzhe , & rtB . p1mco2igwb , & rtB .
gqwjymnck4 , & rtB . ff14xrgbyc , & rtB . a3yghnp13h , & rtB . l2xc1zs2cs , &
rtB . lmwx5pbjmm , & rtB . gx50s4441o , & rtB . pzbu3qld2d [ 0 ] , & rtB .
epaqtk3cja [ 0 ] , & rtB . a554efmfhn , & rtB . bhdace0fwy , & rtB .
ak32cdspnf , & rtB . jopvyc0gv2 , & rtP . Battery2_BatType , & rtP .
RepeatingSequence_rep_seq_y [ 0 ] , & rtP . RepeatingSequence1_rep_seq_y [ 0
] , & rtP . Constant_Value_j0j5kt5zqt , & rtP . PulseGenerator_Amp , & rtP .
PulseGenerator_Period , & rtP . PulseGenerator_Duty , & rtP .
PulseGenerator_PhaseDelay , & rtP . Gain_Gain_legxhnnfof , & rtP .
SineWave_Amp , & rtP . SineWave_Bias , & rtP . SineWave_Freq , & rtP .
SineWave_Phase , & rtP . SineWave1_Amp , & rtP . SineWave1_Bias , & rtP .
SineWave1_Freq , & rtP . SineWave1_Phase , & rtP . VariableTimeDelay_MaxDelay
, & rtP . VariableTimeDelay_InitOutput , & rtP .
donotdeletethisgain_Gain_fg4io11mnq , & rtP . Constant_Value_feerddwv2v , &
rtP . LookUpTable1_bp01Data [ 0 ] , & rtP . Constant_Value_btsdtqrts3 , & rtP
. LookUpTable1_bp01Data_lwonzggafw [ 0 ] , & rtP .
donotdeletethisgain_Gain_kxf3va355p , & rtP .
donotdeletethisgain_Gain_bjr1sf4d2g , & rtP .
donotdeletethisgain_Gain_efauxqft4s , & rtP .
donotdeletethisgain_Gain_nx3bdh4cen , & rtP .
donotdeletethisgain_Gain_l3rtocophr , & rtP . donotdeletethisgain_Gain , &
rtP . Constant_Value_dojkfbmc2g , & rtP . Constant1_Value , & rtP .
Constant12_Value , & rtP . Constant9_Value , & rtP . inti_gainval , & rtP .
inti_UpperSat , & rtP . inti_LowerSat , & rtP . Gain_Gain , & rtP .
Gain2_Gain , & rtP . R1_Gain , & rtP . R2_Gain , & rtP . R3_Gain , & rtP .
Memory2_InitialCondition , & rtP . itinit_InitialCondition , & rtP .
itinit1_InitialCondition , & rtP . Currentfilter_NumCoef , & rtP .
Currentfilter_DenCoef [ 0 ] , & rtP . Currentfilter_InitialStates , & rtP .
StateSpace_AS_param [ 0 ] , & rtP . StateSpace_BS_param [ 0 ] , & rtP .
StateSpace_CS_param [ 0 ] , & rtP . StateSpace_DS_param [ 0 ] , & rtP .
StateSpace_X0_param [ 0 ] , & rtP . Constant_Value , & rtP .
Constant_Value_lr2ifdmtg1 , & rtP . Constant1_Value_i2yuqnswll , & rtP .
Constant2_Value , & rtP . Constant3_Value , & rtP . Constant4_Value , & rtP .
DiscreteTimeIntegrator_gainval , & rtP . DiscreteTimeIntegrator_IC , & rtP .
Gain1_Gain , & rtP . Gain4_Gain , & rtP . Saturation_UpperSat , & rtP .
Saturation_LowerSat , & rtP . SwitchCurrents_Value [ 0 ] , & rtP .
Constant_Value_hk5l1gxrlr , } ; static int32_T * rtVarDimsAddrMap [ ] = { (
NULL ) } ;
#endif
static TARGET_CONST rtwCAPI_DataTypeMap rtDataTypeMap [ ] = { { "double" ,
"real_T" , 0 , 0 , sizeof ( real_T ) , SS_DOUBLE , 0 , 0 , 0 } } ;
#ifdef HOST_CAPI_BUILD
#undef sizeof
#endif
static TARGET_CONST rtwCAPI_ElementMap rtElementMap [ ] = { { ( NULL ) , 0 ,
0 , 0 , 0 } , } ; static const rtwCAPI_DimensionMap rtDimensionMap [ ] = { {
rtwCAPI_SCALAR , 0 , 2 , 0 } , { rtwCAPI_VECTOR , 2 , 2 , 0 } , {
rtwCAPI_VECTOR , 4 , 2 , 0 } , { rtwCAPI_VECTOR , 6 , 2 , 0 } , {
rtwCAPI_VECTOR , 8 , 2 , 0 } , { rtwCAPI_MATRIX_COL_MAJOR , 10 , 2 , 0 } , {
rtwCAPI_MATRIX_COL_MAJOR , 12 , 2 , 0 } , { rtwCAPI_MATRIX_COL_MAJOR , 14 , 2
, 0 } , { rtwCAPI_MATRIX_COL_MAJOR , 16 , 2 , 0 } , { rtwCAPI_VECTOR , 18 , 2
, 0 } } ; static const uint_T rtDimensionArray [ ] = { 1 , 1 , 19 , 1 , 12 ,
1 , 1 , 3 , 1 , 2 , 6 , 6 , 6 , 13 , 19 , 6 , 19 , 13 , 6 , 1 } ; static
const real_T rtcapiStoredFloats [ ] = { - 2.0 , 0.0 , 1.0E-6 , 1.0 } ; static
const rtwCAPI_FixPtMap rtFixPtMap [ ] = { { ( NULL ) , ( NULL ) ,
rtwCAPI_FIX_RESERVED , 0 , 0 , 0 } , } ; static const rtwCAPI_SampleTimeMap
rtSampleTimeMap [ ] = { { ( const void * ) & rtcapiStoredFloats [ 0 ] , (
const void * ) & rtcapiStoredFloats [ 1 ] , 3 , 0 } , { ( NULL ) , ( NULL ) ,
4 , 0 } , { ( const void * ) & rtcapiStoredFloats [ 1 ] , ( const void * ) &
rtcapiStoredFloats [ 1 ] , 0 , 0 } , { ( const void * ) & rtcapiStoredFloats
[ 2 ] , ( const void * ) & rtcapiStoredFloats [ 1 ] , 2 , 0 } , { ( const
void * ) & rtcapiStoredFloats [ 1 ] , ( const void * ) & rtcapiStoredFloats [
3 ] , 1 , 0 } } ; static rtwCAPI_ModelMappingStaticInfo mmiStatic = { {
rtBlockSignals , 38 , ( NULL ) , 0 , ( NULL ) , 0 } , { rtBlockParameters ,
67 , rtModelParameters , 0 } , { ( NULL ) , 0 } , { rtDataTypeMap ,
rtDimensionMap , rtFixPtMap , rtElementMap , rtSampleTimeMap ,
rtDimensionArray } , "float" , { 1867269284U , 3284181192U , 2068463625U ,
2424550291U } , ( NULL ) , 0 , 0 } ; const rtwCAPI_ModelMappingStaticInfo *
full_sys_GetCAPIStaticMap ( void ) { return & mmiStatic ; }
#ifndef HOST_CAPI_BUILD
void full_sys_InitializeDataMapInfo ( void ) { rtwCAPI_SetVersion ( ( *
rt_dataMapInfoPtr ) . mmi , 1 ) ; rtwCAPI_SetStaticMap ( ( *
rt_dataMapInfoPtr ) . mmi , & mmiStatic ) ; rtwCAPI_SetLoggingStaticMap ( ( *
rt_dataMapInfoPtr ) . mmi , ( NULL ) ) ; rtwCAPI_SetDataAddressMap ( ( *
rt_dataMapInfoPtr ) . mmi , rtDataAddrMap ) ; rtwCAPI_SetVarDimsAddressMap (
( * rt_dataMapInfoPtr ) . mmi , rtVarDimsAddrMap ) ;
rtwCAPI_SetInstanceLoggingInfo ( ( * rt_dataMapInfoPtr ) . mmi , ( NULL ) ) ;
rtwCAPI_SetChildMMIArray ( ( * rt_dataMapInfoPtr ) . mmi , ( NULL ) ) ;
rtwCAPI_SetChildMMIArrayLen ( ( * rt_dataMapInfoPtr ) . mmi , 0 ) ; }
#else
#ifdef __cplusplus
extern "C" {
#endif
void full_sys_host_InitializeDataMapInfo ( full_sys_host_DataMapInfo_T *
dataMap , const char * path ) { rtwCAPI_SetVersion ( dataMap -> mmi , 1 ) ;
rtwCAPI_SetStaticMap ( dataMap -> mmi , & mmiStatic ) ;
rtwCAPI_SetDataAddressMap ( dataMap -> mmi , NULL ) ;
rtwCAPI_SetVarDimsAddressMap ( dataMap -> mmi , NULL ) ; rtwCAPI_SetPath (
dataMap -> mmi , path ) ; rtwCAPI_SetFullPath ( dataMap -> mmi , NULL ) ;
rtwCAPI_SetChildMMIArray ( dataMap -> mmi , ( NULL ) ) ;
rtwCAPI_SetChildMMIArrayLen ( dataMap -> mmi , 0 ) ; }
#ifdef __cplusplus
}
#endif
#endif
