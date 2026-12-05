#include "rt_logging_mmi.h"
#include "full_sys_capi.h"
#include <math.h>
#include "full_sys.h"
#include "full_sys_private.h"
#include "full_sys_dt.h"
extern void * CreateDiagnosticAsVoidPtr_wrapper ( const char * id , int nargs
, ... ) ; RTWExtModeInfo * gblRTWExtModeInfo = NULL ; extern boolean_T
gblExtModeStartPktReceived ; void raccelForceExtModeShutdown ( ) { if ( !
gblExtModeStartPktReceived ) { boolean_T stopRequested = false ;
rtExtModeWaitForStartPkt ( gblRTWExtModeInfo , 4 , & stopRequested ) ; }
rtExtModeShutdown ( 4 ) ; }
#include "slsv_diagnostic_codegen_c_api.h"
const int_T gblNumToFiles = 0 ; const int_T gblNumFrFiles = 0 ; const int_T
gblNumFrWksBlocks = 0 ;
#ifdef RSIM_WITH_SOLVER_MULTITASKING
boolean_T gbl_raccel_isMultitasking = 1 ;
#else
boolean_T gbl_raccel_isMultitasking = 0 ;
#endif
boolean_T gbl_raccel_tid01eq = 0 ; int_T gbl_raccel_NumST = 5 ; const char_T
* gbl_raccel_Version = "9.3 (R2020a) 18-Nov-2019" ; void
raccel_setup_MMIStateLog ( SimStruct * S ) {
#ifdef UseMMIDataLogging
rt_FillStateSigInfoFromMMI ( ssGetRTWLogInfo ( S ) , & ssGetErrorStatus ( S )
) ;
#else
UNUSED_PARAMETER ( S ) ;
#endif
} static DataMapInfo rt_dataMapInfo ; DataMapInfo * rt_dataMapInfoPtr = &
rt_dataMapInfo ; rtwCAPI_ModelMappingInfo * rt_modelMapInfoPtr = & (
rt_dataMapInfo . mmi ) ; const char * gblSlvrJacPatternFileName =
"slprj\\raccel\\full_sys\\full_sys_Jpattern.mat" ; const int_T
gblNumRootInportBlks = 0 ; const int_T gblNumModelInputs = 0 ; extern
rtInportTUtable * gblInportTUtables ; extern const char * gblInportFileName ;
extern void * gblAperiodicPartitionHitTimes ; const int_T
gblInportDataTypeIdx [ ] = { - 1 } ; const int_T gblInportDims [ ] = { - 1 }
; const int_T gblInportComplex [ ] = { - 1 } ; const int_T
gblInportInterpoFlag [ ] = { - 1 } ; const int_T gblInportContinuous [ ] = {
- 1 } ; int_T enableFcnCallFlag [ ] = { 1 , 1 , 1 , 1 , 1 } ; const char *
raccelLoadInputsAndAperiodicHitTimes ( const char * inportFileName , int *
matFileFormat ) { return rt_RapidReadInportsMatFile ( inportFileName ,
matFileFormat , 1 ) ; }
#include "simstruc.h"
#include "fixedpoint.h"
B rtB ; DW rtDW ; static SimStruct model_S ; SimStruct * const rtS = &
model_S ;
#ifndef __RTW_UTFREE__  
extern void * utMalloc ( size_t ) ;
#endif
void * rt_TDelayCreateBuf ( int_T numBuffer , int_T bufSz , int_T elemSz ) {
return ( ( void * ) utMalloc ( numBuffer * bufSz * elemSz ) ) ; }
#ifndef __RTW_UTFREE__  
extern void * utMalloc ( size_t ) ; extern void utFree ( void * ) ;
#endif
boolean_T rt_TDelayUpdateTailOrGrowBuf ( int_T * bufSzPtr , int_T * tailPtr ,
int_T * headPtr , int_T * lastPtr , real_T tMinusDelay , real_T * * tBufPtr ,
real_T * * uBufPtr , real_T * * xBufPtr , boolean_T isfixedbuf , boolean_T
istransportdelay , int_T * maxNewBufSzPtr ) { int_T testIdx ; int_T tail = *
tailPtr ; int_T bufSz = * bufSzPtr ; real_T * tBuf = * tBufPtr ; real_T *
xBuf = ( NULL ) ; int_T numBuffer = 2 ; if ( istransportdelay ) { numBuffer =
3 ; xBuf = * xBufPtr ; } testIdx = ( tail < ( bufSz - 1 ) ) ? ( tail + 1 ) :
0 ; if ( ( tMinusDelay <= tBuf [ testIdx ] ) && ! isfixedbuf ) { int_T j ;
real_T * tempT ; real_T * tempU ; real_T * tempX = ( NULL ) ; real_T * uBuf =
* uBufPtr ; int_T newBufSz = bufSz + 1024 ; if ( newBufSz > * maxNewBufSzPtr
) { * maxNewBufSzPtr = newBufSz ; } tempU = ( real_T * ) utMalloc ( numBuffer
* newBufSz * sizeof ( real_T ) ) ; if ( tempU == ( NULL ) ) { return ( false
) ; } tempT = tempU + newBufSz ; if ( istransportdelay ) tempX = tempT +
newBufSz ; for ( j = tail ; j < bufSz ; j ++ ) { tempT [ j - tail ] = tBuf [
j ] ; tempU [ j - tail ] = uBuf [ j ] ; if ( istransportdelay ) tempX [ j -
tail ] = xBuf [ j ] ; } for ( j = 0 ; j < tail ; j ++ ) { tempT [ j + bufSz -
tail ] = tBuf [ j ] ; tempU [ j + bufSz - tail ] = uBuf [ j ] ; if (
istransportdelay ) tempX [ j + bufSz - tail ] = xBuf [ j ] ; } if ( * lastPtr
> tail ) { * lastPtr -= tail ; } else { * lastPtr += ( bufSz - tail ) ; } *
tailPtr = 0 ; * headPtr = bufSz ; utFree ( uBuf ) ; * bufSzPtr = newBufSz ; *
tBufPtr = tempT ; * uBufPtr = tempU ; if ( istransportdelay ) * xBufPtr =
tempX ; } else { * tailPtr = testIdx ; } return ( true ) ; } real_T
rt_TDelayInterpolate ( real_T tMinusDelay , real_T tStart , real_T * tBuf ,
real_T * uBuf , int_T bufSz , int_T * lastIdx , int_T oldestIdx , int_T
newIdx , real_T initOutput , boolean_T discrete , boolean_T
minorStepAndTAtLastMajorOutput ) { int_T i ; real_T yout , t1 , t2 , u1 , u2
; if ( ( newIdx == 0 ) && ( oldestIdx == 0 ) && ( tMinusDelay > tStart ) )
return initOutput ; if ( tMinusDelay <= tStart ) return initOutput ; if ( (
tMinusDelay <= tBuf [ oldestIdx ] ) ) { if ( discrete ) { return ( uBuf [
oldestIdx ] ) ; } else { int_T tempIdx = oldestIdx + 1 ; if ( oldestIdx ==
bufSz - 1 ) tempIdx = 0 ; t1 = tBuf [ oldestIdx ] ; t2 = tBuf [ tempIdx ] ;
u1 = uBuf [ oldestIdx ] ; u2 = uBuf [ tempIdx ] ; if ( t2 == t1 ) { if (
tMinusDelay >= t2 ) { yout = u2 ; } else { yout = u1 ; } } else { real_T f1 =
( t2 - tMinusDelay ) / ( t2 - t1 ) ; real_T f2 = 1.0 - f1 ; yout = f1 * u1 +
f2 * u2 ; } return yout ; } } if ( minorStepAndTAtLastMajorOutput ) { if (
newIdx != 0 ) { if ( * lastIdx == newIdx ) { ( * lastIdx ) -- ; } newIdx -- ;
} else { if ( * lastIdx == newIdx ) { * lastIdx = bufSz - 1 ; } newIdx =
bufSz - 1 ; } } i = * lastIdx ; if ( tBuf [ i ] < tMinusDelay ) { while (
tBuf [ i ] < tMinusDelay ) { if ( i == newIdx ) break ; i = ( i < ( bufSz - 1
) ) ? ( i + 1 ) : 0 ; } } else { while ( tBuf [ i ] >= tMinusDelay ) { i = (
i > 0 ) ? i - 1 : ( bufSz - 1 ) ; } i = ( i < ( bufSz - 1 ) ) ? ( i + 1 ) : 0
; } * lastIdx = i ; if ( discrete ) { double tempEps = ( DBL_EPSILON ) *
128.0 ; double localEps = tempEps * muDoubleScalarAbs ( tBuf [ i ] ) ; if (
tempEps > localEps ) { localEps = tempEps ; } localEps = localEps / 2.0 ; if
( tMinusDelay >= ( tBuf [ i ] - localEps ) ) { yout = uBuf [ i ] ; } else {
if ( i == 0 ) { yout = uBuf [ bufSz - 1 ] ; } else { yout = uBuf [ i - 1 ] ;
} } } else { if ( i == 0 ) { t1 = tBuf [ bufSz - 1 ] ; u1 = uBuf [ bufSz - 1
] ; } else { t1 = tBuf [ i - 1 ] ; u1 = uBuf [ i - 1 ] ; } t2 = tBuf [ i ] ;
u2 = uBuf [ i ] ; if ( t2 == t1 ) { if ( tMinusDelay >= t2 ) { yout = u2 ; }
else { yout = u1 ; } } else { real_T f1 = ( t2 - tMinusDelay ) / ( t2 - t1 )
; real_T f2 = 1.0 - f1 ; yout = f1 * u1 + f2 * u2 ; } } return ( yout ) ; }
real_T look1_binlxpw ( real_T u0 , const real_T bp0 [ ] , const real_T table
[ ] , uint32_T maxIndex ) { real_T frac ; uint32_T iRght ; uint32_T iLeft ;
uint32_T bpIdx ; if ( u0 <= bp0 [ 0U ] ) { iLeft = 0U ; frac = ( u0 - bp0 [
0U ] ) / ( bp0 [ 1U ] - bp0 [ 0U ] ) ; } else if ( u0 < bp0 [ maxIndex ] ) {
bpIdx = maxIndex >> 1U ; iLeft = 0U ; iRght = maxIndex ; while ( iRght -
iLeft > 1U ) { if ( u0 < bp0 [ bpIdx ] ) { iRght = bpIdx ; } else { iLeft =
bpIdx ; } bpIdx = ( iRght + iLeft ) >> 1U ; } frac = ( u0 - bp0 [ iLeft ] ) /
( bp0 [ iLeft + 1U ] - bp0 [ iLeft ] ) ; } else { iLeft = maxIndex - 1U ;
frac = ( u0 - bp0 [ maxIndex - 1U ] ) / ( bp0 [ maxIndex ] - bp0 [ maxIndex -
1U ] ) ; } return ( table [ iLeft + 1U ] - table [ iLeft ] ) * frac + table [
iLeft ] ; }
#ifndef __RTW_UTFREE__  
extern void utFree ( void * ) ;
#endif
void rt_TDelayFreeBuf ( void * buf ) { utFree ( buf ) ; } void MdlInitialize
( void ) { boolean_T tmp ; rtDW . eha0ncbp1n = rtP . itinit1_InitialCondition
; rtDW . en0plv4k2c = rtP . Currentfilter_InitialStates ; rtDW . c5ajlc0mfe =
rtP . itinit_InitialCondition ; rtDW . nnrtmdoux2 = 2 ; rtDW . pynvh21dnt =
1U ; if ( ssIsFirstInitCond ( rtS ) ) { tmp = slIsRapidAcceleratorSimulating
( ) ; if ( tmp ) { tmp = ssGetGlobalInitialStatesAvailable ( rtS ) ; rtDW .
pynvh21dnt = ( uint8_T ) ! tmp ; } else { rtDW . pynvh21dnt = 1U ; } } rtDW .
lkl5kb0aas = rtP . DiscreteTimeIntegrator_IC ; rtDW . lk0mznfi2g = rtP .
Memory2_InitialCondition ; { int32_T i , j ; real_T * As = ( real_T * ) rtDW
. acravwmzrm . AS ; real_T * Bs = ( real_T * ) rtDW . acravwmzrm . BS ;
real_T * Cs = ( real_T * ) rtDW . acravwmzrm . CS ; real_T * Ds = ( real_T *
) rtDW . acravwmzrm . DS ; real_T * X0 = ( real_T * ) & rtDW . lc3ksudrjg [ 0
] ; for ( i = 0 ; i < 6 ; i ++ ) { X0 [ i ] = ( rtP . StateSpace_X0_param [ i
] ) ; } for ( i = 0 ; i < 6 ; i ++ ) { for ( j = 0 ; j < 6 ; j ++ ) As [ i *
6 + j ] = ( rtP . StateSpace_AS_param [ i + j * 6 ] ) ; for ( j = 0 ; j < 13
; j ++ ) Bs [ i * 13 + j ] = ( rtP . StateSpace_BS_param [ i + j * 6 ] ) ; }
for ( i = 0 ; i < 19 ; i ++ ) { for ( j = 0 ; j < 6 ; j ++ ) Cs [ i * 6 + j ]
= ( rtP . StateSpace_CS_param [ i + j * 19 ] ) ; } for ( i = 0 ; i < 19 ; i
++ ) { for ( j = 0 ; j < 13 ; j ++ ) Ds [ i * 13 + j ] = ( rtP .
StateSpace_DS_param [ i + j * 19 ] ) ; } { int_T * switch_status = ( int_T *
) rtDW . acravwmzrm . SWITCH_STATUS ; int_T * gState = ( int_T * ) rtDW .
acravwmzrm . G_STATE ; real_T * yswitch = ( real_T * ) rtDW . acravwmzrm .
Y_SWITCH ; int_T * switchTypes = ( int_T * ) rtDW . acravwmzrm . SWITCH_TYPES
; int_T * idxOutSw = ( int_T * ) rtDW . acravwmzrm . IDX_OUT_SW ; int_T *
switch_status_init = ( int_T * ) rtDW . acravwmzrm . SWITCH_STATUS_INIT ;
switch_status [ 0 ] = 0 ; switch_status_init [ 0 ] = 0 ; gState [ 0 ] = (
int_T ) 0.0 ; yswitch [ 0 ] = 1 / 0.001 ; switchTypes [ 0 ] = ( int_T ) 7.0 ;
idxOutSw [ 0 ] = ( ( int_T ) 0.0 ) - 1 ; switch_status [ 1 ] = 0 ;
switch_status_init [ 1 ] = 0 ; gState [ 1 ] = ( int_T ) 0.0 ; yswitch [ 1 ] =
1 / 0.001 ; switchTypes [ 1 ] = ( int_T ) 7.0 ; idxOutSw [ 1 ] = ( ( int_T )
0.0 ) - 1 ; switch_status [ 2 ] = 0 ; switch_status_init [ 2 ] = 0 ; gState [
2 ] = ( int_T ) 0.0 ; yswitch [ 2 ] = 1 / 0.001 ; switchTypes [ 2 ] = ( int_T
) 7.0 ; idxOutSw [ 2 ] = ( ( int_T ) 0.0 ) - 1 ; switch_status [ 3 ] = 0 ;
switch_status_init [ 3 ] = 0 ; gState [ 3 ] = ( int_T ) 0.0 ; yswitch [ 3 ] =
1 / 0.001 ; switchTypes [ 3 ] = ( int_T ) 7.0 ; idxOutSw [ 3 ] = ( ( int_T )
0.0 ) - 1 ; switch_status [ 4 ] = 0 ; switch_status_init [ 4 ] = 0 ; gState [
4 ] = ( int_T ) 0.0 ; yswitch [ 4 ] = 1 / 0.001 ; switchTypes [ 4 ] = ( int_T
) 7.0 ; idxOutSw [ 4 ] = ( ( int_T ) 0.0 ) - 1 ; switch_status [ 5 ] = 0 ;
switch_status_init [ 5 ] = 0 ; gState [ 5 ] = ( int_T ) 0.0 ; yswitch [ 5 ] =
1 / 0.001 ; switchTypes [ 5 ] = ( int_T ) 7.0 ; idxOutSw [ 5 ] = ( ( int_T )
0.0 ) - 1 ; switch_status [ 6 ] = 0 ; switch_status_init [ 6 ] = 0 ; gState [
6 ] = ( int_T ) 0.0 ; yswitch [ 6 ] = 1 / 0.001 ; switchTypes [ 6 ] = ( int_T
) 7.0 ; idxOutSw [ 6 ] = ( ( int_T ) 0.0 ) - 1 ; switch_status [ 7 ] = 0 ;
switch_status_init [ 7 ] = 0 ; gState [ 7 ] = ( int_T ) 0.0 ; yswitch [ 7 ] =
1 / 0.001 ; switchTypes [ 7 ] = ( int_T ) 7.0 ; idxOutSw [ 7 ] = ( ( int_T )
0.0 ) - 1 ; switch_status [ 8 ] = 0 ; switch_status_init [ 8 ] = 0 ; gState [
8 ] = ( int_T ) 0.0 ; yswitch [ 8 ] = 1 / 0.001 ; switchTypes [ 8 ] = ( int_T
) 7.0 ; idxOutSw [ 8 ] = ( ( int_T ) 0.0 ) - 1 ; switch_status [ 9 ] = 0 ;
switch_status_init [ 9 ] = 0 ; gState [ 9 ] = ( int_T ) 0.0 ; yswitch [ 9 ] =
1 / 0.001 ; switchTypes [ 9 ] = ( int_T ) 7.0 ; idxOutSw [ 9 ] = ( ( int_T )
0.0 ) - 1 ; switch_status [ 10 ] = 0 ; switch_status_init [ 10 ] = 0 ; gState
[ 10 ] = ( int_T ) 0.0 ; yswitch [ 10 ] = 1 / 0.001 ; switchTypes [ 10 ] = (
int_T ) 7.0 ; idxOutSw [ 10 ] = ( ( int_T ) 0.0 ) - 1 ; switch_status [ 11 ]
= 0 ; switch_status_init [ 11 ] = 0 ; gState [ 11 ] = ( int_T ) 0.0 ; yswitch
[ 11 ] = 1 / 0.001 ; switchTypes [ 11 ] = ( int_T ) 7.0 ; idxOutSw [ 11 ] = (
( int_T ) 0.0 ) - 1 ; } } } void MdlEnable ( void ) { rtDW . hrhrz5nx05 = 1 ;
_ssSetSampleHit ( rtS , 3 , 1 ) ; _ssSetTaskTime ( rtS , 3 , ssGetT ( rtS ) )
; _ssSetVarNextHitTime ( rtS , 0 , ssGetT ( rtS ) ) ; ; } void MdlStart (
void ) { { void * * slioCatalogueAddr = rt_slioCatalogueAddr ( ) ; void * r2
= ( NULL ) ; void * * pOSigstreamManagerAddr = ( NULL ) ; const int
maxErrorBufferSize = 16384 ; char errMsgCreatingOSigstreamManager [ 16384 ] ;
bool errorCreatingOSigstreamManager = false ; const char *
errorAddingR2SharedResource = ( NULL ) ; * slioCatalogueAddr =
rtwGetNewSlioCatalogue ( rt_GetMatSigLogSelectorFileName ( ) ) ;
errorAddingR2SharedResource = rtwAddR2SharedResource (
rtwGetPointerFromUniquePtr ( rt_slioCatalogue ( ) ) , 1 ) ; if (
errorAddingR2SharedResource != ( NULL ) ) { rtwTerminateSlioCatalogue (
slioCatalogueAddr ) ; * slioCatalogueAddr = ( NULL ) ; ssSetErrorStatus ( rtS
, errorAddingR2SharedResource ) ; return ; } r2 = rtwGetR2SharedResource (
rtwGetPointerFromUniquePtr ( rt_slioCatalogue ( ) ) ) ;
pOSigstreamManagerAddr = rt_GetOSigstreamManagerAddr ( ) ;
errorCreatingOSigstreamManager = rtwOSigstreamManagerCreateInstance (
rt_GetMatSigLogSelectorFileName ( ) , r2 , pOSigstreamManagerAddr ,
errMsgCreatingOSigstreamManager , maxErrorBufferSize ) ; if (
errorCreatingOSigstreamManager ) { * pOSigstreamManagerAddr = ( NULL ) ;
ssSetErrorStatus ( rtS , errMsgCreatingOSigstreamManager ) ; return ; } } {
bool externalInputIsInDatasetFormat = false ; void * pISigstreamManager =
rt_GetISigstreamManager ( ) ; rtwISigstreamManagerGetInputIsInDatasetFormat (
pISigstreamManager , & externalInputIsInDatasetFormat ) ; if (
externalInputIsInDatasetFormat ) { } } { rtDW . acravwmzrm . AS = ( real_T *
) calloc ( 6 * 6 , sizeof ( real_T ) ) ; rtDW . acravwmzrm . BS = ( real_T *
) calloc ( 6 * 13 , sizeof ( real_T ) ) ; rtDW . acravwmzrm . CS = ( real_T *
) calloc ( 19 * 6 , sizeof ( real_T ) ) ; rtDW . acravwmzrm . DS = ( real_T *
) calloc ( 19 * 13 , sizeof ( real_T ) ) ; rtDW . acravwmzrm . DX_COL = (
real_T * ) calloc ( 19 , sizeof ( real_T ) ) ; rtDW . acravwmzrm . TMP2 = (
real_T * ) calloc ( 13 , sizeof ( real_T ) ) ; rtDW . acravwmzrm . BD_COL = (
real_T * ) calloc ( 6 , sizeof ( real_T ) ) ; rtDW . acravwmzrm . TMP1 = (
real_T * ) calloc ( 6 , sizeof ( real_T ) ) ; rtDW . acravwmzrm . XTMP = (
real_T * ) calloc ( 6 , sizeof ( real_T ) ) ; rtDW . acravwmzrm .
SWITCH_STATUS = ( int_T * ) calloc ( 12 , sizeof ( int_T ) ) ; rtDW .
acravwmzrm . SW_CHG = ( int_T * ) calloc ( 12 , sizeof ( int_T ) ) ; rtDW .
acravwmzrm . G_STATE = ( int_T * ) calloc ( 12 , sizeof ( int_T ) ) ; rtDW .
acravwmzrm . Y_SWITCH = ( real_T * ) calloc ( 12 , sizeof ( real_T ) ) ; rtDW
. acravwmzrm . SWITCH_TYPES = ( int_T * ) calloc ( 12 , sizeof ( int_T ) ) ;
rtDW . acravwmzrm . IDX_OUT_SW = ( int_T * ) calloc ( 12 , sizeof ( int_T ) )
; rtDW . acravwmzrm . SWITCH_STATUS_INIT = ( int_T * ) calloc ( 12 , sizeof (
int_T ) ) ; rtDW . acravwmzrm . USWLAST = ( real_T * ) calloc ( 12 , sizeof (
real_T ) ) ; } { int_T j ; { real_T * pBuffer = ( real_T * )
rt_TDelayCreateBuf ( 2 , 1024 , sizeof ( real_T ) ) ; if ( pBuffer == ( NULL
) ) { ssSetErrorStatus ( rtS , "vtdelay memory allocation error" ) ; return ;
} rtDW . oa20ztgur3 . Tail = 0 ; rtDW . oa20ztgur3 . Head = 0 ; rtDW .
oa20ztgur3 . Last = 0 ; rtDW . oa20ztgur3 . CircularBufSize = 1024 ; for ( j
= 0 ; j < 1024 ; j ++ ) { pBuffer [ j ] = rtP . VariableTimeDelay_InitOutput
; pBuffer [ 1024 + j ] = ssGetT ( rtS ) ; } rtDW . md5dd0ek23 . TUbufferPtrs
[ 0 ] = ( void * ) & pBuffer [ 0 ] ; rtDW . md5dd0ek23 . TUbufferPtrs [ 1 ] =
( void * ) & pBuffer [ 1024 ] ; } } MdlInitialize ( ) ; MdlEnable ( ) ; }
void MdlOutputs ( int_T tid ) { real_T ksd1h1x22m ; real_T oitryfon2u ;
real_T l2zqjgdzic ; boolean_T kp0pulsvvd ; real_T aqivkm0fnz ; real_T
kbojaesvrs ; real_T db2yehikwo ; real_T owmx3acfee ; real_T b1k4xsu1zz ;
uint32_T numCycles ; if ( ssIsSampleHit ( rtS , 1 , 0 ) ) { ksd1h1x22m = rtDW
. eha0ncbp1n ; oitryfon2u = rtP . R2_Gain * rtDW . eha0ncbp1n ; l2zqjgdzic =
1.000001 * oitryfon2u * 0.96711798839458663 / 0.9999 ; rtB . jm0fepi5hy =
rtDW . c5ajlc0mfe ; } if ( ssIsSampleHit ( rtS , 2 , 0 ) ) { rtB . li3sjxy4us
= rtP . Currentfilter_NumCoef * rtDW . en0plv4k2c ; rtB . k5nbgdao23 = ( rtB
. li3sjxy4us > rtP . Constant_Value ) ; if ( rtDW . pynvh21dnt != 0 ) { rtDW
. fkjvoa3cjk = rtB . jm0fepi5hy ; if ( rtDW . fkjvoa3cjk >= rtP .
inti_UpperSat ) { rtDW . fkjvoa3cjk = rtP . inti_UpperSat ; } else { if (
rtDW . fkjvoa3cjk <= rtP . inti_LowerSat ) { rtDW . fkjvoa3cjk = rtP .
inti_LowerSat ; } } } if ( ( rtB . k5nbgdao23 > 0.0 ) && ( rtDW . nnrtmdoux2
<= 0 ) ) { rtDW . fkjvoa3cjk = rtB . jm0fepi5hy ; if ( rtDW . fkjvoa3cjk >=
rtP . inti_UpperSat ) { rtDW . fkjvoa3cjk = rtP . inti_UpperSat ; } else { if
( rtDW . fkjvoa3cjk <= rtP . inti_LowerSat ) { rtDW . fkjvoa3cjk = rtP .
inti_LowerSat ; } } } if ( rtDW . fkjvoa3cjk >= rtP . inti_UpperSat ) { rtDW
. fkjvoa3cjk = rtP . inti_UpperSat ; } else { if ( rtDW . fkjvoa3cjk <= rtP .
inti_LowerSat ) { rtDW . fkjvoa3cjk = rtP . inti_LowerSat ; } } rtB .
jv5ez2v0jg = rtP . Gain_Gain * rtDW . fkjvoa3cjk ; } if ( ssIsSampleHit ( rtS
, 1 , 0 ) ) { kp0pulsvvd = ( rtB . jv5ez2v0jg > oitryfon2u ) ; } if (
ssIsSampleHit ( rtS , 2 , 0 ) ) { if ( rtB . jv5ez2v0jg < rtP .
Constant9_Value ) { rtB . jopvyc0gv2 = rtP . Constant9_Value ; } else { rtB .
jopvyc0gv2 = rtB . jv5ez2v0jg ; } } if ( ssIsSampleHit ( rtS , 1 , 0 ) ) { if
( kp0pulsvvd ) { aqivkm0fnz = oitryfon2u ; } else { aqivkm0fnz = rtB .
jopvyc0gv2 ; } if ( l2zqjgdzic <= aqivkm0fnz ) { aqivkm0fnz = oitryfon2u ; }
kbojaesvrs = - 0.0056188611036152806 * ksd1h1x22m / ( ksd1h1x22m - aqivkm0fnz
) * aqivkm0fnz ; db2yehikwo = - rtB . k5nbgdao23 * 0.0056188611036152806 *
rtB . li3sjxy4us * ksd1h1x22m / ( ksd1h1x22m - aqivkm0fnz ) ; owmx3acfee =
rtP . R3_Gain * ksd1h1x22m ; if ( ! ( rtB . jv5ez2v0jg > owmx3acfee ) ) {
oitryfon2u = - owmx3acfee * 0.999 * 0.1 * 0.9999 ; if ( rtB . jv5ez2v0jg <
oitryfon2u ) { owmx3acfee = oitryfon2u ; } else { owmx3acfee = rtB .
jv5ez2v0jg ; } } } if ( ssIsSampleHit ( rtS , 2 , 0 ) ) { rtB . gjfne5j4k4 =
( rtB . li3sjxy4us < rtP . Constant_Value_lr2ifdmtg1 ) ; rtB . a554efmfhn =
rtDW . lkl5kb0aas ; } if ( ssIsSampleHit ( rtS , 1 , 0 ) ) { switch ( (
int32_T ) rtP . Battery2_BatType ) { case 1 : b1k4xsu1zz = - ( rtP .
Constant4_Value * rtB . gjfne5j4k4 ) * 0.0056188611036152806 * ( rtP .
Constant4_Value * rtB . li3sjxy4us ) * ( 103.39999999999974 / ( rtP .
Constant4_Value * owmx3acfee + 10.339999999999975 ) ) ; break ; case 2 :
b1k4xsu1zz = rtP . Constant1_Value_i2yuqnswll * ksd1h1x22m ; b1k4xsu1zz = - (
rtP . Constant1_Value_i2yuqnswll * rtB . gjfne5j4k4 ) * 0.0056188611036152806
* ( rtP . Constant1_Value_i2yuqnswll * rtB . li3sjxy4us ) * b1k4xsu1zz / (
rtP . Constant1_Value_i2yuqnswll * owmx3acfee + b1k4xsu1zz * 0.1 ) ; break ;
case 3 : b1k4xsu1zz = - ( rtP . Constant3_Value * rtB . gjfne5j4k4 ) *
0.0056188611036152806 * ( rtP . Constant3_Value * rtB . li3sjxy4us ) * (
103.39999999999974 / ( muDoubleScalarAbs ( rtP . Constant3_Value * owmx3acfee
) + 10.339999999999975 ) ) ; break ; default : b1k4xsu1zz = - ( rtP .
Constant2_Value * rtB . gjfne5j4k4 ) * 0.0056188611036152806 * ( rtP .
Constant2_Value * rtB . li3sjxy4us ) * ( 103.39999999999974 / (
muDoubleScalarAbs ( rtP . Constant2_Value * owmx3acfee ) + 10.339999999999975
) ) ; break ; } } if ( ssIsSampleHit ( rtS , 2 , 0 ) ) { rtB . ej0kjicomg =
rtDW . lk0mznfi2g ; } if ( ssIsSampleHit ( rtS , 1 , 0 ) ) { switch ( (
int32_T ) rtP . Battery2_BatType ) { case 1 : ksd1h1x22m = rtB . a554efmfhn ;
break ; case 2 : if ( aqivkm0fnz > rtP . Saturation_UpperSat ) { owmx3acfee =
rtP . Saturation_UpperSat ; } else if ( aqivkm0fnz < rtP .
Saturation_LowerSat ) { owmx3acfee = rtP . Saturation_LowerSat ; } else {
owmx3acfee = aqivkm0fnz ; } ksd1h1x22m = muDoubleScalarExp ( -
0.61061946902654862 * owmx3acfee ) * 6.2981972296320894 ; break ; case 3 :
ksd1h1x22m = rtB . a554efmfhn ; break ; default : ksd1h1x22m = rtB .
a554efmfhn ; break ; } ksd1h1x22m = ( ( ( ( kbojaesvrs + db2yehikwo ) +
b1k4xsu1zz ) + ksd1h1x22m ) + - 0.0 * aqivkm0fnz ) + rtP .
Constant_Value_dojkfbmc2g ; kp0pulsvvd = ( ksd1h1x22m > rtP . Constant1_Value
) ; if ( kp0pulsvvd ) { rtB . ak32cdspnf = rtP . Constant1_Value ; } else if
( ksd1h1x22m < rtB . ej0kjicomg ) { rtB . ak32cdspnf = rtB . ej0kjicomg ; }
else { rtB . ak32cdspnf = ksd1h1x22m ; } } if ( ssIsSampleHit ( rtS , 2 , 0 )
) { { real_T accum ; int_T * switch_status = ( int_T * ) rtDW . acravwmzrm .
SWITCH_STATUS ; int_T * switch_status_init = ( int_T * ) rtDW . acravwmzrm .
SWITCH_STATUS_INIT ; int_T * SwitchChange = ( int_T * ) rtDW . acravwmzrm .
SW_CHG ; int_T * gState = ( int_T * ) rtDW . acravwmzrm . G_STATE ; real_T *
yswitch = ( real_T * ) rtDW . acravwmzrm . Y_SWITCH ; int_T * switchTypes = (
int_T * ) rtDW . acravwmzrm . SWITCH_TYPES ; int_T * idxOutSw = ( int_T * )
rtDW . acravwmzrm . IDX_OUT_SW ; real_T * DxCol = ( real_T * ) rtDW .
acravwmzrm . DX_COL ; real_T * tmp2 = ( real_T * ) rtDW . acravwmzrm . TMP2 ;
real_T * BDcol = ( real_T * ) rtDW . acravwmzrm . BD_COL ; real_T * tmp1 = (
real_T * ) rtDW . acravwmzrm . TMP1 ; real_T * uswlast = ( real_T * ) rtDW .
acravwmzrm . USWLAST ; int_T newState ; int_T swChanged = 0 ; int loopsToDo =
20 ; real_T temp ; memcpy ( switch_status_init , switch_status , 12 * sizeof
( int_T ) ) ; memcpy ( uswlast , & rtB . pzbu3qld2d [ 0 ] , 12 * sizeof (
real_T ) ) ; do { if ( loopsToDo == 1 ) { swChanged = 0 ; { int_T i1 ; for (
i1 = 0 ; i1 < 12 ; i1 ++ ) { swChanged = ( ( SwitchChange [ i1 ] =
switch_status_init [ i1 ] - switch_status [ i1 ] ) != 0 ) ? 1 : swChanged ;
switch_status [ i1 ] = switch_status_init [ i1 ] ; } } } else { real_T * Cs =
( real_T * ) rtDW . acravwmzrm . CS ; real_T * Ds = ( real_T * ) rtDW .
acravwmzrm . DS ; { int_T i1 ; real_T * y0 = & rtB . pzbu3qld2d [ 0 ] ; for (
i1 = 0 ; i1 < 19 ; i1 ++ ) { accum = 0.0 ; { int_T i2 ; real_T * xd = & rtDW
. lc3ksudrjg [ 0 ] ; for ( i2 = 0 ; i2 < 6 ; i2 ++ ) { accum += * ( Cs ++ ) *
xd [ i2 ] ; } } { int_T i2 ; const real_T * u0 = & rtP . SwitchCurrents_Value
[ 0 ] ; for ( i2 = 0 ; i2 < 12 ; i2 ++ ) { accum += * ( Ds ++ ) * u0 [ i2 ] ;
} accum += * ( Ds ++ ) * rtB . ak32cdspnf ; } y0 [ i1 ] = accum ; } }
swChanged = 0 ; { int_T i1 ; real_T * y0 = & rtB . pzbu3qld2d [ 0 ] ; for (
i1 = 0 ; i1 < 12 ; i1 ++ ) { newState = ( ( y0 [ i1 ] > 0.0 ) && ( gState [
i1 ] > 0 ) ) || ( y0 [ i1 ] < 0.0 ) ? 1 : ( ( ( y0 [ i1 ] > 0.0 ) && gState [
i1 ] == 0 ) ? 0 : switch_status [ i1 ] ) ; swChanged = ( ( SwitchChange [ i1
] = newState - switch_status [ i1 ] ) != 0 ) ? 1 : swChanged ; switch_status
[ i1 ] = newState ; } } } if ( swChanged ) { real_T * As = ( real_T * ) rtDW
. acravwmzrm . AS ; real_T * Cs = ( real_T * ) rtDW . acravwmzrm . CS ;
real_T * Bs = ( real_T * ) rtDW . acravwmzrm . BS ; real_T * Ds = ( real_T *
) rtDW . acravwmzrm . DS ; real_T a1 ; { int_T i1 ; for ( i1 = 0 ; i1 < 12 ;
i1 ++ ) { if ( SwitchChange [ i1 ] != 0 ) { a1 = 1000.0 * SwitchChange [ i1 ]
; temp = 1 / ( 1 - Ds [ i1 * 14 ] * a1 ) ; { int_T i2 ; for ( i2 = 0 ; i2 <
19 ; i2 ++ ) { DxCol [ i2 ] = Ds [ i2 * 13 + i1 ] * temp * a1 ; } } DxCol [
i1 ] = temp ; { int_T i2 ; for ( i2 = 0 ; i2 < 6 ; i2 ++ ) { BDcol [ i2 ] =
Bs [ i2 * 13 + i1 ] * a1 ; } } memcpy ( tmp1 , & Cs [ i1 * 6 ] , 6 * sizeof (
real_T ) ) ; memset ( & Cs [ i1 * 6 ] , '\0' , 6 * sizeof ( real_T ) ) ;
memcpy ( tmp2 , & Ds [ i1 * 13 ] , 13 * sizeof ( real_T ) ) ; memset ( & Ds [
i1 * 13 ] , '\0' , 13 * sizeof ( real_T ) ) ; { int_T i2 ; for ( i2 = 0 ; i2
< 19 ; i2 ++ ) { a1 = DxCol [ i2 ] ; { int_T i3 ; for ( i3 = 0 ; i3 < 6 ; i3
++ ) { Cs [ i2 * 6 + i3 ] += a1 * tmp1 [ i3 ] ; } } { int_T i3 ; for ( i3 = 0
; i3 < 13 ; i3 ++ ) { Ds [ i2 * 13 + i3 ] += a1 * tmp2 [ i3 ] ; } } } } {
int_T i2 ; for ( i2 = 0 ; i2 < 6 ; i2 ++ ) { a1 = BDcol [ i2 ] ; { int_T i3 ;
for ( i3 = 0 ; i3 < 6 ; i3 ++ ) { As [ i2 * 6 + i3 ] += a1 * Cs [ i1 * 6 + i3
] ; } } { int_T i3 ; for ( i3 = 0 ; i3 < 13 ; i3 ++ ) { Bs [ i2 * 13 + i3 ]
+= a1 * Ds [ i1 * 13 + i3 ] ; } } } } } } } } } while ( swChanged > 0 && --
loopsToDo > 0 ) ; if ( loopsToDo == 0 ) { real_T * Cs = ( real_T * ) rtDW .
acravwmzrm . CS ; real_T * Ds = ( real_T * ) rtDW . acravwmzrm . DS ; { int_T
i1 ; real_T * y0 = & rtB . pzbu3qld2d [ 0 ] ; for ( i1 = 0 ; i1 < 19 ; i1 ++
) { accum = 0.0 ; { int_T i2 ; real_T * xd = & rtDW . lc3ksudrjg [ 0 ] ; for
( i2 = 0 ; i2 < 6 ; i2 ++ ) { accum += * ( Cs ++ ) * xd [ i2 ] ; } } { int_T
i2 ; const real_T * u0 = & rtP . SwitchCurrents_Value [ 0 ] ; for ( i2 = 0 ;
i2 < 12 ; i2 ++ ) { accum += * ( Ds ++ ) * u0 [ i2 ] ; } accum += * ( Ds ++ )
* rtB . ak32cdspnf ; } y0 [ i1 ] = accum ; } } } { int_T i1 ; real_T * y1 = &
rtB . epaqtk3cja [ 0 ] ; for ( i1 = 0 ; i1 < 12 ; i1 ++ ) { y1 [ i1 ] = (
real_T ) switch_status [ i1 ] ; } } } rtB . jpckkkfzax = rtP .
donotdeletethisgain_Gain * rtB . pzbu3qld2d [ 18 ] ; rtB . bhdace0fwy = ( (
real_T ) ( rtB . jpckkkfzax < rtP . Constant_Value_hk5l1gxrlr ) * rtP .
Gain4_Gain - rtB . a554efmfhn ) * muDoubleScalarAbs ( rtB . jpckkkfzax ) *
rtP . Gain1_Gain ; rtB . jvdkfyqgfr = rtP . R1_Gain * rtB . jpckkkfzax ; } if
( ssIsSampleHit ( rtS , 1 , 0 ) ) { rtB . lrowvh1vz5 = rtP . Gain2_Gain *
aqivkm0fnz ; } if ( ssIsSampleHit ( rtS , 3 , 0 ) ) { b1k4xsu1zz =
ssGetTaskTime ( rtS , 3 ) ; if ( ssGetTNextWasAdjusted ( rtS , 3 ) ) { rtDW .
mlafn5tdws = _ssGetVarNextHitTime ( rtS , 0 ) ; } if ( rtDW . hrhrz5nx05 != 0
) { rtDW . hrhrz5nx05 = 0 ; if ( b1k4xsu1zz >= rtP .
PulseGenerator_PhaseDelay ) { ksd1h1x22m = ( b1k4xsu1zz - rtP .
PulseGenerator_PhaseDelay ) / rtP . PulseGenerator_Period ; numCycles = (
uint32_T ) muDoubleScalarFloor ( ksd1h1x22m ) ; if ( muDoubleScalarAbs ( (
real_T ) ( numCycles + 1U ) - ksd1h1x22m ) < DBL_EPSILON * ksd1h1x22m ) {
numCycles ++ ; } rtDW . ld1h5zmwhf = numCycles ; ksd1h1x22m = ( ( real_T )
numCycles * rtP . PulseGenerator_Period + rtP . PulseGenerator_PhaseDelay ) +
rtP . PulseGenerator_Duty * rtP . PulseGenerator_Period / 100.0 ; if (
b1k4xsu1zz < ksd1h1x22m ) { rtDW . hfz4qdsjaw = 1 ; rtDW . mlafn5tdws =
ksd1h1x22m ; } else { rtDW . hfz4qdsjaw = 0 ; rtDW . mlafn5tdws = ( real_T )
( numCycles + 1U ) * rtP . PulseGenerator_Period + rtP .
PulseGenerator_PhaseDelay ; } } else { rtDW . ld1h5zmwhf = rtP .
PulseGenerator_PhaseDelay != 0.0 ? - 1 : 0 ; rtDW . hfz4qdsjaw = 0 ; rtDW .
mlafn5tdws = rtP . PulseGenerator_PhaseDelay ; } } else { if ( rtDW .
mlafn5tdws <= b1k4xsu1zz ) { if ( rtDW . hfz4qdsjaw == 1 ) { rtDW .
hfz4qdsjaw = 0 ; rtDW . mlafn5tdws = ( real_T ) ( rtDW . ld1h5zmwhf + 1LL ) *
rtP . PulseGenerator_Period + rtP . PulseGenerator_PhaseDelay ; } else { rtDW
. ld1h5zmwhf ++ ; rtDW . hfz4qdsjaw = 1 ; rtDW . mlafn5tdws = ( rtP .
PulseGenerator_Duty * rtP . PulseGenerator_Period * 0.01 + ( real_T ) rtDW .
ld1h5zmwhf * rtP . PulseGenerator_Period ) + rtP . PulseGenerator_PhaseDelay
; } } } _ssSetVarNextHitTime ( rtS , 0 , rtDW . mlafn5tdws ) ; if ( rtDW .
hfz4qdsjaw == 1 ) { rtB . ivdydyjay5 = rtP . PulseGenerator_Amp ; } else {
rtB . ivdydyjay5 = 0.0 ; } } if ( ssIsSampleHit ( rtS , 1 , 0 ) ) { rtB .
jtceafxzhe = rtB . ivdydyjay5 ; kp0pulsvvd = ! ( rtB . ivdydyjay5 != 0.0 ) ;
rtB . ff14xrgbyc = kp0pulsvvd ; rtB . a3yghnp13h = rtB . ivdydyjay5 ; rtB .
l2xc1zs2cs = kp0pulsvvd ; } { real_T * * uBuffer = ( real_T * * ) & rtDW .
md5dd0ek23 . TUbufferPtrs [ 0 ] ; real_T * * tBuffer = ( real_T * * ) & rtDW
. md5dd0ek23 . TUbufferPtrs [ 1 ] ; real_T simTime = ssGetT ( rtS ) ; real_T
appliedDelay ; appliedDelay = rtB . fhzakorsbe ; if ( appliedDelay > rtP .
VariableTimeDelay_MaxDelay ) { appliedDelay = rtP .
VariableTimeDelay_MaxDelay ; } if ( appliedDelay < 0.0 ) { appliedDelay = 0.0
; } if ( appliedDelay == 0.0 ) { rtB . a3u11f1k3e = rtB . ivdydyjay5 ; } else
{ rtB . a3u11f1k3e = rt_TDelayInterpolate ( simTime - appliedDelay , 0.0 , *
tBuffer , * uBuffer , rtDW . oa20ztgur3 . CircularBufSize , & rtDW .
oa20ztgur3 . Last , rtDW . oa20ztgur3 . Tail , rtDW . oa20ztgur3 . Head , rtP
. VariableTimeDelay_InitOutput , 1 , ( boolean_T ) ( ssIsMinorTimeStep ( rtS
) && ( ssGetTimeOfLastOutput ( rtS ) == ssGetT ( rtS ) ) ) ) ; } } kp0pulsvvd
= ! ( rtB . a3u11f1k3e != 0.0 ) ; rtB . lmwx5pbjmm = kp0pulsvvd ; rtB .
gx50s4441o = kp0pulsvvd ; if ( ssIsSampleHit ( rtS , 2 , 0 ) ) { rtB .
kiv3pkk1kn = rtP . donotdeletethisgain_Gain_fg4io11mnq * rtB . pzbu3qld2d [
17 ] ; } rtB . ckh3c5i4lj = muDoubleScalarSin ( rtP . SineWave_Freq *
ssGetTaskTime ( rtS , 0 ) + rtP . SineWave_Phase ) * rtP . SineWave_Amp + rtP
. SineWave_Bias ; rtB . afgvqcd1sf = look1_binlxpw ( muDoubleScalarRem (
ssGetT ( rtS ) - 0.0 , rtP . Constant_Value_feerddwv2v ) , rtP .
LookUpTable1_bp01Data , rtP . RepeatingSequence_rep_seq_y , 2U ) ; if (
ssIsSampleHit ( rtS , 1 , 0 ) ) { if ( ssIsMajorTimeStep ( rtS ) ) { rtDW .
ke5ctgsdl2 = ( rtB . ckh3c5i4lj > rtB . afgvqcd1sf ) ; } rtB . lklzs2hass =
rtDW . ke5ctgsdl2 ; rtB . p1mco2igwb = rtDW . ke5ctgsdl2 ; } if (
ssIsSampleHit ( rtS , 2 , 0 ) ) { rtB . cnj0q32jqr = rtP .
donotdeletethisgain_Gain_kxf3va355p * rtB . pzbu3qld2d [ 14 ] ; rtB .
in0hdnitgm = rtP . donotdeletethisgain_Gain_l3rtocophr * rtB . pzbu3qld2d [
12 ] ; rtB . cte4udvwnz = rtP . donotdeletethisgain_Gain_nx3bdh4cen * rtB .
pzbu3qld2d [ 15 ] ; rtB . cwlkyq0h1t = rtP .
donotdeletethisgain_Gain_bjr1sf4d2g * rtB . pzbu3qld2d [ 13 ] ; rtB .
ngerahvzgz = rtP . donotdeletethisgain_Gain_efauxqft4s * rtB . pzbu3qld2d [
16 ] ; } rtB . ovc5h2apbk = muDoubleScalarSin ( rtP . SineWave1_Freq *
ssGetTaskTime ( rtS , 0 ) + rtP . SineWave1_Phase ) * rtP . SineWave1_Amp +
rtP . SineWave1_Bias ; rtB . nb1iuvxsan = look1_binlxpw ( muDoubleScalarRem (
ssGetT ( rtS ) - 0.0 , rtP . Constant_Value_btsdtqrts3 ) , rtP .
LookUpTable1_bp01Data_lwonzggafw , rtP . RepeatingSequence1_rep_seq_y , 2U )
; if ( ssIsSampleHit ( rtS , 1 , 0 ) ) { if ( ssIsMajorTimeStep ( rtS ) ) {
rtDW . fg2k1klecc = ( rtB . ovc5h2apbk > rtB . nb1iuvxsan ) ; } rtB .
ibcg32icm5 = rtDW . fg2k1klecc ; rtB . gqwjymnck4 = rtDW . fg2k1klecc ; }
UNUSED_PARAMETER ( tid ) ; } void MdlOutputsTID4 ( int_T tid ) { rtB .
fhzakorsbe = rtP . Gain_Gain_legxhnnfof * rtP . Constant_Value_j0j5kt5zqt ;
UNUSED_PARAMETER ( tid ) ; } void MdlUpdate ( int_T tid ) { if (
ssIsSampleHit ( rtS , 1 , 0 ) ) { rtDW . eha0ncbp1n = rtP . Constant12_Value
; rtDW . c5ajlc0mfe = rtB . lrowvh1vz5 ; } if ( ssIsSampleHit ( rtS , 2 , 0 )
) { rtDW . en0plv4k2c = ( rtB . jpckkkfzax - rtP . Currentfilter_DenCoef [ 1
] * rtDW . en0plv4k2c ) / rtP . Currentfilter_DenCoef [ 0 ] ; rtDW .
pynvh21dnt = 0U ; rtDW . fkjvoa3cjk += rtP . inti_gainval * rtB . jpckkkfzax
; if ( rtDW . fkjvoa3cjk >= rtP . inti_UpperSat ) { rtDW . fkjvoa3cjk = rtP .
inti_UpperSat ; } else { if ( rtDW . fkjvoa3cjk <= rtP . inti_LowerSat ) {
rtDW . fkjvoa3cjk = rtP . inti_LowerSat ; } } if ( rtB . k5nbgdao23 > 0.0 ) {
rtDW . nnrtmdoux2 = 1 ; } else if ( rtB . k5nbgdao23 < 0.0 ) { rtDW .
nnrtmdoux2 = - 1 ; } else if ( rtB . k5nbgdao23 == 0.0 ) { rtDW . nnrtmdoux2
= 0 ; } else { rtDW . nnrtmdoux2 = 2 ; } rtDW . lkl5kb0aas += rtP .
DiscreteTimeIntegrator_gainval * rtB . bhdace0fwy ; rtDW . lk0mznfi2g = rtB .
jvdkfyqgfr ; { const real_T * As = ( real_T * ) rtDW . acravwmzrm . AS ;
const real_T * Bs = ( real_T * ) rtDW . acravwmzrm . BS ; real_T * xtmp = (
real_T * ) rtDW . acravwmzrm . XTMP ; real_T accum ; { int_T i1 ; real_T * xd
= & rtDW . lc3ksudrjg [ 0 ] ; for ( i1 = 0 ; i1 < 6 ; i1 ++ ) { accum = 0.0 ;
{ int_T i2 ; real_T * xd = & rtDW . lc3ksudrjg [ 0 ] ; for ( i2 = 0 ; i2 < 6
; i2 ++ ) { accum += * ( As ++ ) * xd [ i2 ] ; } } { int_T i2 ; const real_T
* u0 = rtP . SwitchCurrents_Value ; for ( i2 = 0 ; i2 < 12 ; i2 ++ ) { accum
+= * ( Bs ++ ) * u0 [ i2 ] ; } accum += * ( Bs ++ ) * rtB . ak32cdspnf ; }
xtmp [ i1 ] = accum ; } } { int_T i1 ; real_T * xd = & rtDW . lc3ksudrjg [ 0
] ; for ( i1 = 0 ; i1 < 6 ; i1 ++ ) { xd [ i1 ] = xtmp [ i1 ] ; } } { int_T *
gState = ( int_T * ) rtDW . acravwmzrm . G_STATE ; * ( gState ++ ) = ( int_T
) rtB . ibcg32icm5 ; * ( gState ++ ) = ( int_T ) rtB . lklzs2hass ; * (
gState ++ ) = ( int_T ) rtB . a3u11f1k3e ; * ( gState ++ ) = ( int_T ) rtB .
jtceafxzhe ; * ( gState ++ ) = ( int_T ) rtB . p1mco2igwb ; * ( gState ++ ) =
( int_T ) rtB . gqwjymnck4 ; * ( gState ++ ) = ( int_T ) rtB . ff14xrgbyc ; *
( gState ++ ) = ( int_T ) rtB . a3yghnp13h ; * ( gState ++ ) = ( int_T ) rtB
. l2xc1zs2cs ; * ( gState ++ ) = ( int_T ) rtB . a3u11f1k3e ; * ( gState ++ )
= ( int_T ) rtB . lmwx5pbjmm ; * ( gState ++ ) = ( int_T ) rtB . gx50s4441o ;
} } } { real_T * * uBuffer = ( real_T * * ) & rtDW . md5dd0ek23 .
TUbufferPtrs [ 0 ] ; real_T * * tBuffer = ( real_T * * ) & rtDW . md5dd0ek23
. TUbufferPtrs [ 1 ] ; real_T * * xBuffer = ( NULL ) ; real_T simTime =
ssGetT ( rtS ) ; rtDW . oa20ztgur3 . Head = ( ( rtDW . oa20ztgur3 . Head < (
rtDW . oa20ztgur3 . CircularBufSize - 1 ) ) ? ( rtDW . oa20ztgur3 . Head + 1
) : 0 ) ; if ( rtDW . oa20ztgur3 . Head == rtDW . oa20ztgur3 . Tail ) { if (
! rt_TDelayUpdateTailOrGrowBuf ( & rtDW . oa20ztgur3 . CircularBufSize , &
rtDW . oa20ztgur3 . Tail , & rtDW . oa20ztgur3 . Head , & rtDW . oa20ztgur3 .
Last , simTime - rtP . VariableTimeDelay_MaxDelay , tBuffer , uBuffer ,
xBuffer , ( boolean_T ) 0 , ( boolean_T ) 0 , & rtDW . oa20ztgur3 .
MaxNewBufSize ) ) { ssSetErrorStatus ( rtS ,
"vtdelay memory allocation error" ) ; return ; } } ( * tBuffer ) [ rtDW .
oa20ztgur3 . Head ] = simTime ; ( * uBuffer ) [ rtDW . oa20ztgur3 . Head ] =
rtB . ivdydyjay5 ; } UNUSED_PARAMETER ( tid ) ; } void MdlUpdateTID4 ( int_T
tid ) { UNUSED_PARAMETER ( tid ) ; } void MdlZeroCrossings ( void ) { ZCV *
_rtZCSV ; _rtZCSV = ( ( ZCV * ) ssGetSolverZcSignalVector ( rtS ) ) ; _rtZCSV
-> esthz3dzfe = rtB . ckh3c5i4lj - rtB . afgvqcd1sf ; _rtZCSV -> f5exq0x5pw =
rtB . ovc5h2apbk - rtB . nb1iuvxsan ; } void MdlTerminate ( void ) { { free (
rtDW . acravwmzrm . AS ) ; free ( rtDW . acravwmzrm . BS ) ; free ( rtDW .
acravwmzrm . CS ) ; free ( rtDW . acravwmzrm . DS ) ; free ( rtDW .
acravwmzrm . DX_COL ) ; free ( rtDW . acravwmzrm . TMP2 ) ; free ( rtDW .
acravwmzrm . BD_COL ) ; free ( rtDW . acravwmzrm . TMP1 ) ; free ( rtDW .
acravwmzrm . XTMP ) ; free ( rtDW . acravwmzrm . G_STATE ) ; free ( rtDW .
acravwmzrm . SWITCH_STATUS ) ; free ( rtDW . acravwmzrm . SW_CHG ) ; free (
rtDW . acravwmzrm . SWITCH_STATUS_INIT ) ; } rt_TDelayFreeBuf ( rtDW .
md5dd0ek23 . TUbufferPtrs [ 0 ] ) ; if ( rt_slioCatalogue ( ) != ( NULL ) ) {
void * * slioCatalogueAddr = rt_slioCatalogueAddr ( ) ;
rtwSaveDatasetsToMatFile ( rtwGetPointerFromUniquePtr ( rt_slioCatalogue ( )
) , rt_GetMatSigstreamLoggingFileName ( ) ) ; rtwTerminateSlioCatalogue (
slioCatalogueAddr ) ; * slioCatalogueAddr = NULL ; } } void
MdlInitializeSizes ( void ) { ssSetNumContStates ( rtS , 0 ) ; ssSetNumY (
rtS , 0 ) ; ssSetNumU ( rtS , 0 ) ; ssSetDirectFeedThrough ( rtS , 0 ) ;
ssSetNumSampleTimes ( rtS , 4 ) ; ssSetNumBlocks ( rtS , 192 ) ;
ssSetNumBlockIO ( rtS , 38 ) ; ssSetNumBlockParams ( rtS , 563 ) ; } void
MdlInitializeSampleTimes ( void ) { ssSetSampleTime ( rtS , 0 , 0.0 ) ;
ssSetSampleTime ( rtS , 1 , 0.0 ) ; ssSetSampleTime ( rtS , 2 , 1.0E-6 ) ;
ssSetSampleTime ( rtS , 3 , - 2.0 ) ; ssSetOffsetTime ( rtS , 0 , 0.0 ) ;
ssSetOffsetTime ( rtS , 1 , 1.0 ) ; ssSetOffsetTime ( rtS , 2 , 0.0 ) ;
ssSetOffsetTime ( rtS , 3 , 0.0 ) ; } void raccel_set_checksum ( ) {
ssSetChecksumVal ( rtS , 0 , 1867269284U ) ; ssSetChecksumVal ( rtS , 1 ,
3284181192U ) ; ssSetChecksumVal ( rtS , 2 , 2068463625U ) ; ssSetChecksumVal
( rtS , 3 , 2424550291U ) ; }
#if defined(_MSC_VER)
#pragma optimize( "", off )
#endif
SimStruct * raccel_register_model ( void ) { static struct _ssMdlInfo mdlInfo
; ( void ) memset ( ( char * ) rtS , 0 , sizeof ( SimStruct ) ) ; ( void )
memset ( ( char * ) & mdlInfo , 0 , sizeof ( struct _ssMdlInfo ) ) ;
ssSetMdlInfoPtr ( rtS , & mdlInfo ) ; { static time_T mdlPeriod [
NSAMPLE_TIMES ] ; static time_T mdlOffset [ NSAMPLE_TIMES ] ; static time_T
mdlTaskTimes [ NSAMPLE_TIMES ] ; static int_T mdlTsMap [ NSAMPLE_TIMES ] ;
static int_T mdlSampleHits [ NSAMPLE_TIMES ] ; static boolean_T
mdlTNextWasAdjustedPtr [ NSAMPLE_TIMES ] ; static int_T mdlPerTaskSampleHits
[ NSAMPLE_TIMES * NSAMPLE_TIMES ] ; static time_T mdlTimeOfNextSampleHit [
NSAMPLE_TIMES ] ; { int_T i ; for ( i = 0 ; i < NSAMPLE_TIMES ; i ++ ) {
mdlPeriod [ i ] = 0.0 ; mdlOffset [ i ] = 0.0 ; mdlTaskTimes [ i ] = 0.0 ;
mdlTsMap [ i ] = i ; mdlSampleHits [ i ] = 1 ; } } ssSetSampleTimePtr ( rtS ,
& mdlPeriod [ 0 ] ) ; ssSetOffsetTimePtr ( rtS , & mdlOffset [ 0 ] ) ;
ssSetSampleTimeTaskIDPtr ( rtS , & mdlTsMap [ 0 ] ) ; ssSetTPtr ( rtS , &
mdlTaskTimes [ 0 ] ) ; ssSetSampleHitPtr ( rtS , & mdlSampleHits [ 0 ] ) ;
ssSetTNextWasAdjustedPtr ( rtS , & mdlTNextWasAdjustedPtr [ 0 ] ) ;
ssSetPerTaskSampleHitsPtr ( rtS , & mdlPerTaskSampleHits [ 0 ] ) ;
ssSetTimeOfNextSampleHitPtr ( rtS , & mdlTimeOfNextSampleHit [ 0 ] ) ; }
ssSetSolverMode ( rtS , SOLVER_MODE_SINGLETASKING ) ; { ssSetBlockIO ( rtS ,
( ( void * ) & rtB ) ) ; ( void ) memset ( ( ( void * ) & rtB ) , 0 , sizeof
( B ) ) ; } { void * dwork = ( void * ) & rtDW ; ssSetRootDWork ( rtS , dwork
) ; ( void ) memset ( dwork , 0 , sizeof ( DW ) ) ; } { static
DataTypeTransInfo dtInfo ; ( void ) memset ( ( char_T * ) & dtInfo , 0 ,
sizeof ( dtInfo ) ) ; ssSetModelMappingInfo ( rtS , & dtInfo ) ; dtInfo .
numDataTypes = 18 ; dtInfo . dataTypeSizes = & rtDataTypeSizes [ 0 ] ; dtInfo
. dataTypeNames = & rtDataTypeNames [ 0 ] ; dtInfo . BTransTable = &
rtBTransTable ; dtInfo . PTransTable = & rtPTransTable ; dtInfo .
dataTypeInfoTable = rtDataTypeInfoTable ; } full_sys_InitializeDataMapInfo (
) ; ssSetIsRapidAcceleratorActive ( rtS , true ) ; ssSetRootSS ( rtS , rtS )
; ssSetVersion ( rtS , SIMSTRUCT_VERSION_LEVEL2 ) ; ssSetModelName ( rtS ,
"full_sys" ) ; ssSetPath ( rtS , "full_sys" ) ; ssSetTStart ( rtS , 0.0 ) ;
ssSetTFinal ( rtS , 5.0 ) ; { static RTWLogInfo rt_DataLoggingInfo ;
rt_DataLoggingInfo . loggingInterval = NULL ; ssSetRTWLogInfo ( rtS , &
rt_DataLoggingInfo ) ; } { { static int_T rt_LoggedStateWidths [ ] = { 1 , 1
, 1 , 6 } ; static int_T rt_LoggedStateNumDimensions [ ] = { 1 , 1 , 1 , 1 }
; static int_T rt_LoggedStateDimensions [ ] = { 1 , 1 , 1 , 6 } ; static
boolean_T rt_LoggedStateIsVarDims [ ] = { 0 , 0 , 0 , 0 } ; static
BuiltInDTypeId rt_LoggedStateDataTypeIds [ ] = { SS_DOUBLE , SS_DOUBLE ,
SS_DOUBLE , SS_DOUBLE } ; static int_T rt_LoggedStateComplexSignals [ ] = { 0
, 0 , 0 , 0 } ; static RTWPreprocessingFcnPtr
rt_LoggingStatePreprocessingFcnPtrs [ ] = { ( NULL ) , ( NULL ) , ( NULL ) ,
( NULL ) } ; static const char_T * rt_LoggedStateLabels [ ] = { "states" ,
"DSTATE" , "DSTATE" , "DSTATE" } ; static const char_T *
rt_LoggedStateBlockNames [ ] = { "full_sys/Battery2/Model/Current filter" ,
"full_sys/Battery2/Model/int(i)" ,
"full_sys/Battery2/Model/Exp/Discrete-Time\nIntegrator" ,
"full_sys/powergui1/EquivalentModel1/State-Space" } ; static const char_T *
rt_LoggedStateNames [ ] = { "states" , "DSTATE" , "DSTATE" , "DSTATE" } ;
static boolean_T rt_LoggedStateCrossMdlRef [ ] = { 0 , 0 , 0 , 0 } ; static
RTWLogDataTypeConvert rt_RTWLogDataTypeConvert [ ] = { { 0 , SS_DOUBLE ,
SS_DOUBLE , 0 , 0 , 0 , 1.0 , 0 , 0.0 } , { 0 , SS_DOUBLE , SS_DOUBLE , 0 , 0
, 0 , 1.0 , 0 , 0.0 } , { 0 , SS_DOUBLE , SS_DOUBLE , 0 , 0 , 0 , 1.0 , 0 ,
0.0 } , { 0 , SS_DOUBLE , SS_DOUBLE , 0 , 0 , 0 , 1.0 , 0 , 0.0 } } ; static
RTWLogSignalInfo rt_LoggedStateSignalInfo = { 4 , rt_LoggedStateWidths ,
rt_LoggedStateNumDimensions , rt_LoggedStateDimensions ,
rt_LoggedStateIsVarDims , ( NULL ) , ( NULL ) , rt_LoggedStateDataTypeIds ,
rt_LoggedStateComplexSignals , ( NULL ) , rt_LoggingStatePreprocessingFcnPtrs
, { rt_LoggedStateLabels } , ( NULL ) , ( NULL ) , ( NULL ) , {
rt_LoggedStateBlockNames } , { rt_LoggedStateNames } ,
rt_LoggedStateCrossMdlRef , rt_RTWLogDataTypeConvert } ; static void *
rt_LoggedStateSignalPtrs [ 4 ] ; rtliSetLogXSignalPtrs ( ssGetRTWLogInfo (
rtS ) , ( LogSignalPtrsType ) rt_LoggedStateSignalPtrs ) ;
rtliSetLogXSignalInfo ( ssGetRTWLogInfo ( rtS ) , & rt_LoggedStateSignalInfo
) ; rt_LoggedStateSignalPtrs [ 0 ] = ( void * ) & rtDW . en0plv4k2c ;
rt_LoggedStateSignalPtrs [ 1 ] = ( void * ) & rtDW . fkjvoa3cjk ;
rt_LoggedStateSignalPtrs [ 2 ] = ( void * ) & rtDW . lkl5kb0aas ;
rt_LoggedStateSignalPtrs [ 3 ] = ( void * ) rtDW . lc3ksudrjg ; } rtliSetLogT
( ssGetRTWLogInfo ( rtS ) , "tout" ) ; rtliSetLogX ( ssGetRTWLogInfo ( rtS )
, "" ) ; rtliSetLogXFinal ( ssGetRTWLogInfo ( rtS ) , "" ) ;
rtliSetLogVarNameModifier ( ssGetRTWLogInfo ( rtS ) , "none" ) ;
rtliSetLogFormat ( ssGetRTWLogInfo ( rtS ) , 4 ) ; rtliSetLogMaxRows (
ssGetRTWLogInfo ( rtS ) , 0 ) ; rtliSetLogDecimation ( ssGetRTWLogInfo ( rtS
) , 1 ) ; rtliSetLogY ( ssGetRTWLogInfo ( rtS ) , "" ) ;
rtliSetLogYSignalInfo ( ssGetRTWLogInfo ( rtS ) , ( NULL ) ) ;
rtliSetLogYSignalPtrs ( ssGetRTWLogInfo ( rtS ) , ( NULL ) ) ; } { static
ssSolverInfo slvrInfo ; static uint8_T zcAttributes [ 2 ] = { ( ZC_EVENT_ALL
) , ( ZC_EVENT_ALL ) } ; ssSetStepSize ( rtS , 1.0E-6 ) ; ssSetMinStepSize (
rtS , 0.0 ) ; ssSetMaxNumMinSteps ( rtS , - 1 ) ; ssSetMinStepViolatedError (
rtS , 0 ) ; ssSetMaxStepSize ( rtS , 1.0E-6 ) ; ssSetSolverMaxOrder ( rtS , -
1 ) ; ssSetSolverRefineFactor ( rtS , 1 ) ; ssSetOutputTimes ( rtS , ( NULL )
) ; ssSetNumOutputTimes ( rtS , 0 ) ; ssSetOutputTimesOnly ( rtS , 0 ) ;
ssSetOutputTimesIndex ( rtS , 0 ) ; ssSetZCCacheNeedsReset ( rtS , 0 ) ;
ssSetDerivCacheNeedsReset ( rtS , 0 ) ; ssSetNumNonContDerivSigInfos ( rtS ,
0 ) ; ssSetNonContDerivSigInfos ( rtS , ( NULL ) ) ; ssSetSolverInfo ( rtS ,
& slvrInfo ) ; ssSetSolverName ( rtS , "VariableStepDiscrete" ) ;
ssSetVariableStepSolver ( rtS , 1 ) ; ssSetSolverConsistencyChecking ( rtS ,
0 ) ; ssSetSolverAdaptiveZcDetection ( rtS , 0 ) ;
ssSetSolverRobustResetMethod ( rtS , 0 ) ; ssSetSolverStateProjection ( rtS ,
0 ) ; ssSetSolverMassMatrixType ( rtS , ( ssMatrixType ) 0 ) ;
ssSetSolverMassMatrixNzMax ( rtS , 0 ) ; ssSetModelOutputs ( rtS , MdlOutputs
) ; ssSetModelLogData ( rtS , rt_UpdateTXYLogVars ) ;
ssSetModelLogDataIfInInterval ( rtS , rt_UpdateTXXFYLogVars ) ;
ssSetModelUpdate ( rtS , MdlUpdate ) ; ssSetSolverZcSignalAttrib ( rtS ,
zcAttributes ) ; ssSetSolverNumZcSignals ( rtS , 2 ) ;
ssSetModelZeroCrossings ( rtS , MdlZeroCrossings ) ;
ssSetSolverConsecutiveZCsStepRelTol ( rtS , 2.8421709430404007E-13 ) ;
ssSetSolverMaxConsecutiveZCs ( rtS , 1000 ) ; ssSetSolverConsecutiveZCsError
( rtS , 2 ) ; ssSetSolverMaskedZcDiagnostic ( rtS , 1 ) ;
ssSetSolverIgnoredZcDiagnostic ( rtS , 1 ) ; ssSetTNextTid ( rtS , INT_MIN )
; ssSetTNext ( rtS , rtMinusInf ) ; ssSetSolverNeedsReset ( rtS ) ;
ssSetNumNonsampledZCs ( rtS , 2 ) ; } ssSetChecksumVal ( rtS , 0 ,
1867269284U ) ; ssSetChecksumVal ( rtS , 1 , 3284181192U ) ; ssSetChecksumVal
( rtS , 2 , 2068463625U ) ; ssSetChecksumVal ( rtS , 3 , 2424550291U ) ; {
static const sysRanDType rtAlwaysEnabled = SUBSYS_RAN_BC_ENABLE ; static
RTWExtModeInfo rt_ExtModeInfo ; static const sysRanDType * systemRan [ 8 ] ;
gblRTWExtModeInfo = & rt_ExtModeInfo ; ssSetRTWExtModeInfo ( rtS , &
rt_ExtModeInfo ) ; rteiSetSubSystemActiveVectorAddresses ( & rt_ExtModeInfo ,
systemRan ) ; systemRan [ 0 ] = & rtAlwaysEnabled ; systemRan [ 1 ] = &
rtAlwaysEnabled ; systemRan [ 2 ] = & rtAlwaysEnabled ; systemRan [ 3 ] = &
rtAlwaysEnabled ; systemRan [ 4 ] = & rtAlwaysEnabled ; systemRan [ 5 ] = &
rtAlwaysEnabled ; systemRan [ 6 ] = & rtAlwaysEnabled ; systemRan [ 7 ] = &
rtAlwaysEnabled ; rteiSetModelMappingInfoPtr ( ssGetRTWExtModeInfo ( rtS ) ,
& ssGetModelMappingInfo ( rtS ) ) ; rteiSetChecksumsPtr ( ssGetRTWExtModeInfo
( rtS ) , ssGetChecksums ( rtS ) ) ; rteiSetTPtr ( ssGetRTWExtModeInfo ( rtS
) , ssGetTPtr ( rtS ) ) ; } rtP . Saturation_LowerSat = rtMinusInf ; rtP .
inti_LowerSat = rtMinusInf ; return rtS ; }
#if defined(_MSC_VER)
#pragma optimize( "", on )
#endif
const int_T gblParameterTuningTid = 4 ; void MdlOutputsParameterSampleTime (
int_T tid ) { MdlOutputsTID4 ( tid ) ; }
