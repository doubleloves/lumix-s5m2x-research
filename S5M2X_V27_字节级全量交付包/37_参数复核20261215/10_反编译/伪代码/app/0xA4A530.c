
void F_A4A530(xunknown4 param_1)

{
  uint1 uVar1;
  uint1 uVar2;
  xunknown4 xVar3;
  uint4 uVar4;
  uint1 uVar5;
  uint1 uVar6;
  int4 iVar7;
  int4 iVar8;
  int8 iVar9;
  code *pcVar10;
  char *pcVar11;
  int8 iVar12;
  uint1 uVar13;
  uint4 uStack_c;
  xunknown1 axStack_6 [2];
  xunknown2 xStack_4;
  xunknown2 xStack_2;
  
  uStack_c = 0;
  if ((((*puRam000000011d480ab8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d480ac0 >> 3 & 1) != 0)) &&
     (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
    (*pcVar10)(xRam000000011d480ad8,xRam000000011d480ad0,0xb71,xRam000000011d480ac8,0);
  }
  iVar12 = iRam000000011d480ae0 + (int8)(int2)param_1 * 0x2d0;
  if (((*(int4 *)(iVar12 + 8) != 0) && ((*puRam000000011d480ab8 & 1) != 0)) &&
     (((*(uint2 *)*pxRam000000011d480ac0 >> 2 & 1) != 0 &&
      (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)))) {
    (*pcVar10)(xRam000000011d480af0,0xb77,xRam000000011d480ae8,xRam000000011d480ad0,0xb77,xRam000000011d480ac8,param_1
               ,*(xunknown4 *)(iVar12 + 8),0);
  }
  xVar3 = *pxRam000000011d480af8;
  do {
    func_0x00011ca364bc(xVar3,0x101,1,&uStack_c,0xffffffff);
    func_0x00011ca375a4(xVar3,~uStack_c);
    iVar12 = iRam000000011d480ae0;
    if ((uStack_c & 1) != 0) {
      iVar9 = iRam000000011d480ae0 + (int8)*piRam000000011d480b00 * 0x2d0;
      uVar4 = *(uint4 *)(iVar9 + 0x154);
      iVar7 = (int4)(int2)*(xunknown4 *)(iVar9 + 0x158);
      *(xunknown4 *)(iVar9 + 0x154) = 0;
      if ((uVar4 & 1) == 0) {
        uVar13 = 0;
      }
      else {
        iVar12 = *(int8 *)(iVar12 + (int8)iVar7 * 0x2d0 + 0x28);
        if ((((*puRam000000011d480ab8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d480ac0 >> 3 & 1) != 0)) &&
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
          (*pcVar10)(xRam000000011d480b10,xRam000000011d480b08,0xcce,xRam000000011d480ac8,0);
        }
        iVar8 = func_0x00011dab2b40(0,axStack_6);
        if (iVar8 != 0) {
          if ((((*puRam000000011d480ab8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d480ac0 >> 2 & 1) != 0)) &&
             (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
            (*pcVar10)(xRam000000011d480b18,0xcd2,xRam000000011d480ae8,xRam000000011d480b08,0xcd2,xRam000000011d480ac8
                       ,iVar8);
          }
          goto joined_r0x00011d4806b4;
        }
        *(xunknown2 *)(iVar12 + 0x4a) = xStack_4;
        *(xunknown2 *)(iVar12 + 0x4c) = xStack_2;
        uVar13 = 1;
      }
      if ((uVar4 >> 1 & 1) != 0) {
        if ((((*puRam000000011d480ab8 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d480ac0 >> 3 & 1) == 0)) ||
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
          uVar13 = uVar13 | 2;
        }
        else {
          (*pcVar10)(xRam000000011d480b20,xRam000000011d480b08,0xcf3,xRam000000011d480ac8,0);
          uVar13 = uVar13 | 2;
        }
      }
      if ((uVar4 >> 2 & 1) != 0) {
        if ((((*puRam000000011d480ab8 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d480ac0 >> 3 & 1) == 0)) ||
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
          uVar13 = uVar13 | 4;
        }
        else {
          (*pcVar10)(xRam000000011d480b28,xRam000000011d480b08,0xcf9,xRam000000011d480ac8,0);
          uVar13 = uVar13 | 4;
        }
      }
      if ((uVar4 >> 3 & 1) != 0) {
        if ((((*puRam000000011d480ab8 & 1) == 0) || ((*(uint2 *)*pxRam000000011d480ac0 >> 2 & 1) == 0)) ||
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
          uVar13 = uVar13 | 8;
        }
        else {
          (*pcVar10)(xRam000000011d480b30,0xcff,xRam000000011d480ae8,xRam000000011d480b08,0xcff,xRam000000011d480ac8,0
                    );
          uVar13 = uVar13 | 8;
        }
      }
      if ((uVar4 >> 4 & 1) != 0) {
        if ((((*puRam000000011d480ab8 & 1) == 0) || ((*(uint2 *)*pxRam000000011d480ac0 >> 2 & 1) == 0)) ||
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
          uVar13 = uVar13 | 0x10;
        }
        else {
          (*pcVar10)(xRam000000011d480b38,0xd05,xRam000000011d480ae8,xRam000000011d480b08,0xd05,xRam000000011d480ac8,0
                    );
          uVar13 = uVar13 | 0x10;
        }
      }
      if ((uVar4 >> 5 & 1) != 0) {
        if ((((*puRam000000011d480ab8 & 1) == 0) || ((*(uint2 *)*pxRam000000011d480ac0 >> 2 & 1) == 0)) ||
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
          uVar13 = uVar13 | 0x20;
        }
        else {
          (*pcVar10)(xRam000000011d480b40,0xd0b,xRam000000011d480ae8,xRam000000011d480b08,0xd0b,xRam000000011d480ac8,0
                    );
          uVar13 = uVar13 | 0x20;
        }
      }
      if ((uVar4 >> 6 & 1) != 0) {
        if ((((*puRam000000011d480ab8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d480ac0 >> 2 & 1) != 0)) &&
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
          (*pcVar10)(xRam000000011d480b48,0xd11,xRam000000011d480ae8,xRam000000011d480b08,0xd11,xRam000000011d480ac8,0
                    );
        }
        uVar13 = uVar13 | 0x40;
      }
      pcVar11 = *(char **)(iRam000000011d480ae0 + (int8)iVar7 * 0x2d0 + 0x28);
      uVar1 = *pcVar11 != '\0' | 2;
      if (pcVar11[1] == '\0') {
        uVar1 = *pcVar11 != '\0';
      }
      uVar6 = (pcVar11[2] != '\0') << 2;
      uVar2 = uVar6 | 8;
      if (pcVar11[3] == '\0') {
        uVar2 = uVar6;
      }
      uVar5 = (pcVar11[4] != '\0') << 4;
      uVar6 = uVar5 | 0x20;
      if (pcVar11[5] == '\0') {
        uVar6 = uVar5;
      }
      uVar6 = uVar2 | uVar1 | uVar6;
      uVar1 = uVar6 | 0x40;
      if (pcVar11[6] == '\0') {
        uVar1 = uVar6;
      }
      if ((uVar13 & uVar1) != 0) {
        func_0x00011d40b260(iVar7,0x14,uVar13 & uVar1);
      }
    }
joined_r0x00011d4806b4:
    if ((uStack_c >> 8 & 1) != 0) {
      func_0x00011d47d020(*(xunknown2 *)(iRam000000011d480b50 + 0x10));
    }
  } while( true );
}
