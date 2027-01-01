
void F_A2C5A0(xunknown4 param_1)

{
  uint1 uVar1;
  uint1 uVar2;
  xunknown4 xVar3;
  uint4 uVar4;
  int4 iVar5;
  char *pcVar6;
  code *pcVar7;
  int8 iVar8;
  uint8 uVar9;
  uint1 uVar10;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d462978 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d462980 >> 3 & 1) != 0)) &&
     (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
    (*pcVar7)(xRam000000011d462998,xRam000000011d462990,0xb75,xRam000000011d462988);
  }
  iVar8 = iRam000000011d4629a0 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar8 + 8) != 0) {
    if ((((*puRam000000011d462978 & 1) != 0) && ((*(uint2 *)*pxRam000000011d462980 >> 2 & 1) != 0)) &&
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011d4629b0,0xb7b,xRam000000011d4629a8,xRam000000011d462990,0xb7b,xRam000000011d462988,
                param_1,*(xunknown4 *)(iVar8 + 8),0);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar3 = *pxRam000000011d4629b8;
  do {
    while( true ) {
      do {
        func_0x00011ca364bc(xVar3,0x100,1,&uStack_4,0xffffffff);
        func_0x00011ca375a4(xVar3,~uStack_4);
      } while ((uStack_4 >> 8 & 1) == 0);
      uVar9 = (uint8)*piRam000000011d4629c0;
      iVar8 = iRam000000011d4629a0 + uVar9 * 0x2d0;
      uVar4 = *(uint4 *)(iVar8 + 0x154);
      *(xunknown4 *)(iVar8 + 0x154) = 0;
      if ((uVar4 & 1) != 0) break;
      uVar10 = 0;
code_r0x00011d46274c:
      if ((uVar4 >> 1 & 1) != 0) {
        if ((((*puRam000000011d462978 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d462980 >> 3 & 1) == 0)) ||
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 == (code *)0x0)) {
          uVar10 = uVar10 | 2;
        }
        else {
          (*pcVar7)(xRam000000011d4629e8,xRam000000011d4629c8,0xc02,xRam000000011d462988,0);
          uVar10 = uVar10 | 2;
        }
      }
      if ((uVar4 >> 2 & 1) != 0) {
        if ((((*puRam000000011d462978 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d462980 >> 3 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d4629f0,xRam000000011d4629c8,0xc08,xRam000000011d462988,0);
        }
        uVar10 = uVar10 | 4;
      }
      pcVar6 = *(char **)(iRam000000011d4629a0 + uVar9 * 0x2d0 + 0x28);
      uVar1 = *pcVar6 != '\0' | 2;
      if (pcVar6[1] == '\0') {
        uVar1 = *pcVar6 != '\0';
      }
      uVar2 = uVar1 | 4;
      if (pcVar6[2] == '\0') {
        uVar2 = uVar1;
      }
      if ((uVar10 & uVar2) != 0) {
        func_0x00011d40b260(uVar9 & 0xffffffff,0x11,uVar10 & uVar2);
      }
    }
    if ((((*puRam000000011d462978 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d462980 >> 3 & 1) != 0)) &&
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011d4629d0,xRam000000011d4629c8,0xbf0,xRam000000011d462988,0);
    }
    iVar5 = func_0x00011d45ed70(uVar9 & 0xffffffff,0);
    if (iVar5 == 0) {
      iVar5 = func_0x00011d417a80(uVar9 & 0xffffffff);
      if (((iVar5 == 0) || ((*puRam000000011d462978 & 1) == 0)) ||
         (((*(uint2 *)*pxRam000000011d462980 >> 2 & 1) == 0 ||
          (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 == (code *)0x0)))) {
        uVar10 = 1;
      }
      else {
        (*pcVar7)(xRam000000011d4629e0,0xbfc,xRam000000011d4629a8,xRam000000011d4629c8,0xbfc,xRam000000011d462988,0);
        uVar10 = 1;
      }
      goto code_r0x00011d46274c;
    }
    if ((((*puRam000000011d462978 & 1) != 0) && ((*(uint2 *)*pxRam000000011d462980 >> 2 & 1) != 0)) &&
       (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011d4629d8,0xbf5,xRam000000011d4629a8,xRam000000011d4629c8,0xbf5,xRam000000011d462988,
                (int8)*(int2 *)(iRam000000011d4629a0 + uVar9 * 0x2d0 + 4));
    }
  } while( true );
}
