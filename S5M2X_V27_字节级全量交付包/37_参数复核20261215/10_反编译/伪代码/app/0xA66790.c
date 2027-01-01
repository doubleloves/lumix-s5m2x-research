
xunknown8 F_A66790(uint2 param_1)

{
  uint4 uVar1;
  int4 iVar2;
  code *pcVar3;
  xunknown8 xVar4;
  int8 iVar5;
  uint8 uVar6;
  xunknown1 axStack_68 [12];
  int4 iStack_5c;
  xunknown1 axStack_58 [72];
  xunknown8 xStack_10;
  uint4 uStack_8;
  
  iVar5 = iRam000000011d49cae0 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar5 + 0x7c) != 1) {
    if ((((*puRam000000011d49cae8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49caf0 >> 2 & 1) != 0)) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011d49cb10,0x720,xRam000000011d49cb08,xRam000000011d49cb00,0x720,xRam000000011d49caf8,
                (int8)*(int2 *)(iVar5 + 4),*(xunknown4 *)(iVar5 + 0x7c));
    }
    return 4;
  }
  uVar1 = *(uint4 *)(iVar5 + 8);
  uVar6 = (uint8)uVar1;
  func_0x00011ca37254(*(xunknown4 *)(iRam000000011d49cb18 + uVar6 * 4),axStack_68);
  uVar1 = uVar1 & 0xff;
  if (iStack_5c == 0xf) {
    iVar2 = func_0x00011dad3230(uVar1);
    if (iVar2 != 0) {
      if ((*puRam000000011d49cae8 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d49caf0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar3 = (code *)func_0x00011ca368dc();
      if (pcVar3 == (code *)0x0) {
        return 2;
      }
      xVar4 = 0x72c;
      goto code_r0x00011d49c8d8;
    }
    if ((((*puRam000000011d49cae8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49caf0 >> 3 & 1) != 0)) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011d49cb30,xRam000000011d49cb00,0x72d,xRam000000011d49caf8,(int8)*(int2 *)(iVar5 + 4));
    }
    *(xunknown2 *)(iRam000000011d49cb38 + uVar6 * 2) = 0xffff;
  }
  else if ((((*puRam000000011d49cae8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49caf0 >> 3 & 1) != 0)) &&
          (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
    (*pcVar3)(xRam000000011d49cb20,xRam000000011d49cb00,0x727,xRam000000011d49caf8,(int8)*(int2 *)(iVar5 + 4));
  }
  iVar2 = func_0x00011dad4f70(uVar1,1);
  if (iVar2 == 0) {
    iVar2 = func_0x00011dae31c0(uVar1);
    if (iVar2 == 0) {
      xStack_10 = *(xunknown8 *)(iRam000000011d49cb40 + uVar6 * 8);
      uStack_8 = (uint4)param_1;
      iVar2 = func_0x00011dad3cf0(uVar1,axStack_58);
      if (iVar2 == 0) {
        func_0x00011d40ba20((int4)(int2)param_1,2);
        return 0;
      }
      if ((*puRam000000011d49cae8 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d49caf0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar3 = (code *)func_0x00011ca368dc();
      if (pcVar3 == (code *)0x0) {
        return 2;
      }
      xVar4 = 0x74e;
    }
    else {
      if ((*puRam000000011d49cae8 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d49caf0 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar3 = (code *)func_0x00011ca368dc();
      if (pcVar3 == (code *)0x0) {
        return 2;
      }
      xVar4 = 0x73b;
    }
  }
  else {
    if ((*puRam000000011d49cae8 & 1) == 0) {
      return 2;
    }
    if ((*(uint2 *)*pxRam000000011d49caf0 >> 2 & 1) == 0) {
      return 2;
    }
    pcVar3 = (code *)func_0x00011ca368dc();
    if (pcVar3 == (code *)0x0) {
      return 2;
    }
    xVar4 = 0x737;
  }
code_r0x00011d49c8d8:
  (*pcVar3)(xRam000000011d49cb28,xVar4,xRam000000011d49cb08,xRam000000011d49cb00,xVar4,xRam000000011d49caf8,iVar2);
  return 2;
}
