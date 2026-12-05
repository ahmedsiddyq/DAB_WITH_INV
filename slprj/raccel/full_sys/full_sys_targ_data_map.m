  function targMap = targDataMap(),

  ;%***********************
  ;% Create Parameter Map *
  ;%***********************
      
    nTotData      = 0; %add to this count as we go
    nTotSects     = 1;
    sectIdxOffset = 0;
    
    ;%
    ;% Define dummy sections & preallocate arrays
    ;%
    dumSection.nData = -1;  
    dumSection.data  = [];
    
    dumData.logicalSrcIdx = -1;
    dumData.dtTransOffset = -1;
    
    ;%
    ;% Init/prealloc paramMap
    ;%
    paramMap.nSections           = nTotSects;
    paramMap.sectIdxOffset       = sectIdxOffset;
      paramMap.sections(nTotSects) = dumSection; %prealloc
    paramMap.nTotData            = -1;
    
    ;%
    ;% Auto data (rtP)
    ;%
      section.nData     = 67;
      section.data(67)  = dumData; %prealloc
      
	  ;% rtP.Battery2_BatType
	  section.data(1).logicalSrcIdx = 0;
	  section.data(1).dtTransOffset = 0;
	
	  ;% rtP.RepeatingSequence_rep_seq_y
	  section.data(2).logicalSrcIdx = 1;
	  section.data(2).dtTransOffset = 1;
	
	  ;% rtP.RepeatingSequence1_rep_seq_y
	  section.data(3).logicalSrcIdx = 2;
	  section.data(3).dtTransOffset = 4;
	
	  ;% rtP.Saturation_UpperSat
	  section.data(4).logicalSrcIdx = 3;
	  section.data(4).dtTransOffset = 7;
	
	  ;% rtP.Saturation_LowerSat
	  section.data(5).logicalSrcIdx = 4;
	  section.data(5).dtTransOffset = 8;
	
	  ;% rtP.Constant_Value
	  section.data(6).logicalSrcIdx = 5;
	  section.data(6).dtTransOffset = 9;
	
	  ;% rtP.Constant_Value_lr2ifdmtg1
	  section.data(7).logicalSrcIdx = 6;
	  section.data(7).dtTransOffset = 10;
	
	  ;% rtP.Constant_Value_hk5l1gxrlr
	  section.data(8).logicalSrcIdx = 7;
	  section.data(8).dtTransOffset = 11;
	
	  ;% rtP.itinit1_InitialCondition
	  section.data(9).logicalSrcIdx = 8;
	  section.data(9).dtTransOffset = 12;
	
	  ;% rtP.R2_Gain
	  section.data(10).logicalSrcIdx = 9;
	  section.data(10).dtTransOffset = 13;
	
	  ;% rtP.Currentfilter_NumCoef
	  section.data(11).logicalSrcIdx = 10;
	  section.data(11).dtTransOffset = 14;
	
	  ;% rtP.Currentfilter_DenCoef
	  section.data(12).logicalSrcIdx = 11;
	  section.data(12).dtTransOffset = 15;
	
	  ;% rtP.Currentfilter_InitialStates
	  section.data(13).logicalSrcIdx = 12;
	  section.data(13).dtTransOffset = 17;
	
	  ;% rtP.itinit_InitialCondition
	  section.data(14).logicalSrcIdx = 13;
	  section.data(14).dtTransOffset = 18;
	
	  ;% rtP.inti_gainval
	  section.data(15).logicalSrcIdx = 14;
	  section.data(15).dtTransOffset = 19;
	
	  ;% rtP.inti_UpperSat
	  section.data(16).logicalSrcIdx = 15;
	  section.data(16).dtTransOffset = 20;
	
	  ;% rtP.inti_LowerSat
	  section.data(17).logicalSrcIdx = 16;
	  section.data(17).dtTransOffset = 21;
	
	  ;% rtP.Gain_Gain
	  section.data(18).logicalSrcIdx = 17;
	  section.data(18).dtTransOffset = 22;
	
	  ;% rtP.R3_Gain
	  section.data(19).logicalSrcIdx = 18;
	  section.data(19).dtTransOffset = 23;
	
	  ;% rtP.DiscreteTimeIntegrator_gainval
	  section.data(20).logicalSrcIdx = 19;
	  section.data(20).dtTransOffset = 24;
	
	  ;% rtP.DiscreteTimeIntegrator_IC
	  section.data(21).logicalSrcIdx = 20;
	  section.data(21).dtTransOffset = 25;
	
	  ;% rtP.Memory2_InitialCondition
	  section.data(22).logicalSrcIdx = 21;
	  section.data(22).dtTransOffset = 26;
	
	  ;% rtP.StateSpace_AS_param
	  section.data(23).logicalSrcIdx = 22;
	  section.data(23).dtTransOffset = 27;
	
	  ;% rtP.StateSpace_BS_param
	  section.data(24).logicalSrcIdx = 23;
	  section.data(24).dtTransOffset = 63;
	
	  ;% rtP.StateSpace_CS_param
	  section.data(25).logicalSrcIdx = 24;
	  section.data(25).dtTransOffset = 141;
	
	  ;% rtP.StateSpace_DS_param
	  section.data(26).logicalSrcIdx = 25;
	  section.data(26).dtTransOffset = 255;
	
	  ;% rtP.StateSpace_X0_param
	  section.data(27).logicalSrcIdx = 26;
	  section.data(27).dtTransOffset = 502;
	
	  ;% rtP.donotdeletethisgain_Gain
	  section.data(28).logicalSrcIdx = 27;
	  section.data(28).dtTransOffset = 508;
	
	  ;% rtP.Gain4_Gain
	  section.data(29).logicalSrcIdx = 28;
	  section.data(29).dtTransOffset = 509;
	
	  ;% rtP.Gain1_Gain
	  section.data(30).logicalSrcIdx = 29;
	  section.data(30).dtTransOffset = 510;
	
	  ;% rtP.Gain2_Gain
	  section.data(31).logicalSrcIdx = 30;
	  section.data(31).dtTransOffset = 511;
	
	  ;% rtP.R1_Gain
	  section.data(32).logicalSrcIdx = 31;
	  section.data(32).dtTransOffset = 512;
	
	  ;% rtP.PulseGenerator_Amp
	  section.data(33).logicalSrcIdx = 32;
	  section.data(33).dtTransOffset = 513;
	
	  ;% rtP.PulseGenerator_Period
	  section.data(34).logicalSrcIdx = 33;
	  section.data(34).dtTransOffset = 514;
	
	  ;% rtP.PulseGenerator_Duty
	  section.data(35).logicalSrcIdx = 34;
	  section.data(35).dtTransOffset = 515;
	
	  ;% rtP.PulseGenerator_PhaseDelay
	  section.data(36).logicalSrcIdx = 35;
	  section.data(36).dtTransOffset = 516;
	
	  ;% rtP.VariableTimeDelay_MaxDelay
	  section.data(37).logicalSrcIdx = 36;
	  section.data(37).dtTransOffset = 517;
	
	  ;% rtP.VariableTimeDelay_InitOutput
	  section.data(38).logicalSrcIdx = 37;
	  section.data(38).dtTransOffset = 518;
	
	  ;% rtP.donotdeletethisgain_Gain_fg4io11mnq
	  section.data(39).logicalSrcIdx = 38;
	  section.data(39).dtTransOffset = 519;
	
	  ;% rtP.SineWave_Amp
	  section.data(40).logicalSrcIdx = 39;
	  section.data(40).dtTransOffset = 520;
	
	  ;% rtP.SineWave_Bias
	  section.data(41).logicalSrcIdx = 40;
	  section.data(41).dtTransOffset = 521;
	
	  ;% rtP.SineWave_Freq
	  section.data(42).logicalSrcIdx = 41;
	  section.data(42).dtTransOffset = 522;
	
	  ;% rtP.SineWave_Phase
	  section.data(43).logicalSrcIdx = 42;
	  section.data(43).dtTransOffset = 523;
	
	  ;% rtP.LookUpTable1_bp01Data
	  section.data(44).logicalSrcIdx = 43;
	  section.data(44).dtTransOffset = 524;
	
	  ;% rtP.donotdeletethisgain_Gain_kxf3va355p
	  section.data(45).logicalSrcIdx = 44;
	  section.data(45).dtTransOffset = 527;
	
	  ;% rtP.donotdeletethisgain_Gain_l3rtocophr
	  section.data(46).logicalSrcIdx = 45;
	  section.data(46).dtTransOffset = 528;
	
	  ;% rtP.donotdeletethisgain_Gain_nx3bdh4cen
	  section.data(47).logicalSrcIdx = 46;
	  section.data(47).dtTransOffset = 529;
	
	  ;% rtP.donotdeletethisgain_Gain_bjr1sf4d2g
	  section.data(48).logicalSrcIdx = 47;
	  section.data(48).dtTransOffset = 530;
	
	  ;% rtP.donotdeletethisgain_Gain_efauxqft4s
	  section.data(49).logicalSrcIdx = 48;
	  section.data(49).dtTransOffset = 531;
	
	  ;% rtP.SineWave1_Amp
	  section.data(50).logicalSrcIdx = 49;
	  section.data(50).dtTransOffset = 532;
	
	  ;% rtP.SineWave1_Bias
	  section.data(51).logicalSrcIdx = 50;
	  section.data(51).dtTransOffset = 533;
	
	  ;% rtP.SineWave1_Freq
	  section.data(52).logicalSrcIdx = 51;
	  section.data(52).dtTransOffset = 534;
	
	  ;% rtP.SineWave1_Phase
	  section.data(53).logicalSrcIdx = 52;
	  section.data(53).dtTransOffset = 535;
	
	  ;% rtP.LookUpTable1_bp01Data_lwonzggafw
	  section.data(54).logicalSrcIdx = 53;
	  section.data(54).dtTransOffset = 536;
	
	  ;% rtP.SwitchCurrents_Value
	  section.data(55).logicalSrcIdx = 54;
	  section.data(55).dtTransOffset = 539;
	
	  ;% rtP.Constant_Value_dojkfbmc2g
	  section.data(56).logicalSrcIdx = 55;
	  section.data(56).dtTransOffset = 551;
	
	  ;% rtP.Constant1_Value
	  section.data(57).logicalSrcIdx = 56;
	  section.data(57).dtTransOffset = 552;
	
	  ;% rtP.Constant12_Value
	  section.data(58).logicalSrcIdx = 57;
	  section.data(58).dtTransOffset = 553;
	
	  ;% rtP.Constant9_Value
	  section.data(59).logicalSrcIdx = 58;
	  section.data(59).dtTransOffset = 554;
	
	  ;% rtP.Constant1_Value_i2yuqnswll
	  section.data(60).logicalSrcIdx = 59;
	  section.data(60).dtTransOffset = 555;
	
	  ;% rtP.Constant2_Value
	  section.data(61).logicalSrcIdx = 60;
	  section.data(61).dtTransOffset = 556;
	
	  ;% rtP.Constant3_Value
	  section.data(62).logicalSrcIdx = 61;
	  section.data(62).dtTransOffset = 557;
	
	  ;% rtP.Constant4_Value
	  section.data(63).logicalSrcIdx = 62;
	  section.data(63).dtTransOffset = 558;
	
	  ;% rtP.Constant_Value_j0j5kt5zqt
	  section.data(64).logicalSrcIdx = 63;
	  section.data(64).dtTransOffset = 559;
	
	  ;% rtP.Gain_Gain_legxhnnfof
	  section.data(65).logicalSrcIdx = 64;
	  section.data(65).dtTransOffset = 560;
	
	  ;% rtP.Constant_Value_feerddwv2v
	  section.data(66).logicalSrcIdx = 65;
	  section.data(66).dtTransOffset = 561;
	
	  ;% rtP.Constant_Value_btsdtqrts3
	  section.data(67).logicalSrcIdx = 66;
	  section.data(67).dtTransOffset = 562;
	
      nTotData = nTotData + section.nData;
      paramMap.sections(1) = section;
      clear section
      
    
      ;%
      ;% Non-auto Data (parameter)
      ;%
    

    ;%
    ;% Add final counts to struct.
    ;%
    paramMap.nTotData = nTotData;
    


  ;%**************************
  ;% Create Block Output Map *
  ;%**************************
      
    nTotData      = 0; %add to this count as we go
    nTotSects     = 1;
    sectIdxOffset = 0;
    
    ;%
    ;% Define dummy sections & preallocate arrays
    ;%
    dumSection.nData = -1;  
    dumSection.data  = [];
    
    dumData.logicalSrcIdx = -1;
    dumData.dtTransOffset = -1;
    
    ;%
    ;% Init/prealloc sigMap
    ;%
    sigMap.nSections           = nTotSects;
    sigMap.sectIdxOffset       = sectIdxOffset;
      sigMap.sections(nTotSects) = dumSection; %prealloc
    sigMap.nTotData            = -1;
    
    ;%
    ;% Auto data (rtB)
    ;%
      section.nData     = 38;
      section.data(38)  = dumData; %prealloc
      
	  ;% rtB.li3sjxy4us
	  section.data(1).logicalSrcIdx = 0;
	  section.data(1).dtTransOffset = 0;
	
	  ;% rtB.k5nbgdao23
	  section.data(2).logicalSrcIdx = 1;
	  section.data(2).dtTransOffset = 1;
	
	  ;% rtB.jm0fepi5hy
	  section.data(3).logicalSrcIdx = 2;
	  section.data(3).dtTransOffset = 2;
	
	  ;% rtB.jv5ez2v0jg
	  section.data(4).logicalSrcIdx = 3;
	  section.data(4).dtTransOffset = 3;
	
	  ;% rtB.jopvyc0gv2
	  section.data(5).logicalSrcIdx = 4;
	  section.data(5).dtTransOffset = 4;
	
	  ;% rtB.gjfne5j4k4
	  section.data(6).logicalSrcIdx = 5;
	  section.data(6).dtTransOffset = 5;
	
	  ;% rtB.a554efmfhn
	  section.data(7).logicalSrcIdx = 6;
	  section.data(7).dtTransOffset = 6;
	
	  ;% rtB.ej0kjicomg
	  section.data(8).logicalSrcIdx = 7;
	  section.data(8).dtTransOffset = 7;
	
	  ;% rtB.ak32cdspnf
	  section.data(9).logicalSrcIdx = 8;
	  section.data(9).dtTransOffset = 8;
	
	  ;% rtB.pzbu3qld2d
	  section.data(10).logicalSrcIdx = 9;
	  section.data(10).dtTransOffset = 9;
	
	  ;% rtB.epaqtk3cja
	  section.data(11).logicalSrcIdx = 10;
	  section.data(11).dtTransOffset = 28;
	
	  ;% rtB.jpckkkfzax
	  section.data(12).logicalSrcIdx = 11;
	  section.data(12).dtTransOffset = 40;
	
	  ;% rtB.bhdace0fwy
	  section.data(13).logicalSrcIdx = 12;
	  section.data(13).dtTransOffset = 41;
	
	  ;% rtB.lrowvh1vz5
	  section.data(14).logicalSrcIdx = 13;
	  section.data(14).dtTransOffset = 42;
	
	  ;% rtB.jvdkfyqgfr
	  section.data(15).logicalSrcIdx = 14;
	  section.data(15).dtTransOffset = 43;
	
	  ;% rtB.ivdydyjay5
	  section.data(16).logicalSrcIdx = 15;
	  section.data(16).dtTransOffset = 44;
	
	  ;% rtB.jtceafxzhe
	  section.data(17).logicalSrcIdx = 16;
	  section.data(17).dtTransOffset = 45;
	
	  ;% rtB.ff14xrgbyc
	  section.data(18).logicalSrcIdx = 17;
	  section.data(18).dtTransOffset = 46;
	
	  ;% rtB.a3yghnp13h
	  section.data(19).logicalSrcIdx = 18;
	  section.data(19).dtTransOffset = 47;
	
	  ;% rtB.l2xc1zs2cs
	  section.data(20).logicalSrcIdx = 19;
	  section.data(20).dtTransOffset = 48;
	
	  ;% rtB.a3u11f1k3e
	  section.data(21).logicalSrcIdx = 20;
	  section.data(21).dtTransOffset = 49;
	
	  ;% rtB.lmwx5pbjmm
	  section.data(22).logicalSrcIdx = 21;
	  section.data(22).dtTransOffset = 50;
	
	  ;% rtB.gx50s4441o
	  section.data(23).logicalSrcIdx = 22;
	  section.data(23).dtTransOffset = 51;
	
	  ;% rtB.kiv3pkk1kn
	  section.data(24).logicalSrcIdx = 23;
	  section.data(24).dtTransOffset = 52;
	
	  ;% rtB.ckh3c5i4lj
	  section.data(25).logicalSrcIdx = 24;
	  section.data(25).dtTransOffset = 53;
	
	  ;% rtB.afgvqcd1sf
	  section.data(26).logicalSrcIdx = 25;
	  section.data(26).dtTransOffset = 54;
	
	  ;% rtB.lklzs2hass
	  section.data(27).logicalSrcIdx = 26;
	  section.data(27).dtTransOffset = 55;
	
	  ;% rtB.p1mco2igwb
	  section.data(28).logicalSrcIdx = 27;
	  section.data(28).dtTransOffset = 56;
	
	  ;% rtB.cnj0q32jqr
	  section.data(29).logicalSrcIdx = 28;
	  section.data(29).dtTransOffset = 57;
	
	  ;% rtB.in0hdnitgm
	  section.data(30).logicalSrcIdx = 29;
	  section.data(30).dtTransOffset = 58;
	
	  ;% rtB.cte4udvwnz
	  section.data(31).logicalSrcIdx = 30;
	  section.data(31).dtTransOffset = 59;
	
	  ;% rtB.cwlkyq0h1t
	  section.data(32).logicalSrcIdx = 31;
	  section.data(32).dtTransOffset = 60;
	
	  ;% rtB.ngerahvzgz
	  section.data(33).logicalSrcIdx = 32;
	  section.data(33).dtTransOffset = 61;
	
	  ;% rtB.ovc5h2apbk
	  section.data(34).logicalSrcIdx = 33;
	  section.data(34).dtTransOffset = 62;
	
	  ;% rtB.nb1iuvxsan
	  section.data(35).logicalSrcIdx = 34;
	  section.data(35).dtTransOffset = 63;
	
	  ;% rtB.ibcg32icm5
	  section.data(36).logicalSrcIdx = 35;
	  section.data(36).dtTransOffset = 64;
	
	  ;% rtB.gqwjymnck4
	  section.data(37).logicalSrcIdx = 36;
	  section.data(37).dtTransOffset = 65;
	
	  ;% rtB.fhzakorsbe
	  section.data(38).logicalSrcIdx = 37;
	  section.data(38).dtTransOffset = 66;
	
      nTotData = nTotData + section.nData;
      sigMap.sections(1) = section;
      clear section
      
    
      ;%
      ;% Non-auto Data (signal)
      ;%
    

    ;%
    ;% Add final counts to struct.
    ;%
    sigMap.nTotData = nTotData;
    


  ;%*******************
  ;% Create DWork Map *
  ;%*******************
      
    nTotData      = 0; %add to this count as we go
    nTotSects     = 9;
    sectIdxOffset = 1;
    
    ;%
    ;% Define dummy sections & preallocate arrays
    ;%
    dumSection.nData = -1;  
    dumSection.data  = [];
    
    dumData.logicalSrcIdx = -1;
    dumData.dtTransOffset = -1;
    
    ;%
    ;% Init/prealloc dworkMap
    ;%
    dworkMap.nSections           = nTotSects;
    dworkMap.sectIdxOffset       = sectIdxOffset;
      dworkMap.sections(nTotSects) = dumSection; %prealloc
    dworkMap.nTotData            = -1;
    
    ;%
    ;% Auto data (rtDW)
    ;%
      section.nData     = 8;
      section.data(8)  = dumData; %prealloc
      
	  ;% rtDW.en0plv4k2c
	  section.data(1).logicalSrcIdx = 0;
	  section.data(1).dtTransOffset = 0;
	
	  ;% rtDW.fkjvoa3cjk
	  section.data(2).logicalSrcIdx = 1;
	  section.data(2).dtTransOffset = 1;
	
	  ;% rtDW.lkl5kb0aas
	  section.data(3).logicalSrcIdx = 2;
	  section.data(3).dtTransOffset = 2;
	
	  ;% rtDW.lc3ksudrjg
	  section.data(4).logicalSrcIdx = 3;
	  section.data(4).dtTransOffset = 3;
	
	  ;% rtDW.eha0ncbp1n
	  section.data(5).logicalSrcIdx = 4;
	  section.data(5).dtTransOffset = 9;
	
	  ;% rtDW.c5ajlc0mfe
	  section.data(6).logicalSrcIdx = 5;
	  section.data(6).dtTransOffset = 10;
	
	  ;% rtDW.lk0mznfi2g
	  section.data(7).logicalSrcIdx = 6;
	  section.data(7).dtTransOffset = 11;
	
	  ;% rtDW.mlafn5tdws
	  section.data(8).logicalSrcIdx = 7;
	  section.data(8).dtTransOffset = 12;
	
      nTotData = nTotData + section.nData;
      dworkMap.sections(1) = section;
      clear section
      
      section.nData     = 1;
      section.data(1)  = dumData; %prealloc
      
	  ;% rtDW.ld1h5zmwhf
	  section.data(1).logicalSrcIdx = 8;
	  section.data(1).dtTransOffset = 0;
	
      nTotData = nTotData + section.nData;
      dworkMap.sections(2) = section;
      clear section
      
      section.nData     = 1;
      section.data(1)  = dumData; %prealloc
      
	  ;% rtDW.hgk5bsgydi.modelTStart
	  section.data(1).logicalSrcIdx = 9;
	  section.data(1).dtTransOffset = 0;
	
      nTotData = nTotData + section.nData;
      dworkMap.sections(3) = section;
      clear section
      
      section.nData     = 4;
      section.data(4)  = dumData; %prealloc
      
	  ;% rtDW.acravwmzrm.AS
	  section.data(1).logicalSrcIdx = 10;
	  section.data(1).dtTransOffset = 0;
	
	  ;% rtDW.md5dd0ek23.TUbufferPtrs
	  section.data(2).logicalSrcIdx = 11;
	  section.data(2).dtTransOffset = 1;
	
	  ;% rtDW.kfu3roezn1.LoggedData
	  section.data(3).logicalSrcIdx = 12;
	  section.data(3).dtTransOffset = 3;
	
	  ;% rtDW.i5pyrxx1ol.LoggedData
	  section.data(4).logicalSrcIdx = 13;
	  section.data(4).dtTransOffset = 4;
	
      nTotData = nTotData + section.nData;
      dworkMap.sections(4) = section;
      clear section
      
      section.nData     = 2;
      section.data(2)  = dumData; %prealloc
      
	  ;% rtDW.hrhrz5nx05
	  section.data(1).logicalSrcIdx = 14;
	  section.data(1).dtTransOffset = 0;
	
	  ;% rtDW.hfz4qdsjaw
	  section.data(2).logicalSrcIdx = 15;
	  section.data(2).dtTransOffset = 1;
	
      nTotData = nTotData + section.nData;
      dworkMap.sections(5) = section;
      clear section
      
      section.nData     = 2;
      section.data(2)  = dumData; %prealloc
      
	  ;% rtDW.jvaf50dxpe
	  section.data(1).logicalSrcIdx = 16;
	  section.data(1).dtTransOffset = 0;
	
	  ;% rtDW.oa20ztgur3.Tail
	  section.data(2).logicalSrcIdx = 17;
	  section.data(2).dtTransOffset = 11;
	
      nTotData = nTotData + section.nData;
      dworkMap.sections(6) = section;
      clear section
      
      section.nData     = 1;
      section.data(1)  = dumData; %prealloc
      
	  ;% rtDW.nnrtmdoux2
	  section.data(1).logicalSrcIdx = 18;
	  section.data(1).dtTransOffset = 0;
	
      nTotData = nTotData + section.nData;
      dworkMap.sections(7) = section;
      clear section
      
      section.nData     = 1;
      section.data(1)  = dumData; %prealloc
      
	  ;% rtDW.pynvh21dnt
	  section.data(1).logicalSrcIdx = 19;
	  section.data(1).dtTransOffset = 0;
	
      nTotData = nTotData + section.nData;
      dworkMap.sections(8) = section;
      clear section
      
      section.nData     = 2;
      section.data(2)  = dumData; %prealloc
      
	  ;% rtDW.ke5ctgsdl2
	  section.data(1).logicalSrcIdx = 20;
	  section.data(1).dtTransOffset = 0;
	
	  ;% rtDW.fg2k1klecc
	  section.data(2).logicalSrcIdx = 21;
	  section.data(2).dtTransOffset = 1;
	
      nTotData = nTotData + section.nData;
      dworkMap.sections(9) = section;
      clear section
      
    
      ;%
      ;% Non-auto Data (dwork)
      ;%
    

    ;%
    ;% Add final counts to struct.
    ;%
    dworkMap.nTotData = nTotData;
    


  ;%
  ;% Add individual maps to base struct.
  ;%

  targMap.paramMap  = paramMap;    
  targMap.signalMap = sigMap;
  targMap.dworkMap  = dworkMap;
  
  ;%
  ;% Add checksums to base struct.
  ;%


  targMap.checksum0 = 1867269284;
  targMap.checksum1 = 3284181192;
  targMap.checksum2 = 2068463625;
  targMap.checksum3 = 2424550291;

