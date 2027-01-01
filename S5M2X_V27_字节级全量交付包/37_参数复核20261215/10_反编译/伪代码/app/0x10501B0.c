
xunknown8 F_10501B0(uint4 param_1,uint2 *param_2)

{
  int8 iVar1;
  uint2 uVar2;
  uint2 uVar3;
  code *pcVar4;
  
  if (param_2 == (uint2 *)0x0) {
    if (((*(uint2 *)*pxRam000000011da86288 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011da86290);
    }
  }
  else {
    if ((param_1 & 0xff) < 3) {
      uVar2 = param_2[2];
      uVar3 = param_2[3];
      iVar1 = iRam000000011da862a0 + (uint8)(param_1 & 0xff) * 0x1000;
      *(uint4 *)(iVar1 + 0x840) = *param_2 & 0x7fff | (param_2[1] & 0x7fff) << 0x10;
      *(uint4 *)(iVar1 + 0x844) = uVar2 & 0x7fff | (uVar3 & 0x7fff) << 0x10;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011da86288 >> 3 & 1) != 0) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011da86298);
      return 0x2000001;
    }
  }
  return 0x2000001;
}
