
void F_A822A0(void)

{
  uint4 uVar1;
  xunknown4 *pxVar2;
  int4 iVar3;
  code *pcVar4;
  uint4 uVar5;
  int2 *piVar6;
  int4 iVar7;
  uint4 uStack_4;
  
  uStack_4 = 0;
  pxVar2 = pxRam000000011d4b8448;
  if ((((*puRam000000011d4b8420 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4b8428 >> 3 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pxVar2 = pxRam000000011d4b8448, pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d4b8440,xRam000000011d4b8438,0x183e,xRam000000011d4b8430);
    pxVar2 = pxRam000000011d4b8448;
  }
code_r0x00011d4b8308:
  iVar7 = 0;
  func_0x00011ca364bc(*pxVar2,3,1,&uStack_4,0xffffffff);
  uVar5 = 1;
  uVar1 = uStack_4 & 1;
  uStack_4 = uStack_4 & 3;
  do {
    if (uVar1 != 0) {
      func_0x00011ca375a4(*pxRam000000011d4b8448,~uVar5);
      iVar3 = 0;
      piVar6 = piRam000000011d4b8450;
      do {
        if (iVar7 == *piVar6) {
          if (*(int2 *)(iRam000000011d4b8458 + (int8)iVar3 * 2 + 0x21c) != -1) goto code_r0x00011d4b833c;
          break;
        }
        iVar3 = iVar3 + 1;
        piVar6 = piVar6 + 1;
      } while (iVar3 != 5);
      if ((((*puRam000000011d4b8420 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4b8428 >> 2 & 1) != 0)) &&
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
        (*pcVar4)(xRam000000011d4b8470,0x1b4b,xRam000000011d4b8468,xRam000000011d4b8460,0x1b4b,xRam000000011d4b8430,
                  iVar7);
      }
    }
code_r0x00011d4b833c:
    if (iVar7 != 0) goto code_r0x00011d4b8308;
    iVar7 = 1;
    uVar5 = 2;
    uVar1 = uStack_4 & 2;
  } while( true );
}
