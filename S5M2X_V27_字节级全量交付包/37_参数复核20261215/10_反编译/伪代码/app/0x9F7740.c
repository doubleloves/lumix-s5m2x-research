
void F_9F7740(xunknown4 param_1)

{
  uint4 uVar1;
  xunknown4 xVar2;
  uint1 uVar3;
  char cVar4;
  int8 iVar5;
  code *pcVar6;
  int8 iVar7;
  uint8 uVar8;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d42d998 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42d9a0 >> 3 & 1) != 0)) &&
     (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
    (*pcVar6)(xRam000000011d42d9b8,xRam000000011d42d9b0,0x1b11,xRam000000011d42d9a8,1);
  }
  iVar7 = iRam000000011d42d9c0 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar7 + 8) != 1) {
    if ((((*puRam000000011d42d998 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42d9a0 >> 2 & 1) != 0)) &&
       (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
      (*pcVar6)(xRam000000011d42d9d0,0x1b14,xRam000000011d42d9c8,xRam000000011d42d9b0,0x1b14,xRam000000011d42d9a8,
                param_1,*(xunknown4 *)(iVar7 + 8),1);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar2 = *(xunknown4 *)(iRam000000011d42d9d8 + 4);
  do {
    do {
      func_0x00011ca364bc(xVar2,0xffff,1,&uStack_4,0xffffffff);
      func_0x00011ca375a4(xVar2,~uStack_4);
      iVar7 = iRam000000011d42d9e0;
    } while ((int2)uStack_4 == 0);
    uVar8 = 0;
    do {
      func_0x00011d4287f0(*(xunknown2 *)(iVar7 + 0x348),1,uVar8,
                          *(xunknown4 *)(iVar7 + ((uint8)*(uint1 *)(iVar7 + 0x34c) * 0xd + uVar8 + 0x6a) * 4));
      iVar5 = iRam000000011d42d9e0;
      uVar1 = (int4)uVar8 + 1;
      uVar8 = (uint8)uVar1;
    } while (uVar1 != 7);
    uVar8 = 0;
    do {
      uVar1 = (int4)uVar8 + 1;
      func_0x00011d42a080(*(xunknown2 *)(iVar5 + 0x348),1,uVar8,
                          *(xunknown4 *)(iVar5 + ((uint8)*(uint1 *)(iVar5 + 0x34c) * 0xd + uVar8) * 4 + 0x1c4));
      uVar8 = (uint8)uVar1;
    } while (uVar1 != 4);
    func_0x00011d427ed0(*(xunknown2 *)(iVar5 + 0x348),1,
                        *(xunknown4 *)(iVar5 + (uint8)*(uint1 *)(iVar5 + 0x34c) * 0x34 + 0x1d4));
    if (*(int4 *)(*(int8 *)(iRam000000011d42d9c0 + (int8)*(int2 *)(iVar5 + 0x348) * 0x2d0 + 0x28) + 0x30) == 0) {
code_r0x00011d42d8f8:
      uVar8 = (uint8)*(uint1 *)(iVar5 + 0x34c);
    }
    else {
      uVar8 = (uint8)*(uint1 *)(iVar5 + 0x34c);
      if ((*(uint4 *)(iVar5 + uVar8 * 0x34 + 0x1d8) & 1) != 0) {
        func_0x00011d40b260((int8)*(int2 *)(iVar5 + 0x348),0xb,1);
        goto code_r0x00011d42d8f8;
      }
    }
    uVar1 = (int4)uVar8 + 1;
    uVar3 = *(uint1 *)(iRam000000011d42d9e0 + 0x34a);
    cVar4 = '\0';
    if (uVar3 != 0) {
      cVar4 = (char)(uVar1 / uVar3);
    }
    *(uint1 *)(iRam000000011d42d9e0 + 0x34c) = (char)uVar1 - cVar4 * uVar3;
  } while( true );
}
