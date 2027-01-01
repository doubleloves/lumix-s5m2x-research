
void F_A4AB60(xunknown4 param_1)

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
  if ((((*puRam000000011d481150 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d481158 >> 3 & 1) != 0)) &&
     (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
    (*pcVar10)(xRam000000011d481170,xRam000000011d481168,0xbe9,xRam000000011d481160,1);
  }
  iVar12 = iRam000000011d481178 + (int8)(int2)param_1 * 0x2d0;
  if (((*(int4 *)(iVar12 + 8) != 1) && ((*puRam000000011d481150 & 1) != 0)) &&
     (((*(uint2 *)*pxRam000000011d481158 >> 2 & 1) != 0 &&
      (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)))) {
    (*pcVar10)(xRam000000011d481188,0xbef,xRam000000011d481180,xRam000000011d481168,0xbef,xRam000000011d481160,param_1
               ,*(xunknown4 *)(iVar12 + 8),1);
  }
  xVar3 = *(xunknown4 *)(iRam000000011d481190 + 4);
  do {
    func_0x00011ca364bc(xVar3,0x101,1,&uStack_c,0xffffffff);
    func_0x00011ca375a4(xVar3,~uStack_c);
    iVar12 = iRam000000011d481178;
    if ((uStack_c & 1) != 0) {
      iVar9 = iRam000000011d481178 + (int8)*(int4 *)(iRam000000011d481198 + 4) * 0x2d0;
      uVar4 = *(uint4 *)(iVar9 + 0x154);
      iVar7 = (int4)(int2)*(xunknown4 *)(iVar9 + 0x158);
      uVar13 = 0;
      *(xunknown4 *)(iVar9 + 0x154) = 0;
      if ((uVar4 >> 8 & 1) != 0) {
        iVar12 = *(int8 *)(iVar12 + (int8)iVar7 * 0x2d0 + 0x28);
        if ((((*puRam000000011d481150 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d481158 >> 3 & 1) != 0)) &&
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
          (*pcVar10)(xRam000000011d4811a8,xRam000000011d4811a0,0xd21,xRam000000011d481160,1);
        }
        iVar8 = func_0x00011dab2b40(1,axStack_6);
        if (iVar8 != 0) {
          if ((((*puRam000000011d481150 & 1) != 0) && ((*(uint2 *)*pxRam000000011d481158 >> 2 & 1) != 0)) &&
             (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
            (*pcVar10)(xRam000000011d4811b0,0xd25,xRam000000011d481180,xRam000000011d4811a0,0xd25,xRam000000011d481160
                       ,iVar8);
          }
          goto joined_r0x00011d480d0c;
        }
        *(xunknown2 *)(iVar12 + 0x4a) = xStack_4;
        *(xunknown2 *)(iVar12 + 0x4c) = xStack_2;
        iVar8 = func_0x00011d417a80(iVar7);
        if ((((iVar8 != 0) && ((*puRam000000011d481150 & 1) != 0)) &&
            ((*(uint2 *)*pxRam000000011d481158 >> 2 & 1) != 0)) &&
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
          (*pcVar10)(xRam000000011d4811b8,0xd46,xRam000000011d481180,xRam000000011d4811a0,0xd46,xRam000000011d481160,1
                    );
        }
        uVar13 = 1;
      }
      if ((uVar4 >> 9 & 1) != 0) {
        if ((((*puRam000000011d481150 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d481158 >> 3 & 1) == 0)) ||
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
          uVar13 = uVar13 | 2;
        }
        else {
          (*pcVar10)(xRam000000011d4811c0,xRam000000011d4811a0,0xd4c,xRam000000011d481160,1);
          uVar13 = uVar13 | 2;
        }
      }
      if ((uVar4 >> 10 & 1) != 0) {
        if ((((*puRam000000011d481150 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d481158 >> 3 & 1) == 0)) ||
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
          uVar13 = uVar13 | 4;
        }
        else {
          (*pcVar10)(xRam000000011d4811c8,xRam000000011d4811a0,0xd52,xRam000000011d481160,1);
          uVar13 = uVar13 | 4;
        }
      }
      if ((uVar4 >> 0xb & 1) != 0) {
        if ((((*puRam000000011d481150 & 1) == 0) || ((*(uint2 *)*pxRam000000011d481158 >> 2 & 1) == 0)) ||
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
          uVar13 = uVar13 | 8;
        }
        else {
          (*pcVar10)(xRam000000011d4811d0,0xd58,xRam000000011d481180,xRam000000011d4811a0,0xd58,xRam000000011d481160,1
                    );
          uVar13 = uVar13 | 8;
        }
      }
      if ((uVar4 >> 0xc & 1) != 0) {
        if ((((*puRam000000011d481150 & 1) == 0) || ((*(uint2 *)*pxRam000000011d481158 >> 2 & 1) == 0)) ||
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
          uVar13 = uVar13 | 0x10;
        }
        else {
          (*pcVar10)(xRam000000011d4811d8,0xd5e,xRam000000011d481180,xRam000000011d4811a0,0xd5e,xRam000000011d481160,1
                    );
          uVar13 = uVar13 | 0x10;
        }
      }
      if ((uVar4 >> 0xd & 1) != 0) {
        if ((((*puRam000000011d481150 & 1) == 0) || ((*(uint2 *)*pxRam000000011d481158 >> 2 & 1) == 0)) ||
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 == (code *)0x0)) {
          uVar13 = uVar13 | 0x20;
        }
        else {
          (*pcVar10)(xRam000000011d4811e0,0xd64,xRam000000011d481180,xRam000000011d4811a0,0xd64,xRam000000011d481160,1
                    );
          uVar13 = uVar13 | 0x20;
        }
      }
      if ((uVar4 >> 0xe & 1) != 0) {
        if ((((*puRam000000011d481150 & 1) != 0) && ((*(uint2 *)*pxRam000000011d481158 >> 2 & 1) != 0)) &&
           (pcVar10 = (code *)func_0x00011ca368dc(), pcVar10 != (code *)0x0)) {
          (*pcVar10)(xRam000000011d4811e8,0xd6a,xRam000000011d481180,xRam000000011d4811a0,0xd6a,xRam000000011d481160,1
                    );
        }
        uVar13 = uVar13 | 0x40;
      }
      pcVar11 = *(char **)(iRam000000011d481178 + (int8)iVar7 * 0x2d0 + 0x28);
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
      uVar6 = uVar6 | uVar2 | uVar1;
      uVar1 = uVar6 | 0x40;
      if (pcVar11[6] == '\0') {
        uVar1 = uVar6;
      }
      if ((uVar1 & uVar13) != 0) {
        func_0x00011d40b260(iVar7,0x14,uVar1 & uVar13);
      }
    }
joined_r0x00011d480d0c:
    if ((uStack_c >> 8 & 1) != 0) {
      func_0x00011d47d020(*(xunknown2 *)(iRam000000011d4811f0 + 0x28));
    }
  } while( true );
}
