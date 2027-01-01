
/* WARNING: Control flow encountered bad instruction data */

void F_555680(xunknown8 param_1,xunknown8 param_2,int8 param_3)

{
  xunknown1 in_q9 [16];
  xunknown4 in_s29;
  xunknown4 in_s31;
  
  *(xunknown4 *)(param_3 + -0xd0) = in_s31;
  *(xunknown4 *)(param_3 + -0xcc) = in_s29;
  NEON_uabd(in_q9,in_q9,2);
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}
