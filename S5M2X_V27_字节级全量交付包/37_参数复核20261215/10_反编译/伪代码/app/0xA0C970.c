
void F_A0C970(void)

{
  int8 iVar1;
  int8 iVar2;
  int4 iVar3;
  code *pcVar4;
  int8 iVar5;
  int2 aiStack_c [2];
  int4 iStack_8;
  
  iVar2 = iRam000000011d442b70;
  do {
    do {
      iVar3 = func_0x00011ca363ec(*(xunknown4 *)(iVar2 + 0xc),aiStack_c);
    } while (iVar3 < 1);
    if ((((*puRam000000011d442b78 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d442b80 >> 3 & 1) == 0)) ||
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d442b88 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d442b88;
    }
    else {
      (*pcVar4)(xRam000000011d442ba0,xRam000000011d442b98,0x9db,xRam000000011d442b90,3,*(xunknown4 *)(iVar2 + 0xc),
                (int8)aiStack_c[0],(int8)*(int2 *)(iRam000000011d442b88 + (int8)aiStack_c[0] * 0x2d0 + 4),iStack_8,
                iVar3);
      iVar5 = (int8)aiStack_c[0];
      iVar3 = *(int4 *)(iRam000000011d442b88 + iVar5 * 0x2d0 + 8);
      iVar1 = iRam000000011d442b88;
    }
    iRam000000011d442b88 = iVar1;
    if (iVar3 != 3) {
      if ((((*puRam000000011d442b78 & 1) != 0) && ((*(uint2 *)*pxRam000000011d442b80 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d442bb0,0x9de,xRam000000011d442ba8,xRam000000011d442b98,0x9de,xRam000000011d442b90,
                  (int8)aiStack_c[0],*(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),3);
      }
      goto code_r0x00011d442a74;
    }
    if (iStack_8 == 3) goto code_r0x00011d442a74;
    iVar3 = func_0x00011d43c730(iVar5);
  } while (iVar3 == 0);
  if ((((*puRam000000011d442b78 & 1) != 0) && ((*(uint2 *)*pxRam000000011d442b80 >> 2 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d442bb8,0x9ea,xRam000000011d442ba8,xRam000000011d442b98,0x9ea,xRam000000011d442b90,
              *(xunknown4 *)(iVar1 + (int8)aiStack_c[0] * 0x2d0 + 8),3);
  }
code_r0x00011d442a74:
  func_0x00011ca36de4();
  return;
}
