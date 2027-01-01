
xunknown8 F_A664D0(int2 param_1,char param_2)

{
  code *pcVar1;
  int8 iVar2;
  uint8 uVar3;
  xunknown1 axStack_10 [12];
  int4 iStack_4;
  
  uVar3 = (uint8)param_1;
  iVar2 = iRam000000011d49c730 + uVar3 * 0x2d0;
  if (param_2 == '\x01') {
    if (*(int4 *)(iVar2 + 0x7c) != 2) {
      if ((((*puRam000000011d49c738 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49c740 >> 2 & 1) != 0)) &&
         (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
        (*pcVar1)(xRam000000011d49c760,0x761,xRam000000011d49c758,xRam000000011d49c750,0x761,xRam000000011d49c748,
                  (int8)*(int2 *)(iVar2 + 4),*(xunknown4 *)(iVar2 + 0x7c));
      }
      return 4;
    }
    func_0x00011ca37254(*(xunknown4 *)(iRam000000011d49c768 + (uint8)*(uint4 *)(iVar2 + 8) * 4),axStack_10);
    if (iStack_4 != 0xf) {
      if ((((*puRam000000011d49c738 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49c740 >> 3 & 1) != 0)) &&
         (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
        (*pcVar1)(xRam000000011d49c770,xRam000000011d49c750,0x76d,xRam000000011d49c748,(int8)*(int2 *)(iVar2 + 4),
                  iStack_4);
      }
      goto code_r0x00011d49c60c;
    }
    if ((*puRam000000011d49c738 >> 3 & 1) == 0) goto code_r0x00011d49c60c;
  }
  else {
    func_0x00011ca37254(*(xunknown4 *)(iRam000000011d49c768 + (uint8)*(uint4 *)(iVar2 + 8) * 4),axStack_10);
    if (iStack_4 != 0xf) {
      if ((*puRam000000011d49c738 >> 3 & 1) == 0) {
        return 0;
      }
      if ((*(uint2 *)*pxRam000000011d49c740 >> 3 & 1) == 0) {
        return 0;
      }
      pcVar1 = (code *)func_0x00011ca368dc();
      if (pcVar1 == (code *)0x0) {
        return 0;
      }
      (*pcVar1)(xRam000000011d49c778,xRam000000011d49c750,0x770,xRam000000011d49c748,(int8)*(int2 *)(iVar2 + 4),
                iStack_4);
      return 0;
    }
    if ((*puRam000000011d49c738 >> 3 & 1) == 0) {
      return 0;
    }
  }
  if (((*(uint2 *)*pxRam000000011d49c740 >> 3 & 1) != 0) &&
     (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
    (*pcVar1)(xRam000000011d49c780,xRam000000011d49c750,0x774,xRam000000011d49c748,
              (int8)*(int2 *)(iRam000000011d49c730 + uVar3 * 0x2d0 + 4),param_2);
  }
  if (param_2 != '\x01') {
    return 0;
  }
code_r0x00011d49c60c:
  func_0x00011d40ba20(uVar3 & 0xffffffff,3);
  return 0;
}
