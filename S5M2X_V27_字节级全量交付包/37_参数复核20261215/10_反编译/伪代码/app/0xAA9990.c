
void F_AA9990(xunknown4 param_1)

{
  uint4 uVar1;
  xunknown4 xVar2;
  uint1 uVar3;
  char cVar4;
  code *pcVar5;
  int8 iVar6;
  uint8 uVar7;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4dfbd8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4dfbe0 >> 3 & 1) != 0)) &&
     (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
    (*pcVar5)(xRam000000011d4dfbf8,xRam000000011d4dfbf0,0x18ad,xRam000000011d4dfbe8,0);
  }
  iVar6 = iRam000000011d4dfc00 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar6 + 8) != 0) {
    if ((((*puRam000000011d4dfbd8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4dfbe0 >> 2 & 1) != 0)) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011d4dfc10,0x18b0,xRam000000011d4dfc08,xRam000000011d4dfbf0,0x18b0,xRam000000011d4dfbe8,
                param_1,*(xunknown4 *)(iVar6 + 8),0);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar2 = *pxRam000000011d4dfc18;
  do {
    do {
      func_0x00011ca364bc(xVar2,0xffff,1,&uStack_4,0xffffffff);
      func_0x00011ca375a4(xVar2,~uStack_4);
      iVar6 = iRam000000011d4dfc20;
    } while ((int2)uStack_4 == 0);
    func_0x00011d4da3e0(*(xunknown2 *)(iRam000000011d4dfc20 + 0x1e0),0,0,
                        *(xunknown4 *)(iRam000000011d4dfc20 + (uint8)*(uint1 *)(iRam000000011d4dfc20 + 0x1e4) * 0x3c))
    ;
    func_0x00011d4da3e0(*(xunknown2 *)(iVar6 + 0x1e0),0,1,
                        *(xunknown4 *)(iVar6 + (uint8)*(uint1 *)(iVar6 + 0x1e4) * 0x3c + 4));
    uVar7 = 0;
    do {
      uVar1 = (int4)uVar7 + 1;
      func_0x00011d4daf80(*(xunknown2 *)(iVar6 + 0x1e0),0,uVar7,
                          *(xunknown4 *)(iVar6 + ((uint8)*(uint1 *)(iVar6 + 0x1e4) * 0xf + uVar7) * 4 + 8));
      uVar7 = (uint8)uVar1;
    } while (uVar1 != 10);
    func_0x00011d4da5e0(*(xunknown2 *)(iVar6 + 0x1e0),0,0,
                        *(xunknown4 *)(iVar6 + (uint8)*(uint1 *)(iVar6 + 0x1e4) * 0x3c + 0x30));
    func_0x00011d4da5e0(*(xunknown2 *)(iVar6 + 0x1e0),0,1,
                        *(xunknown4 *)(iVar6 + (uint8)*(uint1 *)(iVar6 + 0x1e4) * 0x3c + 0x34));
    func_0x00011d4d5a30(*(xunknown2 *)(iVar6 + 0x1e0),0,
                        *(xunknown4 *)(iVar6 + (uint8)*(uint1 *)(iVar6 + 0x1e4) * 0x3c + 0x38));
    uVar1 = *(uint1 *)(iVar6 + 0x1e4) + 1;
    uVar3 = *(uint1 *)(iVar6 + 0x1e2);
    cVar4 = '\0';
    if (uVar3 != 0) {
      cVar4 = (char)(uVar1 / uVar3);
    }
    *(uint1 *)(iVar6 + 0x1e4) = (char)uVar1 - cVar4 * uVar3;
  } while( true );
}
