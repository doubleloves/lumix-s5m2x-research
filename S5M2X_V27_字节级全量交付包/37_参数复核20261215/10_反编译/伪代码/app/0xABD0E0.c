
void F_ABD0E0(void)

{
  int8 iVar1;
  int8 *piVar2;
  uint4 uVar3;
  int4 iVar4;
  xunknown1 xVar5;
  uint4 uVar6;
  bool bVar7;
  xunknown8 xVar8;
  xunknown8 xVar9;
  int8 iVar10;
  uint4 uVar11;
  int8 iVar12;
  uint4 uStack_18;
  uint4 uStack_14;
  uint4 uStack_10;
  int4 iStack_c;
  char cStack_8;
  
code_r0x00011d4f3110:
  uVar11 = *puRam000000011d4f3388;
  do {
    if (uVar11 == 0) {
      func_0x00011ca374e4(0xffffffff);
    }
    uVar11 = 0;
    bVar7 = true;
    do {
      xVar8 = xRam000000011d4f33a8;
      uVar3 = uVar11 & 0xff;
      uVar6 = 1 << (uint8)(uVar11 & 0x1f);
      if (((uVar6 & *puRam000000011d4f3388) != 0) && ((uVar6 & *puRam000000011d4f3390) != 0)) {
        iVar10 = (int8)(int4)uVar11;
        iVar12 = iVar10 * 0x18;
        if (*(int4 *)(iRam000000011d4f3398 + iVar12 + 0x10) == 0) {
          do {
            xVar9 = func_0x00011ca363ac(xVar8);
            piVar2 = (int8 *)(iRam000000011d4f33b0 + iVar10 * 0x20);
            iStack_c = (int4)((uint8)piVar2[2] >> 0x20);
            if (iStack_c == 0) {
              func_0x00011ca379dc(xVar8);
              func_0x00011ca368cc(xVar9);
              goto code_r0x00011d4f326c;
            }
            cStack_8 = (char)piVar2[3];
            uStack_14 = (uint4)((uint8)piVar2[1] >> 0x20);
            uStack_10 = (uint4)piVar2[2];
            if (cStack_8 == '\x01' && uStack_14 <= uStack_10) {
              func_0x00011ca379dc(xVar8);
              func_0x00011ca368cc(xVar9);
              if (*piRam000000011d4f33a0 != 0) {
                (*(code *)*piRam000000011d4f33a0)(uVar3,4);
              }
              *puRam000000011d4f3390 = *puRam000000011d4f3390 & (uVar6 ^ 0xffffffff);
              *(xunknown4 *)(iRam000000011d4f3398 + iVar10 * 0x18 + 0x10) = 0;
              goto code_r0x00011d4f326c;
            }
            uStack_18 = (uint4)piVar2[1];
            xVar5 = *(xunknown1 *)(*piVar2 + (uint8)uStack_14);
            uStack_14 = uStack_14 + 1;
            if (uStack_18 <= uStack_14) {
              uStack_14 = uStack_14 - uStack_18;
              cStack_8 = cStack_8 + -1;
            }
            iVar1 = iRam000000011d4f33b0 + iVar10 * 0x20;
            *(uint4 *)(iVar1 + 0xc) = uStack_14;
            *(uint4 *)(iVar1 + 0x10) = uStack_10;
            *(int4 *)(iVar1 + 0x14) = iStack_c + -1;
            *(char *)(iVar1 + 0x18) = cStack_8;
            func_0x00011ca379dc(xRam000000011d4f33a8);
            func_0x00011ca368cc(xVar9);
            iVar1 = iRam000000011d4f3398 + iVar12;
            iVar4 = *(int4 *)(iVar1 + 0xc);
            *(xunknown1 *)(*(int8 *)(iRam000000011d4f3398 + iVar12) + (int8)iVar4) = xVar5;
            iVar4 = iVar4 + 1;
            *(int4 *)(iVar1 + 0xc) = iVar4;
          } while (iVar4 != *(int4 *)(iVar1 + 8));
          if (*piRam000000011d4f33a0 != 0) {
            (*(code *)*piRam000000011d4f33a0)(uVar3,0);
          }
          *puRam000000011d4f3390 = *puRam000000011d4f3390 & (uVar6 ^ 0xffffffff);
          bVar7 = false;
        }
        else {
          if (*piRam000000011d4f33a0 != 0) {
            (*(code *)*piRam000000011d4f33a0)(uVar3);
          }
          iVar12 = iRam000000011d4f3398;
          *puRam000000011d4f3390 = *puRam000000011d4f3390 & (uVar6 ^ 0xffffffff);
          *(xunknown4 *)(iVar12 + iVar10 * 0x18 + 0x10) = 0;
          bVar7 = false;
        }
      }
code_r0x00011d4f326c:
      uVar11 = uVar11 + 1;
    } while (uVar11 != 9);
    if (!bVar7) goto code_r0x00011d4f3110;
    func_0x00011ca3688c(0x19);
    uVar11 = *puRam000000011d4f3388;
  } while( true );
}
