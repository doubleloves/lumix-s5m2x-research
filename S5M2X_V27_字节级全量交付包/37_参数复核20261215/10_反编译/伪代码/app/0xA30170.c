
xunknown8 F_A30170(int2 param_1,uint8 param_2,int4 param_3)

{
  int8 iVar1;
  uint4 uVar2;
  char cVar3;
  int4 iVar4;
  int4 iVar5;
  xunknown8 xVar6;
  code *pcVar7;
  int8 iVar8;
  uint8 uVar9;
  uint8 uVar10;
  char acStack_15 [5];
  xunknown1 axStack_10 [12];
  int4 iStack_4;
  
  uVar9 = (uint8)param_1;
  param_2 = param_2 & 0xffffffff;
  iVar8 = iRam000000011d4666a0 + uVar9 * 0x2d0;
  uVar2 = *(uint4 *)(iVar8 + 8);
  if ((((*puRam000000011d4666a8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4666b0 >> 3 & 1) != 0)) &&
     (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
    (*pcVar7)(xRam000000011d4666c8,xRam000000011d4666c0,0xd76,xRam000000011d4666b8,(int8)*(int2 *)(iVar8 + 4),param_2,
              param_3);
  }
  func_0x00011d462a90(uVar9 & 0xffffffff,acStack_15);
  iVar1 = iRam000000011d4666d0;
  iVar8 = iRam000000011d4666d0 + param_2 * 6;
  cVar3 = *(char *)(iVar8 + 2);
  iVar4 = (int4)cVar3;
  if (param_3 == 0) {
    *(xunknown1 *)(iVar8 + 3) = 1;
    if (iVar4 != -1) {
      iVar1 = iVar1 + (int8)iVar4 * 6;
      if (*(char *)(iVar1 + 3) == '\0') {
        if ((((*puRam000000011d4666a8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4666b0 >> 3 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d4666d8,xRam000000011d4666c0,0xd81,xRam000000011d4666b8,
                    (int8)*(int2 *)(iRam000000011d4666a0 + uVar9 * 0x2d0 + 4),param_2,(int8)cVar3 & 0xffffffff);
        }
        return 0;
      }
      *(xunknown1 *)(iVar8 + 3) = 0;
      *(xunknown1 *)(iVar1 + 3) = 0;
    }
    iVar8 = iRam000000011d4666e0;
    iVar4 = func_0x00011ca37254(*(xunknown4 *)(iRam000000011d4666e0 + (int8)acStack_15[0] * 4),axStack_10);
    if (iVar4 != 0) {
      if ((*puRam000000011d4666a8 & 1) == 0) {
        return 1;
      }
      if ((*(uint2 *)*pxRam000000011d4666b0 >> 2 & 1) == 0) {
        return 1;
      }
      pcVar7 = (code *)func_0x00011ca368dc();
      if (pcVar7 == (code *)0x0) {
        return 1;
      }
      (*pcVar7)(xRam000000011d4666f0,0xd8a,xRam000000011d4666e8,xRam000000011d4666c0,0xd8a,xRam000000011d4666b8,
                (int8)*(int2 *)(iRam000000011d4666a0 + uVar9 * 0x2d0 + 4),iVar4);
      return 1;
    }
    iVar4 = (int4)acStack_15[0];
    if (iStack_4 == 0) {
      iVar4 = func_0x00011ca372f4(*(xunknown4 *)(iVar8 + (int8)iVar4 * 4));
      if (iVar4 != 0) {
        if ((*puRam000000011d4666a8 & 1) == 0) {
          return 1;
        }
        if ((*(uint2 *)*pxRam000000011d4666b0 >> 2 & 1) == 0) {
          return 1;
        }
        pcVar7 = (code *)func_0x00011ca368dc();
        if (pcVar7 == (code *)0x0) {
          return 1;
        }
        (*pcVar7)(xRam000000011d4666f8,0xd90,xRam000000011d4666e8,xRam000000011d4666c0,0xd90,xRam000000011d4666b8,
                  (int8)*(int2 *)(iRam000000011d4666a0 + uVar9 * 0x2d0 + 4),iVar4);
        return 1;
      }
      iVar4 = (int4)acStack_15[0];
    }
    iVar5 = func_0x00011ca3784c(*(xunknown4 *)(iRam000000011d466700 + (int8)iVar4 * 4),0xffffffff);
    iVar8 = iRam000000011d466710;
    if (iVar5 != 0) {
code_r0x00011d46632c:
      if ((*puRam000000011d4666a8 & 1) == 0) {
        return 1;
      }
      if ((*(uint2 *)*pxRam000000011d4666b0 >> 2 & 1) == 0) {
        return 1;
      }
      pcVar7 = (code *)func_0x00011ca368dc();
      if (pcVar7 == (code *)0x0) {
        return 1;
      }
      (*pcVar7)(xRam000000011d466708,0xd9b,xRam000000011d4666e8,xRam000000011d4666c0,0xd9b,xRam000000011d4666b8,
                (int8)*(int2 *)(iRam000000011d4666a0 + uVar9 * 0x2d0 + 4),iVar5);
      return 1;
    }
    uVar10 = (uint8)uVar2 & 0xff;
    if (*(int2 *)(iRam000000011d466710 + uVar10 * 2) != -1) {
      if ((*puRam000000011d4666a8 & 1) == 0) {
        return 1;
      }
      if ((*(uint2 *)*pxRam000000011d4666b0 >> 2 & 1) == 0) {
        return 1;
      }
      pcVar7 = (code *)func_0x00011ca368dc();
      if (pcVar7 == (code *)0x0) {
        return 1;
      }
      (*pcVar7)(xRam000000011d466718,0xda5,xRam000000011d4666e8,xRam000000011d4666c0,0xda5,xRam000000011d4666b8,
                (int8)*(int2 *)(iVar8 + uVar10 * 2),(int8)*(int2 *)(iRam000000011d4666a0 + uVar9 * 0x2d0 + 4));
      return 1;
    }
  }
  else {
    iVar5 = func_0x00011ca3784c(*(xunknown4 *)(iRam000000011d466700 + (int8)acStack_15[0] * 4),0xffffffff);
    if (iVar5 != 0) goto code_r0x00011d46632c;
    *(xunknown1 *)(iVar8 + 4) = 0;
    if (iVar4 != -1) {
      *(xunknown1 *)(iVar1 + (int8)cVar3 * 6 + 4) = 0;
    }
  }
  iVar4 = func_0x00011ca3772c(*(xunknown4 *)(iRam000000011d466700 + (int8)acStack_15[0] * 4));
  if (iVar4 == 0) {
    if ((((*puRam000000011d4666a8 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4666b0 >> 3 & 1) != 0)) &&
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      iVar8 = iRam000000011d4666a0 + uVar9 * 0x2d0;
      (*pcVar7)(xRam000000011d466728,xRam000000011d4666c0,0xddb,xRam000000011d4666b8,(int8)*(int2 *)(iVar8 + 4),
                param_3,*(xunknown4 *)(iVar8 + 0x7c));
    }
    xVar6 = 0;
  }
  else {
    if ((((*puRam000000011d4666a8 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4666b0 >> 2 & 1) == 0)) ||
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 == (code *)0x0)) {
      return 1;
    }
    (*pcVar7)(xRam000000011d466720,0xdd3,xRam000000011d4666e8,xRam000000011d4666c0,0xdd3,xRam000000011d4666b8,
              (int8)*(int2 *)(iRam000000011d4666a0 + uVar9 * 0x2d0 + 4),iVar4);
    xVar6 = 1;
  }
  return xVar6;
}
