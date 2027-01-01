
xunknown8 F_A99AE0(void)

{
  int8 iVar1;
  int8 iVar2;
  uint8 uVar3;
  code *pcVar4;
  xunknown8 xVar5;
  int8 unaff_x19;
  xunknown4 unaff_w20;
  char unaff_w21;
  uint8 uVar6;
  xunknown8 xStack0000000000000038;
  xunknown4 xStack0000000000000050;
  xunknown8 xStack0000000000000070;
  int4 in_stack_00000078;
  
  uVar3 = func_0x00011dacda60(unaff_w20,(int8)&xStack0000000000000070 + 4);
  iVar2 = iRam000000011d4cfd18;
  uVar6 = uVar3 & 0xffffffff;
  if ((int4)uVar3 == 0) {
    iVar1 = iRam000000011d4cfd18 + unaff_x19 * 0x8000;
    *(uint8 *)(iVar1 + 0x100010) = *(uint8 *)(iVar1 + 0x100010) | 0x11;
    iVar2 = iVar2 + (unaff_x19 + 0x40) * 0x8000;
    xStack0000000000000070._4_4_ = 1;
    in_stack_00000078 = 1;
    *(uint4 *)(iVar2 + 8) = *(uint4 *)(iVar2 + 8) & 0xfffffffe;
    uVar3 = func_0x00011dab52f0(unaff_w20,&xStack0000000000000050);
    uVar6 = uVar3 & 0xffffffff;
    if ((int4)uVar3 == 0) {
      if ((in_stack_00000078 != 1) || (xStack0000000000000050 != 0)) {
        return 0;
      }
      *(uint4 *)(iVar1 + 0x200088) = *(uint4 *)(iVar1 + 0x200088) | 1;
      xStack0000000000000038._0_4_ = in_stack_00000078;
      xStack0000000000000038._4_4_ = in_stack_00000078;
      if ((unaff_w21 == '\0') || (uVar3 = 2, unaff_w21 != '\x01')) {
        func_0x00011da82360(uVar3,&xStack0000000000000038);
      }
      else {
        func_0x00011da82360(1,&xStack0000000000000038);
      }
      uVar3 = func_0x00011dab6140(unaff_w20,0);
      uVar6 = uVar3 & 0xffffffff;
      if ((int4)uVar3 == 0) {
        uVar3 = func_0x00011dacdf20(unaff_w20,1,5);
        uVar6 = uVar3 & 0xffffffff;
        if ((int4)uVar3 == 0) {
          return 0;
        }
        if ((*puRam000000011d4cfce8 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4cfcf0 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar4 = (code *)func_0x00011ca368dc();
        if (pcVar4 == (code *)0x0) {
          return 2;
        }
        xVar5 = 0x1e64;
      }
      else {
        if ((*puRam000000011d4cfce8 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4cfcf0 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar4 = (code *)func_0x00011ca368dc();
        if (pcVar4 == (code *)0x0) {
          return 2;
        }
        xVar5 = 0x1e60;
      }
    }
    else {
      if ((*puRam000000011d4cfce8 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d4cfcf0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar4 = (code *)func_0x00011ca368dc();
      if (pcVar4 == (code *)0x0) {
        return 2;
      }
      xVar5 = 0x1e47;
    }
  }
  else {
    if ((*puRam000000011d4cfce8 & 1) == 0) {
      return 2;
    }
    if ((*(uint2 *)*pxRam000000011d4cfcf0 >> 2 & 1) == 0) {
      return 2;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 == (code *)0x0) {
      return 2;
    }
    xVar5 = 0x1e30;
  }
  (*pcVar4)(xRam000000011d4cfd10,xVar5,xRam000000011d4cfd08,xRam000000011d4cfd00,xVar5,xRam000000011d4cfcf8,uVar6);
  return 2;
}
