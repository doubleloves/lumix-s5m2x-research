
xunknown8 F_A67710(int2 param_1,int4 param_2)

{
  uint1 uVar1;
  uint1 uVar2;
  uint1 uVar3;
  uint4 *puVar4;
  bool bVar5;
  int4 iVar6;
  uint4 uVar7;
  int8 iVar8;
  code *pcVar9;
  int8 iVar10;
  uint8 uVar11;
  uint8 uVar12;
  int2 aiStack_c [2];
  xunknown4 xStack_8;
  
  iVar8 = iRam000000011d49dd00;
  uVar12 = (uint8)param_1;
  iVar10 = iRam000000011d49dcf8 + uVar12 * 0x2d0;
  uVar7 = *(uint4 *)(iVar10 + 8);
  uVar11 = (uint8)uVar7;
  iVar6 = func_0x00011ca3784c(*(xunknown4 *)(iRam000000011d49dd00 + uVar11 * 4),0xffffffff);
  if (iVar6 != 0) {
    if ((((*puRam000000011d49dd08 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49dd10 >> 2 & 1) != 0)) &&
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
      (*pcVar9)(xRam000000011d49dd30,0xe28,xRam000000011d49dd28,xRam000000011d49dd20,0xe28,xRam000000011d49dd18,
                (int8)*(int2 *)(iVar10 + 4),iVar6);
    }
    return 1;
  }
  if (param_2 == 0) {
    if (*(int4 *)(iVar10 + 0x7c) != 6) {
      iVar6 = func_0x00011ca3772c(*(xunknown4 *)(iVar8 + uVar11 * 4));
      if (iVar6 == 0) {
        if ((*puRam000000011d49dd08 >> 2 & 1) == 0) {
          return 0;
        }
        if ((*(uint2 *)*pxRam000000011d49dd10 >> 3 & 1) == 0) {
          return 0;
        }
        pcVar9 = (code *)func_0x00011ca368dc();
        if (pcVar9 == (code *)0x0) {
          return 0;
        }
        (*pcVar9)(xRam000000011d49dd40,xRam000000011d49dd20,0xe33,xRam000000011d49dd18,(int8)*(int2 *)(iVar10 + 4),
                  *(xunknown4 *)(iVar10 + 0x7c));
        return 0;
      }
      if ((*puRam000000011d49dd08 & 1) == 0) {
        return 1;
      }
      if ((*(uint2 *)*pxRam000000011d49dd10 >> 2 & 1) == 0) {
        return 1;
      }
      pcVar9 = (code *)func_0x00011ca368dc();
      if (pcVar9 == (code *)0x0) {
        return 1;
      }
      (*pcVar9)(xRam000000011d49dd38,0xe30,xRam000000011d49dd28,xRam000000011d49dd20,0xe30,xRam000000011d49dd18,
                (int8)*(int2 *)(iVar10 + 4),iVar6);
      return 1;
    }
    if ((((*puRam000000011d49dd08 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49dd10 >> 3 & 1) != 0)) &&
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
      uVar1 = *(uint1 *)(iVar10 + 0x124);
      uVar2 = *(uint1 *)(iVar10 + 0x138);
      uVar3 = *(uint1 *)(iVar10 + 0x139);
      bVar5 = true;
      if ((uVar2 != 1) && (bVar5 = false, 1 < uVar2)) {
        if (uVar1 < 2) {
          bVar5 = (bool)(uVar1 & 1);
          if (uVar3 != 0) {
            bVar5 = false;
          }
        }
        else {
          bVar5 = uVar3 == uVar7;
        }
      }
      (*pcVar9)(xRam000000011d49dd48,xRam000000011d49dd20,0xe41,xRam000000011d49dd18,uVar1,uVar7,uVar2,uVar3,bVar5,
                (int4)*(int2 *)(iRam000000011d49dcf8 + uVar12 * 0x2d0 + 4));
    }
    iVar8 = iRam000000011d49dcf8 + uVar12 * 0x2d0;
    if (*(uint1 *)(iVar8 + 0x138) == 1) goto code_r0x00011d49daac;
    if (1 < *(uint1 *)(iVar8 + 0x138)) {
      if (*(uint1 *)(iVar8 + 0x124) < 2) {
        if ((*(uint1 *)(iVar8 + 0x124) == 1) && (*(char *)(iVar8 + 0x139) == '\0')) goto code_r0x00011d49daac;
      }
      else if (*(uint1 *)(iVar8 + 0x139) == uVar7) {
code_r0x00011d49daac:
        func_0x00011d40ba20(uVar12 & 0xffffffff,7);
        xStack_8 = 2;
        aiStack_c[0] = param_1;
        func_0x00011ca37afc(*pxRam000000011d49dd50,aiStack_c,0xc);
        goto code_r0x00011d49d818;
      }
    }
    func_0x00011d40ba20(uVar12 & 0xffffffff,5);
code_r0x00011d49d818:
    iVar6 = func_0x00011ca372f4(*(xunknown4 *)(iRam000000011d49dd58 + uVar11 * 4));
    puVar4 = puRam000000011d49dd08;
    if (iVar6 == 0) {
      bVar5 = false;
      uVar7 = *puRam000000011d49dd08;
    }
    else {
      bVar5 = true;
      uVar7 = *puRam000000011d49dd08;
      if (((uVar7 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49dd10 >> 2 & 1) != 0)) {
        pcVar9 = (code *)func_0x00011ca368dc();
        if (pcVar9 != (code *)0x0) {
          (*pcVar9)(xRam000000011d49dd60,0xe5a,xRam000000011d49dd28,xRam000000011d49dd20,0xe5a,xRam000000011d49dd18,
                    (int8)*(int2 *)(iRam000000011d49dcf8 + uVar12 * 0x2d0 + 4),iVar6);
        }
        uVar7 = *puVar4;
      }
    }
    if ((((uVar7 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49dd10 >> 3 & 1) != 0)) &&
       (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
      (*pcVar9)(xRam000000011d49dd68,xRam000000011d49dd20,0xe5d,xRam000000011d49dd18,
                (int8)*(int2 *)(iRam000000011d49dcf8 + uVar12 * 0x2d0 + 4));
    }
    iVar6 = func_0x00011ca3772c(*(xunknown4 *)(iRam000000011d49dd00 + uVar11 * 4));
    if (iVar6 == 0) {
      if (!bVar5) {
code_r0x00011d49d948:
        if ((((*puRam000000011d49dd08 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49dd10 >> 3 & 1) != 0)) &&
           (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
          (*pcVar9)(xRam000000011d49dd78,xRam000000011d49dd20,0xe6b,xRam000000011d49dd18,
                    (int8)*(int2 *)(iRam000000011d49dcf8 + uVar12 * 0x2d0 + 4),param_2);
        }
        return 0;
      }
      goto code_r0x00011d49d86c;
    }
  }
  else {
    if (param_2 != 2) {
      func_0x00011d40ba20(uVar12 & 0xffffffff,7);
      goto code_r0x00011d49d818;
    }
    func_0x00011d40ba20(uVar12 & 0xffffffff,7);
    iVar6 = func_0x00011ca3772c(*(xunknown4 *)(iVar8 + uVar11 * 4));
    if (iVar6 == 0) goto code_r0x00011d49d948;
  }
  if ((*puRam000000011d49dd08 & 1) == 0) {
    return 4;
  }
  if ((*(uint2 *)*pxRam000000011d49dd10 >> 2 & 1) == 0) {
    return 4;
  }
  pcVar9 = (code *)func_0x00011ca368dc();
  if (pcVar9 != (code *)0x0) {
    (*pcVar9)(xRam000000011d49dd38,0xe62,xRam000000011d49dd28,xRam000000011d49dd20,0xe62,xRam000000011d49dd18,
              (int8)*(int2 *)(iRam000000011d49dcf8 + uVar12 * 0x2d0 + 4),iVar6);
  }
code_r0x00011d49d86c:
  if ((((*puRam000000011d49dd08 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49dd10 >> 2 & 1) != 0)) &&
     (pcVar9 = (code *)func_0x00011ca368dc(), pcVar9 != (code *)0x0)) {
    (*pcVar9)(xRam000000011d49dd70,0xe67,xRam000000011d49dd28,xRam000000011d49dd20,0xe67,xRam000000011d49dd18,
              (int8)*(int2 *)(iRam000000011d49dcf8 + uVar12 * 0x2d0 + 4));
  }
  return 4;
}
