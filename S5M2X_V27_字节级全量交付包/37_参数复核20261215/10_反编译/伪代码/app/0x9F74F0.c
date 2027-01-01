
void F_9F74F0(xunknown4 param_1)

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
  if ((((*puRam000000011d42d6f0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42d6f8 >> 3 & 1) != 0)) &&
     (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
    (*pcVar6)(xRam000000011d42d710,xRam000000011d42d708,0x1a7c,xRam000000011d42d700,0);
  }
  iVar7 = iRam000000011d42d718 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar7 + 8) != 0) {
    if ((((*puRam000000011d42d6f0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42d6f8 >> 2 & 1) != 0)) &&
       (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
      (*pcVar6)(xRam000000011d42d728,0x1a7f,xRam000000011d42d720,xRam000000011d42d708,0x1a7f,xRam000000011d42d700,
                param_1,*(xunknown4 *)(iVar7 + 8),0);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar2 = *pxRam000000011d42d730;
  do {
    do {
      func_0x00011ca364bc(xVar2,0xffff,1,&uStack_4,0xffffffff);
      func_0x00011ca375a4(xVar2,~uStack_4);
      iVar7 = iRam000000011d42d738;
    } while ((int2)uStack_4 == 0);
    uVar8 = 0;
    do {
      func_0x00011d4287f0(*(xunknown2 *)(iVar7 + 0x1a0),0,uVar8,
                          *(xunknown4 *)(iVar7 + ((uint8)*(uint1 *)(iVar7 + 0x1a4) * 0xd + uVar8) * 4));
      iVar5 = iRam000000011d42d738;
      uVar1 = (int4)uVar8 + 1;
      uVar8 = (uint8)uVar1;
    } while (uVar1 != 7);
    uVar8 = 0;
    do {
      uVar1 = (int4)uVar8 + 1;
      func_0x00011d42a080(*(xunknown2 *)(iVar5 + 0x1a0),0,uVar8,
                          *(xunknown4 *)(iVar5 + ((uint8)*(uint1 *)(iVar5 + 0x1a4) * 0xd + uVar8) * 4 + 0x1c));
      uVar8 = (uint8)uVar1;
    } while (uVar1 != 4);
    func_0x00011d427ed0(*(xunknown2 *)(iVar5 + 0x1a0),0,
                        *(xunknown4 *)(iVar5 + (uint8)*(uint1 *)(iVar5 + 0x1a4) * 0x34 + 0x2c));
    uVar1 = *(uint1 *)(iVar5 + 0x1a4) + 1;
    uVar3 = *(uint1 *)(iVar5 + 0x1a2);
    cVar4 = '\0';
    if (uVar3 != 0) {
      cVar4 = (char)(uVar1 / uVar3);
    }
    *(uint1 *)(iVar5 + 0x1a4) = (char)uVar1 - cVar4 * uVar3;
  } while( true );
}
