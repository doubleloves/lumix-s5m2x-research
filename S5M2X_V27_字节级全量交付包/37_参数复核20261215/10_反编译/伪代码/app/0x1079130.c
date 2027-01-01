
xunknown8 F_1079130(uint4 param_1,xunknown8 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (xunknown8 *)0x0) {
    if (((*(uint2 *)*pxRam000000011daaf1f8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daaf200);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011daaf210 + (uint8)(param_1 & 0xff) * 0x2000;
      *(xunknown8 *)(iVar1 + 0x870) = *param_2;
      *(uint4 *)(iVar1 + 0x8c0) = (uint4)*(uint2 *)(param_2 + 2);
      *(xunknown8 *)(iVar1 + 0x878) = param_2[1];
      *(uint4 *)(iVar1 + 0x8c8) = (uint4)*(uint2 *)((int8)param_2 + 0x12);
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011daaf1f8 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daaf208);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
