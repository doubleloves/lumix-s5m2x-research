
/* WARNING: Control flow encountered bad instruction data */

void F_32BE70(void)

{
  xunknown1 axVar1 [32];
  xunknown1 in_z5 [32];
  xunknown1 in_z6 [32];
  uint2 unaff_h13;
  uint2 unaff_s13;
  uint2 unaff_d13;
  uint2 unaff_d13_00;
  uint2 in_h19;
  uint2 in_s19;
  uint2 in_d19;
  uint2 in_d19_00;
  xunknown1 in_z19 [24];
  xunknown4 in_p1;
  
  MP_INT_ABS((uint4)in_h19 - (uint4)unaff_h13);
  MP_INT_ABS((uint4)in_s19 - (uint4)unaff_s13);
  MP_INT_ABS((uint4)in_d19 - (uint4)unaff_d13);
  MP_INT_ABS((uint4)in_d19_00 - (uint4)unaff_d13_00);
  axVar1._2_2_ = in_s19;
  axVar1._0_2_ = in_h19;
  axVar1._4_2_ = in_d19;
  axVar1._6_2_ = in_d19_00;
  axVar1._8_24_ = in_z19;
  SVE_fnmls(in_z5,in_p1,axVar1,in_z6);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}
