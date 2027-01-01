
void F_A38DB0(void)

{
  uint1 uVar1;
  int8 iVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  uint1 uVar6;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  iVar2 = iRam000000011d46efc8;
  do {
    do {
      iVar3 = func_0x00011ca363ec(*(xunknown4 *)(iVar2 + 8),aiStack_c);
    } while (iVar3 < 1);
    if ((((*puRam000000011d46efd0 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46efd8 >> 3 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d46eff8,xRam000000011d46eff0,0x13b8,xRam000000011d46efe8,2,*(xunknown4 *)(iVar2 + 8),
                (int8)aiStack_c[0],(int8)*(int2 *)(iRam000000011d46efe0 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,
                iVar3);
    }
    iVar5 = (int8)aiStack_c[0] * 0x2d0;
    iVar3 = *(int4 *)(iRam000000011d46efe0 + iVar5);
    uVar1 = *(uint1 *)(iRam000000011d46efe0 + iVar5 + 8);
    if (iVar3 == 0xb) {
      uVar6 = uVar1 * '\x02';
      if ((uVar1 & 0x7f) != 1) goto code_r0x00011d46ef0c;
    }
    else {
      uVar6 = uVar1 * '\x02' + 1;
      if (iVar3 != 0xc) {
        uVar6 = uVar1;
      }
      if (uVar6 != 2) {
code_r0x00011d46ef0c:
        if ((((*puRam000000011d46efd0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46efd8 >> 2 & 1) != 0)) &&
           (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
          (*pcVar4)(xRam000000011d46f008,0x13bd,xRam000000011d46f000,xRam000000011d46eff0,0x13bd,xRam000000011d46efe8,
                    (int8)aiStack_c[0],2,uVar6);
        }
        goto code_r0x00011d46eee0;
      }
    }
    if (iStack_8 == 3) goto code_r0x00011d46eee0;
    iVar3 = F_A32720((int8)aiStack_c[0]);
  } while (iVar3 == 0);
  if ((((*puRam000000011d46efd0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d46efd8 >> 2 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d46f010,0x13cd,xRam000000011d46f000,xRam000000011d46eff0,0x13cd,xRam000000011d46efe8,
              *(xunknown4 *)(iRam000000011d46efe0 + (int8)aiStack_c[0] * 0x2d0 + 8),uVar6);
  }
code_r0x00011d46eee0:
  func_0x00011ca36de4();
  return;
}
