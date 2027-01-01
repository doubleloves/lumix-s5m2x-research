
void F_AB5190(int2 param_1)

{
  uint4 uVar1;
  uint2 uVar2;
  int8 iVar3;
  int8 iVar4;
  int4 iVar5;
  code *pcVar6;
  uint8 uVar7;
  int8 iVar8;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  iVar4 = iRam000000011d4eb540;
  iVar8 = (int8)param_1 * 0x2d0;
  uVar1 = *(uint4 *)(iRam000000011d4eb538 + iVar8 + 8);
  uVar7 = (uint8)uVar1;
code_r0x00011d4eb1e0:
  iVar5 = func_0x00011ca363ec(*(xunknown4 *)(iVar4 + uVar7 * 4),aiStack_c);
  while (0 < iVar5) {
    if ((((*puRam000000011d4eb548 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4eb550 >> 3 & 1) != 0)) &&
       (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
      (*pcVar6)(xRam000000011d4eb568,xRam000000011d4eb560,0xef1,xRam000000011d4eb558,uVar1,
                *(xunknown4 *)(iVar4 + uVar7 * 4),(int8)aiStack_c[0],
                (int8)*(int2 *)(iRam000000011d4eb538 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,iVar5);
    }
    iVar3 = iRam000000011d4eb538;
    if (*(uint4 *)(iRam000000011d4eb538 + (int8)aiStack_c[0] * 0x2d0 + 8) != uVar1) {
      uVar2 = *(uint2 *)*pxRam000000011d4eb550;
      if ((*puRam000000011d4eb548 & 1) != 0) {
        if ((uVar2 & 4) == 0) goto joined_r0x00011d4eb254;
        pcVar6 = (code *)func_0x00011ca368dc();
        if (pcVar6 != (code *)0x0) {
          (*pcVar6)(xRam000000011d4eb578,0xef4,xRam000000011d4eb570,xRam000000011d4eb560,0xef4,xRam000000011d4eb558,
                    (int8)aiStack_c[0],*(xunknown4 *)(iVar3 + (int8)aiStack_c[0] * 0x2d0 + 8),uVar1);
        }
        uVar2 = *(uint2 *)*pxRam000000011d4eb550;
      }
      if (((uVar2 & 4) != 0) && (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
        (*pcVar6)(xRam000000011d4eb588,0xef5,xRam000000011d4eb570,xRam000000011d4eb580,0xef5,
                  *(xunknown4 *)(iRam000000011d4eb538 + iVar8 + 8),uVar1);
      }
    }
joined_r0x00011d4eb254:
    if (iStack_8 == 3) {
      func_0x00011ca36de4();
      return;
    }
    iVar5 = func_0x00011d4e6760(aiStack_c[0]);
    if (iVar5 == 0) goto code_r0x00011d4eb1e0;
    uVar2 = *(uint2 *)*pxRam000000011d4eb550;
    if (((*puRam000000011d4eb548 >> 2 & 1) != 0) && ((uVar2 >> 3 & 1) != 0)) {
      pcVar6 = (code *)func_0x00011ca368dc();
      if (pcVar6 != (code *)0x0) {
        (*pcVar6)(xRam000000011d4eb590,xRam000000011d4eb560,0xf1f,xRam000000011d4eb558,
                  (int8)*(int2 *)(iRam000000011d4eb538 + iVar8 + 4),uVar1);
      }
      uVar2 = *(uint2 *)*pxRam000000011d4eb550;
    }
    if (((uVar2 >> 2 & 1) == 0) || (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 == (code *)0x0))
    goto code_r0x00011d4eb1e0;
    (*pcVar6)(xRam000000011d4eb598,0xf20,xRam000000011d4eb570,xRam000000011d4eb580,0xf20,
              *(xunknown4 *)(iRam000000011d4eb538 + iVar8 + 8),iVar5);
    iVar5 = func_0x00011ca363ec(*(xunknown4 *)(iVar4 + uVar7 * 4),aiStack_c);
  }
  uVar2 = *(uint2 *)*pxRam000000011d4eb550;
  if ((*puRam000000011d4eb548 & 1) != 0) goto code_r0x00011d4eb2fc;
  goto code_r0x00011d4eb368;
code_r0x00011d4eb2fc:
  if ((uVar2 & 4) != 0) {
    pcVar6 = (code *)func_0x00011ca368dc();
    if (pcVar6 != (code *)0x0) {
      (*pcVar6)(xRam000000011d4eb5a0,0xf26,xRam000000011d4eb570,xRam000000011d4eb560,0xf26,xRam000000011d4eb558,
                (int8)*(int2 *)(iRam000000011d4eb538 + iVar8 + 4),uVar1,iVar5);
    }
    uVar2 = *(uint2 *)*pxRam000000011d4eb550;
code_r0x00011d4eb368:
    if (((uVar2 & 4) != 0) && (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
      (*pcVar6)(xRam000000011d4eb5a8,0xf27,xRam000000011d4eb570,xRam000000011d4eb580,0xf27,
                *(xunknown4 *)(iRam000000011d4eb538 + iVar8 + 8),iVar5);
    }
  }
  goto code_r0x00011d4eb1e0;
}
