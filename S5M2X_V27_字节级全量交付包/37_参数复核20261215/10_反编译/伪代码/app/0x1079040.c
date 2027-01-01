
xunknown8 F_1079040(uint4 param_1,xunknown8 *param_2)

{
  int8 iVar1;
  code *pcVar2;
  
  if (param_2 == (xunknown8 *)0x0) {
    if (((*(uint2 *)*pxRam000000011daaf108 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daaf110);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011daaf120 + (uint8)(param_1 & 0xff) * 0x2000;
      *(xunknown8 *)(iVar1 + 0x860) = *param_2;
      *(xunknown8 *)(iVar1 + 0x868) = param_2[1];
      *(uint4 *)(iVar1 + 0x8b8) = *(uint4 *)(iVar1 + 0x8b8) & 0xffffccff;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011daaf108 >> 3 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daaf118);
      return 0xb000001;
    }
  }
  return 0xb000001;
}
