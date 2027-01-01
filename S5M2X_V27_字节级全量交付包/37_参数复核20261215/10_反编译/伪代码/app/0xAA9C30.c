
void F_AA9C30(xunknown4 param_1)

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
  if ((((*puRam000000011d4dfe78 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4dfe80 >> 3 & 1) != 0)) &&
     (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
    (*pcVar5)(xRam000000011d4dfe98,xRam000000011d4dfe90,0x1954,xRam000000011d4dfe88,1);
  }
  iVar6 = iRam000000011d4dfea0 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar6 + 8) != 1) {
    if ((((*puRam000000011d4dfe78 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4dfe80 >> 2 & 1) != 0)) &&
       (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
      (*pcVar5)(xRam000000011d4dfeb0,0x1957,xRam000000011d4dfea8,xRam000000011d4dfe90,0x1957,xRam000000011d4dfe88,
                param_1,*(xunknown4 *)(iVar6 + 8),1);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar2 = *(xunknown4 *)(iRam000000011d4dfeb8 + 4);
  do {
    do {
      func_0x00011ca364bc(xVar2,0xffff,1,&uStack_4,0xffffffff);
      func_0x00011ca375a4(xVar2,~uStack_4);
      iVar6 = iRam000000011d4dfec0;
    } while ((int2)uStack_4 == 0);
    func_0x00011d4da3e0(*(xunknown2 *)(iRam000000011d4dfec0 + 0x3c8),1,0,
                        *(xunknown4 *)
                         (iRam000000011d4dfec0 + (uint8)*(uint1 *)(iRam000000011d4dfec0 + 0x3cc) * 0x3c + 0x1e8));
    func_0x00011d4da3e0(*(xunknown2 *)(iVar6 + 0x3c8),1,1,
                        *(xunknown4 *)(iVar6 + (uint8)*(uint1 *)(iVar6 + 0x3cc) * 0x3c + 0x1ec));
    uVar7 = 0;
    do {
      uVar1 = (int4)uVar7 + 1;
      func_0x00011d4daf80(*(xunknown2 *)(iVar6 + 0x3c8),1,uVar7,
                          *(xunknown4 *)(iVar6 + ((uint8)*(uint1 *)(iVar6 + 0x3cc) * 0xf + uVar7) * 4 + 0x1f0));
      uVar7 = (uint8)uVar1;
    } while (uVar1 != 10);
    func_0x00011d4da5e0(*(xunknown2 *)(iVar6 + 0x3c8),1,0,
                        *(xunknown4 *)(iVar6 + (uint8)*(uint1 *)(iVar6 + 0x3cc) * 0x3c + 0x218));
    func_0x00011d4da5e0(*(xunknown2 *)(iVar6 + 0x3c8),1,1,
                        *(xunknown4 *)(iVar6 + (uint8)*(uint1 *)(iVar6 + 0x3cc) * 0x3c + 0x21c));
    func_0x00011d4d5a30(*(xunknown2 *)(iVar6 + 0x3c8),1,
                        *(xunknown4 *)(iVar6 + (uint8)*(uint1 *)(iVar6 + 0x3cc) * 0x3c + 0x220));
    uVar1 = *(uint1 *)(iVar6 + 0x3cc) + 1;
    uVar3 = *(uint1 *)(iVar6 + 0x3ca);
    cVar4 = '\0';
    if (uVar3 != 0) {
      cVar4 = (char)(uVar1 / uVar3);
    }
    *(uint1 *)(iVar6 + 0x3cc) = (char)uVar1 - cVar4 * uVar3;
  } while( true );
}
