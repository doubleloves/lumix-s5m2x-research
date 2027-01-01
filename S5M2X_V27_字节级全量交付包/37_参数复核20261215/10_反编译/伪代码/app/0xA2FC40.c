
xunknown8 F_A2FC40(int2 param_1,int4 param_2)

{
  int4 iVar1;
  int2 iVar2;
  int2 iVar3;
  xunknown1 xVar4;
  char cVar5;
  code *pcVar6;
  int8 iVar7;
  int8 iVar8;
  xunknown8 xVar9;
  int8 iVar10;
  uint8 uVar11;
  xunknown4 xStack_80;
  xunknown1 xStack_7c;
  xunknown2 xStack_7a;
  xunknown4 xStack_78;
  xunknown1 xStack_74;
  xunknown2 xStack_72;
  xunknown4 xStack_70;
  xunknown1 xStack_6c;
  xunknown2 xStack_6a;
  xunknown4 xStack_68;
  xunknown1 xStack_64;
  xunknown2 xStack_62;
  xunknown4 xStack_60;
  xunknown8 xStack_5c;
  xunknown8 xStack_54;
  xunknown8 xStack_4c;
  xunknown8 xStack_44;
  xunknown8 xStack_3c;
  xunknown8 xStack_34;
  xunknown8 xStack_2c;
  xunknown8 xStack_24;
  xunknown8 xStack_1c;
  xunknown8 xStack_14;
  xunknown8 xStack_c;
  xunknown4 xStack_4;
  
  iVar7 = iRam000000011d466120;
  uVar11 = (uint8)param_1;
  xStack_7c = 0;
  xStack_7a = 0;
  xStack_74 = 0;
  xStack_72 = 0;
  xStack_6c = 0;
  xStack_6a = 0;
  xStack_64 = 0;
  xStack_62 = 0;
  iVar10 = iRam000000011d466120 + uVar11 * 0x2d0;
  xStack_80 = 1;
  xStack_78 = 0;
  xStack_70 = 0;
  xStack_68 = 0;
  xStack_54 = 0;
  xStack_4c = 0;
  xStack_44 = 0;
  xStack_3c = 0;
  xStack_2c = 0;
  xStack_24 = 0;
  xStack_1c = 0;
  xStack_14 = 0;
  xStack_60 = 0xe;
  xStack_34 = 0x100000000;
  xStack_c = 0;
  xStack_4 = 0;
  xStack_5c = 0xff;
  xVar4 = (xunknown1)*(xunknown4 *)(iVar10 + 8);
  if (param_2 == 0) {
    func_0x00011d40ba20(uVar11 & 0xffffffff);
    if (*(int8 *)(iVar10 + 0x28) == 0) {
      if ((*puRam000000011d466128 & 1) == 0) {
        return 0x102;
      }
      if ((*(uint2 *)*pxRam000000011d466130 >> 2 & 1) == 0) {
        return 0x102;
      }
      pcVar6 = (code *)func_0x00011ca368dc();
      if (pcVar6 == (code *)0x0) {
        return 0x102;
      }
      iVar2 = *(int2 *)(iVar10 + 4);
      xVar9 = 0x301;
      goto code_r0x00011d465e34;
    }
    cVar5 = func_0x00011d40ac10(uVar11 & 0xffffffff,&xStack_80,1);
    if (cVar5 == '\0') {
      cVar5 = func_0x00011d40ada0(uVar11 & 0xffffffff,&xStack_60,2);
      if (cVar5 == '\0') {
        func_0x00011d40b650(uVar11 & 0xffffffff);
        iVar2 = *(int2 *)(iVar10 + 0x52);
        iVar8 = iVar7 + (int8)iVar2 * 0x2d0;
        iVar3 = *(int2 *)(iVar8 + 0x5a);
        if ((((iVar3 == -1) || (*(int4 *)(iVar7 + (int8)iVar3 * 0x2d0) != 0xb)) ||
            (iVar3 = *(int2 *)(iVar8 + 0x5c), iVar3 == -1)) || (*(int4 *)(iVar7 + (int8)iVar3 * 0x2d0) != 0xb)) {
          iVar7 = iRam000000011d466120 + uVar11 * 0x2d0;
          *(xunknown1 *)(iVar7 + 0x124) = 1;
          *(xunknown1 *)(iVar7 + 0x139) = 0;
        }
        else {
          *(xunknown1 *)(iVar10 + 0x124) = 2;
          *(xunknown1 *)(iVar10 + 0x139) = xVar4;
        }
        iVar2 = *(int2 *)(iRam000000011d466120 + (int8)iVar2 * 0x2d0 + 0x52);
        if ((iVar2 == -1) ||
           ((iVar1 = *(int4 *)(iRam000000011d466120 + (int8)iVar2 * 0x2d0), 1 < iVar1 - 9U && (iVar1 != 0xe)))) {
          *(xunknown4 *)(iRam000000011d466120 + uVar11 * 0x2d0 + 0x78) = 0;
        }
        else {
          *(xunknown4 *)(iRam000000011d466120 + uVar11 * 0x2d0 + 0x78) = 2;
        }
        *(xunknown4 *)(iRam000000011d466120 + uVar11 * 0x2d0 + 0x134) = 0;
        func_0x00011d40ba20(uVar11 & 0xffffffff,1);
        return 0;
      }
      if ((*puRam000000011d466128 & 1) == 0) {
        return 0x102;
      }
      if ((*(uint2 *)*pxRam000000011d466130 >> 2 & 1) == 0) {
        return 0x102;
      }
      pcVar6 = (code *)func_0x00011ca368dc();
      if (pcVar6 == (code *)0x0) {
        return 0x102;
      }
      iVar2 = *(int2 *)(iVar10 + 4);
      xVar9 = 0x315;
      goto code_r0x00011d465f0c;
    }
    if ((*puRam000000011d466128 & 1) == 0) {
      return 0x102;
    }
    if ((*(uint2 *)*pxRam000000011d466130 >> 2 & 1) == 0) {
      return 0x102;
    }
    pcVar6 = (code *)func_0x00011ca368dc();
    if (pcVar6 == (code *)0x0) {
      return 0x102;
    }
    iVar2 = *(int2 *)(iVar10 + 4);
    xVar9 = 0x30b;
  }
  else {
    if (*(int8 *)(iVar10 + 0x28) == 0) {
      if ((*puRam000000011d466128 & 1) == 0) {
        return 0x102;
      }
      if ((*(uint2 *)*pxRam000000011d466130 >> 2 & 1) == 0) {
        return 0x102;
      }
      pcVar6 = (code *)func_0x00011ca368dc();
      if (pcVar6 == (code *)0x0) {
        return 0x102;
      }
      iVar2 = *(int2 *)(iVar10 + 4);
      xVar9 = 0x34c;
code_r0x00011d465e34:
      (*pcVar6)(xRam000000011d466150,xVar9,xRam000000011d466148,xRam000000011d466140,xVar9,xRam000000011d466138,
                (int8)iVar2);
      return 0x102;
    }
    cVar5 = func_0x00011d40ac10(uVar11 & 0xffffffff,&xStack_80,1);
    if (cVar5 == '\0') {
      cVar5 = func_0x00011d40ada0(uVar11 & 0xffffffff,&xStack_60,2);
      if (cVar5 == '\0') {
        func_0x00011d40b6f0(uVar11 & 0xffffffff);
        iVar8 = iVar7 + (int8)*(int2 *)(iVar10 + 0x192) * 0x2d0;
        iVar2 = *(int2 *)(iVar8 + 0x19a);
        if (((iVar2 == -1) || (*(int4 *)(iVar7 + (int8)iVar2 * 0x2d0) != 0xb)) ||
           ((iVar2 = *(int2 *)(iVar8 + 0x19c), iVar2 == -1 || (*(int4 *)(iVar7 + (int8)iVar2 * 0x2d0) != 0xb)))) {
          iVar7 = iRam000000011d466120 + uVar11 * 0x2d0;
          *(xunknown1 *)(iVar7 + 0x264) = 1;
          *(xunknown1 *)(iVar7 + 0x279) = 0;
        }
        else {
          *(xunknown1 *)(iVar10 + 0x264) = 2;
          *(xunknown1 *)(iVar10 + 0x279) = xVar4;
        }
        *(xunknown4 *)(iRam000000011d466120 + uVar11 * 0x2d0 + 0x274) = 0;
        return 0;
      }
      if ((*puRam000000011d466128 & 1) == 0) {
        return 0x102;
      }
      if ((*(uint2 *)*pxRam000000011d466130 >> 2 & 1) == 0) {
        return 0x102;
      }
      pcVar6 = (code *)func_0x00011ca368dc();
      if (pcVar6 == (code *)0x0) {
        return 0x102;
      }
      iVar2 = *(int2 *)(iVar10 + 4);
      xVar9 = 0x360;
code_r0x00011d465f0c:
      (*pcVar6)(xRam000000011d466160,xVar9,xRam000000011d466148,xRam000000011d466140,xVar9,xRam000000011d466138,
                (int8)iVar2);
      return 0x102;
    }
    if ((*puRam000000011d466128 & 1) == 0) {
      return 0x102;
    }
    if ((*(uint2 *)*pxRam000000011d466130 >> 2 & 1) == 0) {
      return 0x102;
    }
    pcVar6 = (code *)func_0x00011ca368dc();
    if (pcVar6 == (code *)0x0) {
      return 0x102;
    }
    iVar2 = *(int2 *)(iVar10 + 4);
    xVar9 = 0x356;
  }
  (*pcVar6)(xRam000000011d466158,xVar9,xRam000000011d466148,xRam000000011d466140,xVar9,xRam000000011d466138,
            (int8)iVar2);
  return 0x102;
}
