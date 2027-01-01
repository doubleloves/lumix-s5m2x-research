
xunknown8 F_2E820(void)

{
  code *pcVar1;
  xunknown4 unaff_w20;
  
  if (((*(uint2 *)*pxRam000000010f954a58 >> 2 & 1) != 0) &&
     (pcVar1 = (code *)func_0x00010f94ed80(), pcVar1 != (code *)0x0)) {
    (*pcVar1)(xRam000000010f954a78,100,xRam000000010f954a60,unaff_w20);
  }
  return 1;
}
