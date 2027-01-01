
void F_A388E0(void)

{
  uint1 uVar1;
  uint1 uVar2;
  uint1 uVar3;
  xunknown4 *pxVar4;
  int4 iVar5;
  code *pcVar6;
  int8 iVar7;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  pxVar4 = pxRam000000011d46eaf0;
  do {
    do {
      iVar5 = func_0x00011ca363ec(*pxVar4,aiStack_c);
    } while (iVar5 < 1);
    if ((((*puRam000000011d46eaf8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46eb00 >> 3 & 1) != 0)) &&
       (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
      (*pcVar6)(xRam000000011d46eb20,xRam000000011d46eb18,0x1329,xRam000000011d46eb10,0,*pxVar4,(int8)aiStack_c[0],
                (int8)*(int2 *)(iRam000000011d46eb08 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,iVar5);
    }
    iVar7 = (int8)aiStack_c[0] * 0x2d0;
    iVar5 = *(int4 *)(iRam000000011d46eb08 + iVar7);
    uVar2 = *(uint1 *)(iRam000000011d46eb08 + iVar7 + 8);
    if (iVar5 == 0xb) {
      uVar1 = uVar2 << 1;
      uVar3 = uVar2 & 0x7f;
    }
    else {
      uVar1 = uVar2 * '\x02' + 1;
      uVar3 = uVar1;
      if (iVar5 != 0xc) {
        uVar1 = uVar2;
        uVar3 = uVar2;
      }
    }
    if (uVar3 != 0) {
      if ((((*puRam000000011d46eaf8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46eb00 >> 2 & 1) != 0)) &&
         (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
        (*pcVar6)(xRam000000011d46eb30,0x132e,xRam000000011d46eb28,xRam000000011d46eb18,0x132e,xRam000000011d46eb10,
                  (int8)aiStack_c[0],0,uVar1);
      }
      goto code_r0x00011d46ea0c;
    }
    if (iStack_8 == 3) goto code_r0x00011d46ea0c;
    iVar5 = F_A32720((int8)aiStack_c[0]);
  } while (iVar5 == 0);
  if ((((*puRam000000011d46eaf8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46eb00 >> 2 & 1) != 0)) &&
     (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
    (*pcVar6)(xRam000000011d46eb38,0x133e,xRam000000011d46eb28,xRam000000011d46eb18,0x133e,xRam000000011d46eb10,
              *(xunknown4 *)(iRam000000011d46eb08 + (int8)aiStack_c[0] * 0x2d0 + 8),0);
  }
code_r0x00011d46ea0c:
  func_0x00011ca36de4();
  return;
}
