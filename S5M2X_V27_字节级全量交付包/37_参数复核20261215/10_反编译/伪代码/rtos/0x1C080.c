
xunknown8 F_1C080(xunknown4 param_1,uint1 param_2,uint8 param_3,int4 param_4,int4 param_5)

{
  uint8 uVar1;
  uint4 uVar2;
  int4 iVar3;
  code *pcVar4;
  
  uVar2 = (uint4)param_2;
  if ((param_4 == 0 && param_5 == 0) &&
     ((iVar3 = func_0x00010f951fc0(), iVar3 == 1 && param_2 < 2 || ((iVar3 == 0 && ((uVar2 - 2 & 0xff) < 2)))))) {
    if ((*(uint2 *)*pxRam000000010f942258 >> 1 & 1) == 0) {
      return 1;
    }
    pcVar4 = (code *)func_0x00010f94ed80();
    if (pcVar4 == (code *)0x0) {
      return 1;
    }
    (*pcVar4)(xRam000000010f942260,uVar2,iVar3);
    return 1;
  }
  if (0x3fffffff < param_3) {
    uVar1 = param_3 - 0x400000000;
    if (0x3ffffffff < uVar1) {
      if ((*(uint2 *)*pxRam000000010f942258 >> 1 & 1) == 0) {
        return 1;
      }
      pcVar4 = (code *)func_0x00010f94ed80();
      if (pcVar4 == (code *)0x0) {
        return 1;
      }
      (*pcVar4)(xRam000000010f942268,0x400000000,0x7ffffffff,param_1,uVar2,param_3);
      return 1;
    }
    if (param_4 == 0) {
      iVar3 = func_0x00010f93d760(param_1,uVar1 & 0xffffffff80000000,0,(1 - param_5) + uVar2 * 2);
    }
    else {
      if (param_4 != 1) goto code_r0x00010f942168;
      iVar3 = func_0x00010f93d760(param_1,uVar1 & 0xffffffff00000000,1,uVar2 << 1);
    }
    if (iVar3 != 0) {
code_r0x00010f942168:
      if (((*(uint2 *)*pxRam000000010f942258 >> 1 & 1) != 0) &&
         (pcVar4 = (code *)func_0x00010f94ed80(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000010f942270,param_1,uVar2,param_3,param_4,param_5);
      }
      return 1;
    }
  }
  return 0;
}
