
xunknown8 F_A317E0(int2 param_1,int4 param_2)

{
  int2 iVar1;
  bool bVar2;
  uint4 *puVar3;
  int4 iVar4;
  uint4 uVar5;
  code *pcVar6;
  int8 iVar7;
  xunknown8 xVar8;
  int8 iVar9;
  uint8 uVar10;
  char cStack_11;
  char cStack_10;
  char cStack_f;
  int2 aiStack_c [2];
  xunknown4 xStack_8;
  
  uVar10 = (uint8)param_1;
  iVar9 = iRam000000011d467da8 + uVar10 * 0x2d0;
  uVar5 = *(uint4 *)(iVar9 + 8);
  func_0x00011d462a90(uVar10 & 0xffffffff,&cStack_11);
  iVar7 = iRam000000011d467db0;
  iVar4 = func_0x00011ca3784c(*(xunknown4 *)(iRam000000011d467db0 + (int8)cStack_11 * 4),0xffffffff);
  if (iVar4 != 0) {
    if ((*puRam000000011d467db8 & 1) == 0) {
      return 1;
    }
    if ((*(uint2 *)*pxRam000000011d467dc0 >> 2 & 1) == 0) {
      return 1;
    }
    pcVar6 = (code *)func_0x00011ca368dc();
    if (pcVar6 == (code *)0x0) {
      return 1;
    }
    (*pcVar6)(xRam000000011d467de0,0xc71,xRam000000011d467dd8,xRam000000011d467dd0,0xc71,xRam000000011d467dc8,
              (int8)*(int2 *)(iVar9 + 4),iVar4);
    return 1;
  }
  if (param_2 == 2) {
    func_0x00011d40ba20(uVar10 & 0xffffffff,7);
    iVar4 = func_0x00011ca3772c(*(xunknown4 *)(iVar7 + (int8)cStack_11 * 4));
    if (iVar4 == 0) goto code_r0x00011d467a80;
  }
  else {
    if (param_2 == 0) {
      if (*(int4 *)(iVar9 + 0x7c) != 6) {
        iVar4 = func_0x00011ca3772c(*(xunknown4 *)(iVar7 + (int8)cStack_11 * 4));
        if (iVar4 == 0) {
          if ((*puRam000000011d467db8 >> 2 & 1) == 0) {
            return 0;
          }
          if ((*(uint2 *)*pxRam000000011d467dc0 >> 3 & 1) == 0) {
            return 0;
          }
          pcVar6 = (code *)func_0x00011ca368dc();
          if (pcVar6 == (code *)0x0) {
            return 0;
          }
          (*pcVar6)(xRam000000011d467df0,xRam000000011d467dd0,0xc84,xRam000000011d467dc8,(int8)*(int2 *)(iVar9 + 4),
                    *(xunknown4 *)(iVar9 + 0x7c));
          return 0;
        }
        if ((*puRam000000011d467db8 & 1) == 0) {
          return 1;
        }
        if ((*(uint2 *)*pxRam000000011d467dc0 >> 2 & 1) == 0) {
          return 1;
        }
        pcVar6 = (code *)func_0x00011ca368dc();
        if (pcVar6 == (code *)0x0) {
          return 1;
        }
        iVar1 = *(int2 *)(iVar9 + 4);
        xVar8 = 0xc81;
        goto code_r0x00011d467bbc;
      }
      if (*(uint1 *)(iVar9 + 0x138) == 1) goto code_r0x00011d467bec;
      if (1 < *(uint1 *)(iVar9 + 0x138)) {
        if (*(uint1 *)(iVar9 + 0x124) < 2) {
          if ((*(uint1 *)(iVar9 + 0x124) == 1) && (*(char *)(iVar9 + 0x139) == '\0')) goto code_r0x00011d467bec;
        }
        else if ((uint4)*(uint1 *)(iVar9 + 0x139) == (uVar5 & 0xff)) {
code_r0x00011d467bec:
          func_0x00011d40ba20(uVar10 & 0xffffffff,7);
          xStack_8 = 2;
          aiStack_c[0] = param_1;
          func_0x00011ca37afc(*pxRam000000011d467df8,aiStack_c,0xc);
          goto code_r0x00011d4678dc;
        }
      }
      func_0x00011d40ba20(uVar10 & 0xffffffff,5);
    }
    else {
      func_0x00011d40ba20(uVar10 & 0xffffffff,7);
    }
code_r0x00011d4678dc:
    bVar2 = false;
    if (cStack_10 != -1) {
      iVar4 = func_0x00011ca372f4(*(xunknown4 *)(iRam000000011d467e00 + (int8)(int4)cStack_10 * 4));
      puVar3 = puRam000000011d467db8;
      if (iVar4 == 0) {
        uVar5 = *puRam000000011d467db8;
      }
      else {
        bVar2 = true;
        uVar5 = *puRam000000011d467db8;
        if (((uVar5 & 1) != 0) && ((*(uint2 *)*pxRam000000011d467dc0 >> 2 & 1) != 0)) {
          pcVar6 = (code *)func_0x00011ca368dc();
          if (pcVar6 != (code *)0x0) {
            (*pcVar6)(xRam000000011d467e08,0xca2,xRam000000011d467dd8,xRam000000011d467dd0,0xca2,xRam000000011d467dc8,
                      (int8)*(int2 *)(iRam000000011d467da8 + uVar10 * 0x2d0 + 4),(int8)cStack_10,iVar4);
          }
          uVar5 = *puVar3;
        }
      }
      if ((((uVar5 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d467dc0 >> 3 & 1) != 0)) &&
         (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
        (*pcVar6)(xRam000000011d467e10,xRam000000011d467dd0,0xca5,xRam000000011d467dc8,
                  (int8)*(int2 *)(iRam000000011d467da8 + uVar10 * 0x2d0 + 4),(int8)cStack_10);
      }
    }
    if (cStack_f != -1) {
      iVar4 = func_0x00011ca372f4(*(xunknown4 *)(iRam000000011d467e00 + (int8)(int4)cStack_f * 4));
      puVar3 = puRam000000011d467db8;
      if (iVar4 == 0) {
        uVar5 = *puRam000000011d467db8;
      }
      else {
        bVar2 = true;
        uVar5 = *puRam000000011d467db8;
        if (((uVar5 & 1) != 0) && ((*(uint2 *)*pxRam000000011d467dc0 >> 2 & 1) != 0)) {
          pcVar6 = (code *)func_0x00011ca368dc();
          if (pcVar6 != (code *)0x0) {
            (*pcVar6)(xRam000000011d467e08,0xcaa,xRam000000011d467dd8,xRam000000011d467dd0,0xcaa,xRam000000011d467dc8,
                      (int8)*(int2 *)(iRam000000011d467da8 + uVar10 * 0x2d0 + 4),(int8)cStack_f,iVar4);
          }
          uVar5 = *puVar3;
        }
      }
      if ((((uVar5 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d467dc0 >> 3 & 1) != 0)) &&
         (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
        (*pcVar6)(xRam000000011d467e10,xRam000000011d467dd0,0xcad,xRam000000011d467dc8,
                  (int8)*(int2 *)(iRam000000011d467da8 + uVar10 * 0x2d0 + 4),(int8)cStack_f);
      }
    }
    iVar4 = func_0x00011ca3772c(*(xunknown4 *)(iRam000000011d467db0 + (int8)cStack_11 * 4));
    if (iVar4 == 0) {
      if (bVar2) {
        return 1;
      }
code_r0x00011d467a80:
      if ((((*puRam000000011d467db8 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d467dc0 >> 3 & 1) != 0)) &&
         (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
        iVar7 = iRam000000011d467da8 + uVar10 * 0x2d0;
        (*pcVar6)(xRam000000011d467e18,xRam000000011d467dd0,0xcbb,xRam000000011d467dc8,(int8)*(int2 *)(iVar7 + 4),
                  param_2,*(xunknown4 *)(iVar7 + 0x7c));
      }
      return 0;
    }
  }
  if ((*puRam000000011d467db8 & 1) == 0) {
    return 1;
  }
  if ((*(uint2 *)*pxRam000000011d467dc0 >> 2 & 1) == 0) {
    return 1;
  }
  pcVar6 = (code *)func_0x00011ca368dc();
  if (pcVar6 == (code *)0x0) {
    return 1;
  }
  iVar1 = *(int2 *)(iRam000000011d467da8 + uVar10 * 0x2d0 + 4);
  xVar8 = 0xcb3;
code_r0x00011d467bbc:
  (*pcVar6)(xRam000000011d467de8,xVar8,xRam000000011d467dd8,xRam000000011d467dd0,xVar8,xRam000000011d467dc8,
            (int8)iVar1,iVar4);
  return 1;
}
