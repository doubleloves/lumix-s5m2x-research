
xunknown8 F_10AF6B0(uint4 param_1,uint1 *param_2)

{
  int8 iVar1;
  xunknown4 xVar2;
  xunknown4 xVar3;
  xunknown4 xVar4;
  code *pcVar5;
  
  if (param_2 == (uint1 *)0x0) {
    if (((*(uint2 *)*pxRam000000011dae5798 >> 3 & 1) != 0) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011dae57a0);
    }
  }
  else {
    if ((param_1 & 0xff) < 2) {
      iVar1 = iRam000000011dae57b0 + (uint8)(param_1 & 0xff) * 0x80000;
      *(uint4 *)(iVar1 + 0x2200) =
           *(uint4 *)(iVar1 + 0x2200) & 0xffffff80 |
           *(uint4 *)(iVar1 + 0x2200) & 8 | *param_2 & 7 | (param_2[1] & 7) << 4;
      xVar3 = *(xunknown4 *)(param_2 + 8);
      xVar2 = *(xunknown4 *)(param_2 + 0xc);
      xVar4 = *(xunknown4 *)(param_2 + 0x10);
      *(xunknown4 *)(iVar1 + 0x2210) = *(xunknown4 *)(param_2 + 4);
      *(xunknown4 *)(iVar1 + 0x2214) = xVar3;
      *(xunknown4 *)(iVar1 + 0x2218) = xVar2;
      *(xunknown4 *)(iVar1 + 0x221c) = xVar4;
      return 0;
    }
    if (((*(uint2 *)*pxRam000000011dae5798 >> 3 & 1) != 0) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011dae57a8);
      return 0xf000001;
    }
  }
  return 0xf000001;
}
