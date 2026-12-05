#include <math.h>
#include "full_sys_acc.h"
#include "full_sys_acc_private.h"
#include <stdio.h>
#include "slexec_vm_simstruct_bridge.h"
#include "slexec_vm_zc_functions.h"
#include "slexec_vm_lookup_functions.h"
#include "slsv_diagnostic_codegen_c_api.h"
#include "simtarget/slSimTgtMdlrefSfcnBridge.h"
#include "simstruc.h"
#include "fixedpoint.h"
#define CodeFormat S-Function
#define AccDefine1 Accelerator_S-Function
#include "simtarget/slAccSfcnBridge.h"
#ifndef __RTW_UTFREE__  
extern void * utMalloc ( size_t ) ; extern void utFree ( void * ) ;
#endif
boolean_T full_sys_acc_rt_TDelayUpdateTailOrGrowBuf ( int_T * bufSzPtr ,
int_T * tailPtr , int_T * headPtr , int_T * lastPtr , real_T tMinusDelay ,
real_T * * tBufPtr , real_T * * uBufPtr , real_T * * xBufPtr , boolean_T
isfixedbuf , boolean_T istransportdelay , int_T * maxNewBufSzPtr ) { int_T
testIdx ; int_T tail = * tailPtr ; int_T bufSz = * bufSzPtr ; real_T * tBuf =
* tBufPtr ; real_T * xBuf = ( NULL ) ; int_T numBuffer = 2 ; if (
istransportdelay ) { numBuffer = 3 ; xBuf = * xBufPtr ; } testIdx = ( tail <
( bufSz - 1 ) ) ? ( tail + 1 ) : 0 ; if ( ( tMinusDelay <= tBuf [ testIdx ] )
&& ! isfixedbuf ) { int_T j ; real_T * tempT ; real_T * tempU ; real_T *
tempX = ( NULL ) ; real_T * uBuf = * uBufPtr ; int_T newBufSz = bufSz + 1024
; if ( newBufSz > * maxNewBufSzPtr ) { * maxNewBufSzPtr = newBufSz ; } tempU
= ( real_T * ) utMalloc ( numBuffer * newBufSz * sizeof ( real_T ) ) ; if (
tempU == ( NULL ) ) { return ( false ) ; } tempT = tempU + newBufSz ; if (
istransportdelay ) tempX = tempT + newBufSz ; for ( j = tail ; j < bufSz ; j
++ ) { tempT [ j - tail ] = tBuf [ j ] ; tempU [ j - tail ] = uBuf [ j ] ; if
( istransportdelay ) tempX [ j - tail ] = xBuf [ j ] ; } for ( j = 0 ; j <
tail ; j ++ ) { tempT [ j + bufSz - tail ] = tBuf [ j ] ; tempU [ j + bufSz -
tail ] = uBuf [ j ] ; if ( istransportdelay ) tempX [ j + bufSz - tail ] =
xBuf [ j ] ; } if ( * lastPtr > tail ) { * lastPtr -= tail ; } else { *
lastPtr += ( bufSz - tail ) ; } * tailPtr = 0 ; * headPtr = bufSz ; utFree (
uBuf ) ; * bufSzPtr = newBufSz ; * tBufPtr = tempT ; * uBufPtr = tempU ; if (
istransportdelay ) * xBufPtr = tempX ; } else { * tailPtr = testIdx ; }
return ( true ) ; } real_T full_sys_acc_rt_TDelayInterpolate ( real_T
tMinusDelay , real_T tStart , real_T * tBuf , real_T * uBuf , int_T bufSz ,
int_T * lastIdx , int_T oldestIdx , int_T newIdx , real_T initOutput ,
boolean_T discrete , boolean_T minorStepAndTAtLastMajorOutput ) { int_T i ;
real_T yout , t1 , t2 , u1 , u2 ; if ( ( newIdx == 0 ) && ( oldestIdx == 0 )
&& ( tMinusDelay > tStart ) ) return initOutput ; if ( tMinusDelay <= tStart
) return initOutput ; if ( ( tMinusDelay <= tBuf [ oldestIdx ] ) ) { if (
discrete ) { return ( uBuf [ oldestIdx ] ) ; } else { int_T tempIdx =
oldestIdx + 1 ; if ( oldestIdx == bufSz - 1 ) tempIdx = 0 ; t1 = tBuf [
oldestIdx ] ; t2 = tBuf [ tempIdx ] ; u1 = uBuf [ oldestIdx ] ; u2 = uBuf [
tempIdx ] ; if ( t2 == t1 ) { if ( tMinusDelay >= t2 ) { yout = u2 ; } else {
yout = u1 ; } } else { real_T f1 = ( t2 - tMinusDelay ) / ( t2 - t1 ) ;
real_T f2 = 1.0 - f1 ; yout = f1 * u1 + f2 * u2 ; } return yout ; } } if (
minorStepAndTAtLastMajorOutput ) { if ( newIdx != 0 ) { if ( * lastIdx ==
newIdx ) { ( * lastIdx ) -- ; } newIdx -- ; } else { if ( * lastIdx == newIdx
) { * lastIdx = bufSz - 1 ; } newIdx = bufSz - 1 ; } } i = * lastIdx ; if (
tBuf [ i ] < tMinusDelay ) { while ( tBuf [ i ] < tMinusDelay ) { if ( i ==
newIdx ) break ; i = ( i < ( bufSz - 1 ) ) ? ( i + 1 ) : 0 ; } } else { while
( tBuf [ i ] >= tMinusDelay ) { i = ( i > 0 ) ? i - 1 : ( bufSz - 1 ) ; } i =
( i < ( bufSz - 1 ) ) ? ( i + 1 ) : 0 ; } * lastIdx = i ; if ( discrete ) {
double tempEps = ( DBL_EPSILON ) * 128.0 ; double localEps = tempEps *
muDoubleScalarAbs ( tBuf [ i ] ) ; if ( tempEps > localEps ) { localEps =
tempEps ; } localEps = localEps / 2.0 ; if ( tMinusDelay >= ( tBuf [ i ] -
localEps ) ) { yout = uBuf [ i ] ; } else { if ( i == 0 ) { yout = uBuf [
bufSz - 1 ] ; } else { yout = uBuf [ i - 1 ] ; } } } else { if ( i == 0 ) {
t1 = tBuf [ bufSz - 1 ] ; u1 = uBuf [ bufSz - 1 ] ; } else { t1 = tBuf [ i -
1 ] ; u1 = uBuf [ i - 1 ] ; } t2 = tBuf [ i ] ; u2 = uBuf [ i ] ; if ( t2 ==
t1 ) { if ( tMinusDelay >= t2 ) { yout = u2 ; } else { yout = u1 ; } } else {
real_T f1 = ( t2 - tMinusDelay ) / ( t2 - t1 ) ; real_T f2 = 1.0 - f1 ; yout
= f1 * u1 + f2 * u2 ; } } return ( yout ) ; } real_T look1_binlxpw ( real_T
u0 , const real_T bp0 [ ] , const real_T table [ ] , uint32_T maxIndex ) {
real_T frac ; uint32_T iRght ; uint32_T iLeft ; uint32_T bpIdx ; if ( u0 <=
bp0 [ 0U ] ) { iLeft = 0U ; frac = ( u0 - bp0 [ 0U ] ) / ( bp0 [ 1U ] - bp0 [
0U ] ) ; } else if ( u0 < bp0 [ maxIndex ] ) { bpIdx = maxIndex >> 1U ; iLeft
= 0U ; iRght = maxIndex ; while ( iRght - iLeft > 1U ) { if ( u0 < bp0 [
bpIdx ] ) { iRght = bpIdx ; } else { iLeft = bpIdx ; } bpIdx = ( iRght +
iLeft ) >> 1U ; } frac = ( u0 - bp0 [ iLeft ] ) / ( bp0 [ iLeft + 1U ] - bp0
[ iLeft ] ) ; } else { iLeft = maxIndex - 1U ; frac = ( u0 - bp0 [ maxIndex -
1U ] ) / ( bp0 [ maxIndex ] - bp0 [ maxIndex - 1U ] ) ; } return ( table [
iLeft + 1U ] - table [ iLeft ] ) * frac + table [ iLeft ] ; } void
rt_ssGetBlockPath ( SimStruct * S , int_T sysIdx , int_T blkIdx , char_T * *
path ) { _ssGetBlockPath ( S , sysIdx , blkIdx , path ) ; } void
rt_ssSet_slErrMsg ( SimStruct * S , void * diag ) { if ( !
_ssIsErrorStatusAslErrMsg ( S ) ) { _ssSet_slErrMsg ( S , diag ) ; } else {
_ssDiscardDiagnostic ( S , diag ) ; } } void rt_ssReportDiagnosticAsWarning (
SimStruct * S , void * diag ) { _ssReportDiagnosticAsWarning ( S , diag ) ; }
static void mdlOutputs ( SimStruct * S , int_T tid ) { real_T rtb_B_7_0_0 ;
real_T rtb_B_7_1_0 ; real_T rtb_B_7_2_0 ; boolean_T rtb_B_7_9_0 ; real_T
rtb_B_7_12_0 ; real_T rtb_B_7_15_0 ; real_T rtb_B_7_16_0 ; real_T
rtb_B_7_17_0 ; real_T rtb_B_7_27_0 ; real_T rtb_B_7_33_0 ; boolean_T
rtb_B_7_34_0 ; uint32_T numCycles ; int32_T isHit ; B_full_sys_T * _rtB ;
P_full_sys_T * _rtP ; DW_full_sys_T * _rtDW ; _rtDW = ( ( DW_full_sys_T * )
ssGetRootDWork ( S ) ) ; _rtP = ( ( P_full_sys_T * ) ssGetModelRtp ( S ) ) ;
_rtB = ( ( B_full_sys_T * ) _ssGetModelBlockIO ( S ) ) ; isHit =
ssIsSampleHit ( S , 1 , 0 ) ; if ( isHit != 0 ) { rtb_B_7_0_0 = _rtDW ->
itinit1_PreviousInput ; rtb_B_7_1_0 = _rtP -> P_6 * _rtDW ->
itinit1_PreviousInput ; rtb_B_7_2_0 = 1.000001 * rtb_B_7_1_0 *
0.96711798839458663 / 0.9999 ; } isHit = ssIsSampleHit ( S , 2 , 0 ) ; if (
isHit != 0 ) { _rtB -> B_7_3_0 = _rtP -> P_7 * _rtDW -> Currentfilter_states
; _rtB -> B_7_5_0 = ( _rtB -> B_7_3_0 > full_sys_rtC ( S ) -> B_7_0_0 ) ; }
isHit = ssIsSampleHit ( S , 1 , 0 ) ; if ( isHit != 0 ) { _rtB -> B_7_6_0 =
_rtDW -> itinit_PreviousInput ; } isHit = ssIsSampleHit ( S , 2 , 0 ) ; if (
isHit != 0 ) { if ( _rtDW -> inti_IC_LOADING != 0 ) { _rtDW -> inti_DSTATE =
_rtB -> B_7_6_0 ; if ( _rtDW -> inti_DSTATE >= _rtP -> P_12 ) { _rtDW ->
inti_DSTATE = _rtP -> P_12 ; } else { if ( _rtDW -> inti_DSTATE <= _rtP ->
P_13 ) { _rtDW -> inti_DSTATE = _rtP -> P_13 ; } } } if ( ( _rtB -> B_7_5_0 >
0.0 ) && ( _rtDW -> inti_PrevResetState <= 0 ) ) { _rtDW -> inti_DSTATE =
_rtB -> B_7_6_0 ; if ( _rtDW -> inti_DSTATE >= _rtP -> P_12 ) { _rtDW ->
inti_DSTATE = _rtP -> P_12 ; } else { if ( _rtDW -> inti_DSTATE <= _rtP ->
P_13 ) { _rtDW -> inti_DSTATE = _rtP -> P_13 ; } } } if ( _rtDW ->
inti_DSTATE >= _rtP -> P_12 ) { _rtDW -> inti_DSTATE = _rtP -> P_12 ; } else
{ if ( _rtDW -> inti_DSTATE <= _rtP -> P_13 ) { _rtDW -> inti_DSTATE = _rtP
-> P_13 ; } } _rtB -> B_7_8_0 = _rtP -> P_14 * _rtDW -> inti_DSTATE ; } isHit
= ssIsSampleHit ( S , 1 , 0 ) ; if ( isHit != 0 ) { rtb_B_7_9_0 = ( _rtB ->
B_7_8_0 > rtb_B_7_1_0 ) ; } isHit = ssIsSampleHit ( S , 2 , 0 ) ; if ( isHit
!= 0 ) { if ( _rtB -> B_7_8_0 < _rtB -> B_7_4_0 ) { _rtB -> B_7_11_0 = _rtB
-> B_7_4_0 ; } else { _rtB -> B_7_11_0 = _rtB -> B_7_8_0 ; } } isHit =
ssIsSampleHit ( S , 1 , 0 ) ; if ( isHit != 0 ) { if ( rtb_B_7_9_0 ) {
rtb_B_7_12_0 = rtb_B_7_1_0 ; } else { rtb_B_7_12_0 = _rtB -> B_7_11_0 ; } if
( rtb_B_7_2_0 <= rtb_B_7_12_0 ) { rtb_B_7_12_0 = rtb_B_7_1_0 ; } rtb_B_7_15_0
= - 0.0056188611036152806 * rtb_B_7_0_0 / ( rtb_B_7_0_0 - rtb_B_7_12_0 ) *
rtb_B_7_12_0 ; rtb_B_7_16_0 = - _rtB -> B_7_5_0 * 0.0056188611036152806 *
_rtB -> B_7_3_0 * rtb_B_7_0_0 / ( rtb_B_7_0_0 - rtb_B_7_12_0 ) ; rtb_B_7_17_0
= _rtP -> P_15 * rtb_B_7_0_0 ; if ( ! ( _rtB -> B_7_8_0 > rtb_B_7_17_0 ) ) {
rtb_B_7_1_0 = - rtb_B_7_17_0 * 0.999 * 0.1 * 0.9999 ; if ( _rtB -> B_7_8_0 <
rtb_B_7_1_0 ) { rtb_B_7_17_0 = rtb_B_7_1_0 ; } else { rtb_B_7_17_0 = _rtB ->
B_7_8_0 ; } } } isHit = ssIsSampleHit ( S , 2 , 0 ) ; if ( isHit != 0 ) {
_rtB -> B_7_22_0 = ( _rtB -> B_7_3_0 < full_sys_rtC ( S ) -> B_7_1_0 ) ; }
isHit = ssIsSampleHit ( S , 1 , 0 ) ; if ( isHit != 0 ) { switch ( ( int32_T
) _rtB -> B_7_5_0_c ) { case 1 : rtb_B_7_27_0 = - ( _rtB -> B_7_9_0 * _rtB ->
B_7_22_0 ) * 0.0056188611036152806 * ( _rtB -> B_7_9_0 * _rtB -> B_7_3_0 ) *
( 103.39999999999974 / ( _rtB -> B_7_9_0 * rtb_B_7_17_0 + 10.339999999999975
) ) ; break ; case 2 : rtb_B_7_27_0 = _rtB -> B_7_6_0_k * rtb_B_7_0_0 ;
rtb_B_7_27_0 = - ( _rtB -> B_7_6_0_k * _rtB -> B_7_22_0 ) *
0.0056188611036152806 * ( _rtB -> B_7_6_0_k * _rtB -> B_7_3_0 ) *
rtb_B_7_27_0 / ( _rtB -> B_7_6_0_k * rtb_B_7_17_0 + rtb_B_7_27_0 * 0.1 ) ;
break ; case 3 : rtb_B_7_27_0 = - ( _rtB -> B_7_8_0_c * _rtB -> B_7_22_0 ) *
0.0056188611036152806 * ( _rtB -> B_7_8_0_c * _rtB -> B_7_3_0 ) * (
103.39999999999974 / ( muDoubleScalarAbs ( _rtB -> B_7_8_0_c * rtb_B_7_17_0 )
+ 10.339999999999975 ) ) ; break ; default : rtb_B_7_27_0 = - ( _rtB ->
B_7_7_0 * _rtB -> B_7_22_0 ) * 0.0056188611036152806 * ( _rtB -> B_7_7_0 *
_rtB -> B_7_3_0 ) * ( 103.39999999999974 / ( muDoubleScalarAbs ( _rtB ->
B_7_7_0 * rtb_B_7_17_0 ) + 10.339999999999975 ) ) ; break ; } } isHit =
ssIsSampleHit ( S , 2 , 0 ) ; if ( isHit != 0 ) { _rtB -> B_7_28_0 = _rtDW ->
DiscreteTimeIntegrator_DSTATE ; } isHit = ssIsSampleHit ( S , 1 , 0 ) ; if (
isHit != 0 ) { switch ( ( int32_T ) _rtB -> B_7_10_0 ) { case 1 : rtb_B_7_0_0
= _rtB -> B_7_28_0 ; break ; case 2 : if ( rtb_B_7_12_0 > _rtP -> P_0 ) {
rtb_B_7_17_0 = _rtP -> P_0 ; } else if ( rtb_B_7_12_0 < _rtP -> P_1 ) {
rtb_B_7_17_0 = _rtP -> P_1 ; } else { rtb_B_7_17_0 = rtb_B_7_12_0 ; }
rtb_B_7_0_0 = muDoubleScalarExp ( - 0.61061946902654862 * rtb_B_7_17_0 ) *
6.2981972296320894 ; break ; case 3 : rtb_B_7_0_0 = _rtB -> B_7_28_0 ; break
; default : rtb_B_7_0_0 = _rtB -> B_7_28_0 ; break ; } rtb_B_7_33_0 = ( ( ( (
rtb_B_7_15_0 + rtb_B_7_16_0 ) + rtb_B_7_27_0 ) + rtb_B_7_0_0 ) + - 0.0 *
rtb_B_7_12_0 ) + _rtB -> B_7_1_0 ; rtb_B_7_34_0 = ( rtb_B_7_33_0 > _rtB ->
B_7_2_0 ) ; } isHit = ssIsSampleHit ( S , 2 , 0 ) ; if ( isHit != 0 ) { _rtB
-> B_7_35_0 = _rtDW -> Memory2_PreviousInput ; } isHit = ssIsSampleHit ( S ,
1 , 0 ) ; if ( isHit != 0 ) { if ( rtb_B_7_34_0 ) { _rtB -> B_7_37_0 = _rtB
-> B_7_2_0 ; } else if ( rtb_B_7_33_0 < _rtB -> B_7_35_0 ) { _rtB -> B_7_37_0
= _rtB -> B_7_35_0 ; } else { _rtB -> B_7_37_0 = rtb_B_7_33_0 ; } } isHit =
ssIsSampleHit ( S , 2 , 0 ) ; if ( isHit != 0 ) { ssCallAccelRunBlock ( S , 7
, 38 , SS_CALL_MDL_OUTPUTS ) ; _rtB -> B_7_42_0 = _rtP -> P_29 * _rtB ->
B_7_38_0 [ 18 ] ; _rtB -> B_7_52_0 = ( ( real_T ) ( _rtB -> B_7_42_0 <
full_sys_rtC ( S ) -> B_7_2_0 ) * _rtP -> P_30 - _rtB -> B_7_28_0 ) *
muDoubleScalarAbs ( _rtB -> B_7_42_0 ) * _rtP -> P_31 ; } isHit =
ssIsSampleHit ( S , 1 , 0 ) ; if ( isHit != 0 ) { _rtB -> B_7_53_0 = _rtP ->
P_32 * rtb_B_7_12_0 ; } isHit = ssIsSampleHit ( S , 2 , 0 ) ; if ( isHit != 0
) { _rtB -> B_7_54_0 = _rtP -> P_33 * _rtB -> B_7_42_0 ; _rtB -> B_7_58_0 =
_rtP -> P_34 * _rtB -> B_7_38_0 [ 14 ] ; _rtB -> B_7_59_0 = _rtP -> P_35 *
_rtB -> B_7_38_0 [ 12 ] ; _rtB -> B_7_60_0 = _rtP -> P_36 * _rtB -> B_7_38_0
[ 15 ] ; _rtB -> B_7_61_0 = _rtP -> P_37 * _rtB -> B_7_38_0 [ 13 ] ; _rtB ->
B_7_62_0 = _rtP -> P_38 * _rtB -> B_7_38_0 [ 16 ] ; ssCallAccelRunBlock ( S ,
7 , 63 , SS_CALL_MDL_OUTPUTS ) ; if ( _rtB -> B_7_60_0 > _rtP -> P_39 ) {
rtb_B_7_12_0 = _rtB -> B_7_11_0_b ; } else { rtb_B_7_12_0 = _rtB -> B_7_12_0
; } _rtB -> B_7_65_0 = _rtP -> P_40 * rtb_B_7_12_0 ; } isHit = ssIsSampleHit
( S , 3 , 0 ) ; if ( isHit != 0 ) { rtb_B_7_27_0 = ssGetTaskTime ( S , 3 ) ;
if ( ssGetTNextWasAdjusted ( S , 3 ) != 0 ) { _rtDW -> nextTime =
_ssGetVarNextHitTime ( S , 0 ) ; } if ( _rtDW -> justEnabled != 0 ) { _rtDW
-> justEnabled = 0 ; if ( rtb_B_7_27_0 >= _rtP -> P_44 ) { rtb_B_7_0_0 = (
rtb_B_7_27_0 - _rtP -> P_44 ) / _rtP -> P_42 ; numCycles = ( uint32_T )
muDoubleScalarFloor ( rtb_B_7_0_0 ) ; if ( muDoubleScalarAbs ( ( real_T ) (
numCycles + 1U ) - rtb_B_7_0_0 ) < DBL_EPSILON * rtb_B_7_0_0 ) { numCycles ++
; } _rtDW -> numCompleteCycles = numCycles ; rtb_B_7_0_0 = ( ( real_T )
numCycles * _rtP -> P_42 + _rtP -> P_44 ) + _rtP -> P_43 * _rtP -> P_42 /
100.0 ; if ( rtb_B_7_27_0 < rtb_B_7_0_0 ) { _rtDW -> currentValue = 1 ; _rtDW
-> nextTime = rtb_B_7_0_0 ; } else { _rtDW -> currentValue = 0 ; _rtDW ->
nextTime = ( real_T ) ( numCycles + 1U ) * _rtP -> P_42 + _rtP -> P_44 ; } }
else { _rtDW -> numCompleteCycles = _rtP -> P_44 != 0.0 ? - 1 : 0 ; _rtDW ->
currentValue = 0 ; _rtDW -> nextTime = _rtP -> P_44 ; } } else { if ( _rtDW
-> nextTime <= rtb_B_7_27_0 ) { if ( _rtDW -> currentValue == 1 ) { _rtDW ->
currentValue = 0 ; _rtDW -> nextTime = ( real_T ) ( _rtDW ->
numCompleteCycles + 1LL ) * _rtP -> P_42 + _rtP -> P_44 ; } else { _rtDW ->
numCompleteCycles ++ ; _rtDW -> currentValue = 1 ; _rtDW -> nextTime = ( _rtP
-> P_43 * _rtP -> P_42 * 0.01 + ( real_T ) _rtDW -> numCompleteCycles * _rtP
-> P_42 ) + _rtP -> P_44 ; } } } _ssSetVarNextHitTime ( S , 0 , _rtDW ->
nextTime ) ; if ( _rtDW -> currentValue == 1 ) { _rtB -> B_7_69_0 = _rtP ->
P_41 ; } else { _rtB -> B_7_69_0 = 0.0 ; } } isHit = ssIsSampleHit ( S , 1 ,
0 ) ; if ( isHit != 0 ) { _rtB -> B_7_70_0 = _rtB -> B_7_69_0 ; rtb_B_7_9_0 =
! ( _rtB -> B_7_69_0 != 0.0 ) ; _rtB -> B_7_75_0 = rtb_B_7_9_0 ; _rtB ->
B_7_79_0 = _rtB -> B_7_69_0 ; _rtB -> B_7_83_0 = rtb_B_7_9_0 ; } { real_T * *
uBuffer = ( real_T * * ) & _rtDW -> VariableTimeDelay_PWORK . TUbufferPtrs [
0 ] ; real_T * * tBuffer = ( real_T * * ) & _rtDW -> VariableTimeDelay_PWORK
. TUbufferPtrs [ 1 ] ; real_T simTime = ssGetT ( S ) ; real_T appliedDelay ;
appliedDelay = _rtB -> B_7_65_0 ; if ( appliedDelay > _rtP -> P_45 ) {
appliedDelay = _rtP -> P_45 ; } if ( appliedDelay < 0.0 ) { appliedDelay =
0.0 ; } if ( appliedDelay == 0.0 ) { _rtB -> B_7_90_0 = _rtB -> B_7_69_0 ; }
else { _rtB -> B_7_90_0 = full_sys_acc_rt_TDelayInterpolate ( simTime -
appliedDelay , 0.0 , * tBuffer , * uBuffer , _rtDW -> VariableTimeDelay_IWORK
. CircularBufSize , & _rtDW -> VariableTimeDelay_IWORK . Last , _rtDW ->
VariableTimeDelay_IWORK . Tail , _rtDW -> VariableTimeDelay_IWORK . Head ,
_rtP -> P_46 , 1 , ( boolean_T ) ( ssIsMinorTimeStep ( S ) && (
ssGetTimeOfLastOutput ( S ) == ssGetT ( S ) ) ) ) ; } } rtb_B_7_9_0 = ! (
_rtB -> B_7_90_0 != 0.0 ) ; _rtB -> B_7_92_0 = rtb_B_7_9_0 ; _rtB -> B_7_96_0
= rtb_B_7_9_0 ; isHit = ssIsSampleHit ( S , 2 , 0 ) ; if ( isHit != 0 ) {
_rtB -> B_7_115_0 = _rtP -> P_47 * _rtB -> B_7_38_0 [ 17 ] ;
ssCallAccelRunBlock ( S , 7 , 116 , SS_CALL_MDL_OUTPUTS ) ; } _rtB ->
B_7_120_0 = muDoubleScalarSin ( _rtP -> P_50 * ssGetTaskTime ( S , 0 ) + _rtP
-> P_51 ) * _rtP -> P_48 + _rtP -> P_49 ; _rtB -> B_7_125_0 = look1_binlxpw (
muDoubleScalarRem ( ssGetT ( S ) - _rtB -> B_7_122_0 , _rtB -> B_7_13_0 ) ,
_rtP -> P_53 , _rtP -> P_52 , 2U ) ; isHit = ssIsSampleHit ( S , 1 , 0 ) ; if
( isHit != 0 ) { if ( ssIsMajorTimeStep ( S ) != 0 ) { _rtDW ->
RelationalOperator_Mode = ( _rtB -> B_7_120_0 > _rtB -> B_7_125_0 ) ; } _rtB
-> B_7_127_0 = _rtDW -> RelationalOperator_Mode ; _rtB -> B_7_131_0 = _rtDW
-> RelationalOperator_Mode ; } _rtB -> B_7_135_0 = muDoubleScalarSin ( _rtP
-> P_56 * ssGetTaskTime ( S , 0 ) + _rtP -> P_57 ) * _rtP -> P_54 + _rtP ->
P_55 ; _rtB -> B_7_140_0 = look1_binlxpw ( muDoubleScalarRem ( ssGetT ( S ) -
_rtB -> B_7_137_0 , _rtB -> B_7_14_0 ) , _rtP -> P_59 , _rtP -> P_58 , 2U ) ;
isHit = ssIsSampleHit ( S , 1 , 0 ) ; if ( isHit != 0 ) { if (
ssIsMajorTimeStep ( S ) != 0 ) { _rtDW -> RelationalOperator1_Mode = ( _rtB
-> B_7_135_0 > _rtB -> B_7_140_0 ) ; } _rtB -> B_7_142_0 = _rtDW ->
RelationalOperator1_Mode ; _rtB -> B_7_146_0 = _rtDW ->
RelationalOperator1_Mode ; } UNUSED_PARAMETER ( tid ) ; } static void
mdlOutputsTID4 ( SimStruct * S , int_T tid ) { B_full_sys_T * _rtB ;
P_full_sys_T * _rtP ; _rtP = ( ( P_full_sys_T * ) ssGetModelRtp ( S ) ) ;
_rtB = ( ( B_full_sys_T * ) _ssGetModelBlockIO ( S ) ) ; memcpy ( & _rtB ->
B_7_0_0 [ 0 ] , & _rtP -> P_60 [ 0 ] , 12U * sizeof ( real_T ) ) ; _rtB ->
B_7_1_0 = _rtP -> P_61 ; _rtB -> B_7_2_0 = _rtP -> P_62 ; _rtB -> B_7_3_0_m =
_rtP -> P_63 ; _rtB -> B_7_4_0 = _rtP -> P_64 ; _rtB -> B_7_5_0_c = _rtP ->
P_65 ; _rtB -> B_7_6_0_k = _rtP -> P_66 ; _rtB -> B_7_7_0 = _rtP -> P_67 ;
_rtB -> B_7_8_0_c = _rtP -> P_68 ; _rtB -> B_7_9_0 = _rtP -> P_69 ; _rtB ->
B_7_10_0 = _rtP -> P_70 ; _rtB -> B_7_11_0_b = _rtP -> P_71 ; _rtB ->
B_7_12_0 = _rtP -> P_72 ; _rtB -> B_7_13_0 = _rtP -> P_73 ; _rtB -> B_7_14_0
= _rtP -> P_74 ; UNUSED_PARAMETER ( tid ) ; }
#define MDL_UPDATE
static void mdlUpdate ( SimStruct * S , int_T tid ) { int32_T isHit ;
B_full_sys_T * _rtB ; P_full_sys_T * _rtP ; DW_full_sys_T * _rtDW ; _rtDW = (
( DW_full_sys_T * ) ssGetRootDWork ( S ) ) ; _rtP = ( ( P_full_sys_T * )
ssGetModelRtp ( S ) ) ; _rtB = ( ( B_full_sys_T * ) _ssGetModelBlockIO ( S )
) ; isHit = ssIsSampleHit ( S , 1 , 0 ) ; if ( isHit != 0 ) { _rtDW ->
itinit1_PreviousInput = _rtB -> B_7_3_0_m ; } isHit = ssIsSampleHit ( S , 2 ,
0 ) ; if ( isHit != 0 ) { _rtDW -> Currentfilter_states = ( _rtB -> B_7_42_0
- _rtP -> P_8 [ 1 ] * _rtDW -> Currentfilter_states ) / _rtP -> P_8 [ 0 ] ; }
isHit = ssIsSampleHit ( S , 1 , 0 ) ; if ( isHit != 0 ) { _rtDW ->
itinit_PreviousInput = _rtB -> B_7_53_0 ; } isHit = ssIsSampleHit ( S , 2 , 0
) ; if ( isHit != 0 ) { _rtDW -> inti_IC_LOADING = 0U ; _rtDW -> inti_DSTATE
+= _rtP -> P_11 * _rtB -> B_7_42_0 ; if ( _rtDW -> inti_DSTATE >= _rtP ->
P_12 ) { _rtDW -> inti_DSTATE = _rtP -> P_12 ; } else { if ( _rtDW ->
inti_DSTATE <= _rtP -> P_13 ) { _rtDW -> inti_DSTATE = _rtP -> P_13 ; } } if
( _rtB -> B_7_5_0 > 0.0 ) { _rtDW -> inti_PrevResetState = 1 ; } else if (
_rtB -> B_7_5_0 < 0.0 ) { _rtDW -> inti_PrevResetState = - 1 ; } else if (
_rtB -> B_7_5_0 == 0.0 ) { _rtDW -> inti_PrevResetState = 0 ; } else { _rtDW
-> inti_PrevResetState = 2 ; } _rtDW -> DiscreteTimeIntegrator_DSTATE += _rtP
-> P_16 * _rtB -> B_7_52_0 ; _rtDW -> Memory2_PreviousInput = _rtB ->
B_7_54_0 ; ssCallAccelRunBlock ( S , 7 , 38 , SS_CALL_MDL_UPDATE ) ; } {
real_T * * uBuffer = ( real_T * * ) & _rtDW -> VariableTimeDelay_PWORK .
TUbufferPtrs [ 0 ] ; real_T * * tBuffer = ( real_T * * ) & _rtDW ->
VariableTimeDelay_PWORK . TUbufferPtrs [ 1 ] ; real_T * * xBuffer = ( NULL )
; real_T simTime = ssGetT ( S ) ; _rtDW -> VariableTimeDelay_IWORK . Head = (
( _rtDW -> VariableTimeDelay_IWORK . Head < ( _rtDW ->
VariableTimeDelay_IWORK . CircularBufSize - 1 ) ) ? ( _rtDW ->
VariableTimeDelay_IWORK . Head + 1 ) : 0 ) ; if ( _rtDW ->
VariableTimeDelay_IWORK . Head == _rtDW -> VariableTimeDelay_IWORK . Tail ) {
if ( ! full_sys_acc_rt_TDelayUpdateTailOrGrowBuf ( & _rtDW ->
VariableTimeDelay_IWORK . CircularBufSize , & _rtDW ->
VariableTimeDelay_IWORK . Tail , & _rtDW -> VariableTimeDelay_IWORK . Head ,
& _rtDW -> VariableTimeDelay_IWORK . Last , simTime - _rtP -> P_45 , tBuffer
, uBuffer , xBuffer , ( boolean_T ) 0 , ( boolean_T ) 0 , & _rtDW ->
VariableTimeDelay_IWORK . MaxNewBufSize ) ) { ssSetErrorStatus ( S ,
"vtdelay memory allocation error" ) ; return ; } } ( * tBuffer ) [ _rtDW ->
VariableTimeDelay_IWORK . Head ] = simTime ; ( * uBuffer ) [ _rtDW ->
VariableTimeDelay_IWORK . Head ] = _rtB -> B_7_69_0 ; } UNUSED_PARAMETER (
tid ) ; }
#define MDL_UPDATE
static void mdlUpdateTID4 ( SimStruct * S , int_T tid ) { UNUSED_PARAMETER (
tid ) ; }
#define MDL_ZERO_CROSSINGS
static void mdlZeroCrossings ( SimStruct * S ) { B_full_sys_T * _rtB ;
ZCV_full_sys_T * _rtZCSV ; _rtZCSV = ( ( ZCV_full_sys_T * )
ssGetSolverZcSignalVector ( S ) ) ; _rtB = ( ( B_full_sys_T * )
_ssGetModelBlockIO ( S ) ) ; _rtZCSV -> RelationalOperator_RelopInput_ZC =
_rtB -> B_7_120_0 - _rtB -> B_7_125_0 ; _rtZCSV ->
RelationalOperator1_RelopInput_ZC = _rtB -> B_7_135_0 - _rtB -> B_7_140_0 ; }
static void mdlInitializeSizes ( SimStruct * S ) { ssSetChecksumVal ( S , 0 ,
2879445069U ) ; ssSetChecksumVal ( S , 1 , 857443449U ) ; ssSetChecksumVal (
S , 2 , 3257173564U ) ; ssSetChecksumVal ( S , 3 , 3616694622U ) ; { mxArray
* slVerStructMat = NULL ; mxArray * slStrMat = mxCreateString ( "simulink" )
; char slVerChar [ 10 ] ; int status = mexCallMATLAB ( 1 , & slVerStructMat ,
1 , & slStrMat , "ver" ) ; if ( status == 0 ) { mxArray * slVerMat =
mxGetField ( slVerStructMat , 0 , "Version" ) ; if ( slVerMat == NULL ) {
status = 1 ; } else { status = mxGetString ( slVerMat , slVerChar , 10 ) ; }
} mxDestroyArray ( slStrMat ) ; mxDestroyArray ( slVerStructMat ) ; if ( (
status == 1 ) || ( strcmp ( slVerChar , "10.1" ) != 0 ) ) { return ; } }
ssSetOptions ( S , SS_OPTION_EXCEPTION_FREE_CODE ) ; if ( ssGetSizeofDWork (
S ) != sizeof ( DW_full_sys_T ) ) { ssSetErrorStatus ( S ,
"Unexpected error: Internal DWork sizes do "
"not match for accelerator mex file." ) ; } if ( ssGetSizeofGlobalBlockIO ( S
) != sizeof ( B_full_sys_T ) ) { ssSetErrorStatus ( S ,
"Unexpected error: Internal BlockIO sizes do "
"not match for accelerator mex file." ) ; } { int ssSizeofParams ;
ssGetSizeofParams ( S , & ssSizeofParams ) ; if ( ssSizeofParams != sizeof (
P_full_sys_T ) ) { static char msg [ 256 ] ; sprintf ( msg ,
"Unexpected error: Internal Parameters sizes do "
"not match for accelerator mex file." ) ; } } _ssSetModelRtp ( S , ( real_T *
) & full_sys_rtDefaultP ) ; _ssSetConstBlockIO ( S , & full_sys_rtInvariant )
; rt_InitInfAndNaN ( sizeof ( real_T ) ) ; ( ( P_full_sys_T * ) ssGetModelRtp
( S ) ) -> P_1 = rtMinusInf ; ( ( P_full_sys_T * ) ssGetModelRtp ( S ) ) ->
P_13 = rtMinusInf ; } static void mdlInitializeSampleTimes ( SimStruct * S )
{ slAccRegPrmChangeFcn ( S , mdlOutputsTID4 ) ; } static void mdlTerminate (
SimStruct * S ) { }
#include "simulink.c"
