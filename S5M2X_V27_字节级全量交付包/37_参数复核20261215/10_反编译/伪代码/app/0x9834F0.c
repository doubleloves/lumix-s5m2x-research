
uint4 F_9834F0(void)

{
  xunknown2 xVar1;
  int8 iVar2;
  uint4 uVar3;
  uint4 uVar4;
  xunknown8 *pxVar5;
  uint8 extraout_x9;
  uint8 extraout_x10;
  xunknown8 extraout_x11;
  int4 extraout_w12;
  int8 iVar6;
  xunknown8 xStack_28;
  unkbyte6 Stack_20;
  xunknown2 xStack_1a;
  xunknown4 xStack_18;
  xunknown2 xStack_14;
  xunknown2 xStack_12;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  uVar3 = func_0x00011d3b83d0();
  if (extraout_w12 == 1) {
    pxVar5 = *(xunknown8 **)(iRam000000011d3b9620 + 8);
    xStack_28 = *pxVar5;
    xStack_10 = pxVar5[3];
    xStack_8 = pxVar5[4];
    xStack_12 = (xunknown2)((uint8)pxVar5[2] >> 0x30);
    _xStack_18 = CONCAT24(*(xunknown2 *)(*(unkbyte6 **)(iRam000000011d3b9620 + 0x10) + 1),(int4)pxVar5[2]);
    _Stack_20 = CONCAT26((int2)((uint8)pxVar5[1] >> 0x30),**(unkbyte6 **)(iRam000000011d3b9620 + 0x10));
    uVar4 = func_0x00011d3b92c0(extraout_x9 & 0xffffffff,&xStack_28,extraout_x10 & 0xffffffff,extraout_x11);
    iVar2 = iRam000000011d3b9618;
    *(char *)(iRam000000011d3b9618 + 0x558) = (char)((uint8)_xStack_18 >> 0x20);
    *(char *)(iVar2 + 0x559) = (char)((uint8)_xStack_18 >> 0x28);
    return uVar3 | uVar4;
  }
  iVar6 = *(int8 *)(iRam000000011d3b9610 + 8);
  uVar4 = func_0x00011d3b92c0(extraout_x9 & 0xffffffff,iVar6,extraout_x10 & 0xffffffff,extraout_x11);
  iVar2 = iRam000000011d3b9618;
  xVar1 = *(xunknown2 *)(iVar6 + 0x14);
  *(char *)(iRam000000011d3b9618 + 0x558) = (char)xVar1;
  *(char *)(iVar2 + 0x559) = (char)((uint2)xVar1 >> 8);
  return uVar3 | uVar4;
}
