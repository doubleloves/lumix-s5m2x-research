
/* WARNING: Removing unreachable block (ram,0x00011ce1af9c) */

void F_5E2E30(void)

{
  bool bVar1;
  char *pcVar2;
  uint1 *puVar3;
  int8 iVar4;
  int8 iVar5;
  xunknown1 xVar6;
  char cVar7;
  uint1 uVar8;
  uint1 uVar9;
  xunknown4 xVar10;
  xunknown1 xStack_2;
  xunknown1 xStack_1;
  
  xVar6 = func_0x00011d00da70();
  iVar5 = iRam000000011d019048;
  *(xunknown1 *)(iRam000000011d019048 + 0x5ae8) = xVar6;
  iVar4 = iRam000000011d019050;
  uVar9 = *(uint1 *)(iRam000000011d019050 + 0xfae0) & 1;
  cVar7 = func_0x00011d018d40();
  if (cVar7 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar5 + 0x5914) = *(uint1 *)(iVar5 + 0x5914) & 0xfe | uVar9;
  uVar9 = *(uint1 *)(iVar4 + 0x10289);
  cVar7 = func_0x00011d018d40();
  if (cVar7 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar5 + 0x60bd) = uVar9;
  if (*(char *)(iVar5 + 0x1cb9) != '\x02') {
    uVar9 = *(uint1 *)(iVar5 + 0x5914) & 1;
  }
  *(uint1 *)(iRam000000011d019048 + 0x1cb8) = uVar9;
  iVar5 = iRam000000011d019048;
  uVar8 = *(uint1 *)(iRam000000011d019050 + 0x10018);
  if (uVar9 == 0 && uVar8 < 0xb) {
    uVar9 = 1;
    if ((1L << ((uint8)uVar8 & 0x3f) & 0x6ccU) == 0) {
      uVar9 = uVar8;
    }
    uVar8 = uVar9;
  }
  *(uint1 *)(iRam000000011d019048 + 0x5e4c) = uVar8;
  iVar4 = iRam000000011d019050;
  uVar9 = *(uint1 *)(iRam000000011d019050 + 0xfacc) & 1;
  cVar7 = func_0x00011d012020();
  if (cVar7 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar5 + 0x5900) = *(uint1 *)(iVar5 + 0x5900) & 0xfe | uVar9;
  xVar6 = func_0x00011d00bd20();
  *(xunknown1 *)(iVar5 + 0x5923) = xVar6;
  xVar6 = func_0x00011d00be90();
  *(xunknown1 *)(iVar5 + 0x5ab7) = xVar6;
  cVar7 = func_0x00011d0126c0();
  *(uint1 *)(iVar5 + 0x5901) = *(uint1 *)(iVar5 + 0x5901) & 0x7f | cVar7 << 7;
  uVar9 = *(uint1 *)(iVar4 + 0xfacb) >> 4 & 1;
  cVar7 = func_0x00011d009e30();
  if (cVar7 == '\0') {
    uVar9 = 0;
  }
  *(uint1 *)(iVar5 + 0x58ff) = *(uint1 *)(iVar5 + 0x58ff) & 0xe0 | *(uint1 *)(iVar5 + 0x58ff) & 0xf | uVar9 << 4;
  xVar6 = func_0x00011d006ab0();
  *(xunknown1 *)(iVar5 + 0x5a25) = xVar6;
  xVar6 = func_0x00011d018990();
  *(xunknown1 *)(iVar5 + 0x5e43) = xVar6;
  *(uint1 *)(iVar5 + 0x590f) =
       *(uint1 *)(iVar5 + 0x590f) & 0xf8 | *(uint1 *)(iVar5 + 0x590f) & 3 | (*(uint1 *)(iVar4 + 0xfadb) >> 2 & 1) << 2
  ;
  uVar9 = func_0x00011d006b80();
  *(uint1 *)(iVar5 + 0x5908) = *(uint1 *)(iVar5 + 0x5908) & 0xf8 | *(uint1 *)(iVar5 + 0x5908) & 3 | (uVar9 & 1) << 2;
  xVar6 = func_0x00011d009a90();
  *(xunknown1 *)(iVar5 + 0x5aac) = xVar6;
  xVar6 = *(xunknown1 *)(iVar4 + 0xfcb5);
  cVar7 = func_0x00011cfccd40();
  if (cVar7 == '\0') {
    xVar6 = 0;
  }
  *(xunknown1 *)(iVar5 + 0x5ae9) = xVar6;
  func_0x00011cf835c0(*(xunknown1 *)(iVar5 + 0x1cb8));
  func_0x00011cf83640(*(xunknown1 *)(iVar5 + 0x5e4c));
  func_0x00011cf81690(*(uint1 *)(iVar5 + 0x5900) & 1);
  func_0x00011cf81580(*(xunknown1 *)(iVar5 + 0x5923),*(xunknown1 *)(iVar5 + 0x5ab7));
  func_0x00011cf81dd0(*(uint1 *)(iVar5 + 0x5901) >> 7);
  func_0x00011cf81670(*(uint1 *)(iVar5 + 0x58ff) >> 4 & 1);
  func_0x00011cf81690(*(uint1 *)(iVar5 + 0x5900) & 1);
  func_0x00011cf816a0(*(uint1 *)(iVar5 + 0x5909) >> 1 & 1);
  func_0x00011cf81c70(*(xunknown1 *)(iVar5 + 0x5a25));
  func_0x00011cf83590(*(xunknown1 *)(iVar5 + 0x5e43));
  func_0x00011cf826e0(*(uint1 *)(iVar5 + 0x5908) >> 2 & 1);
  iVar4 = iRam000000011cf81470;
  uVar8 = *(uint1 *)(iVar5 + 0x5aac);
  func_0x00011ce1cdf0(*(uint1 *)(iRam000000011cf81470 + 0x590f) >> 4 & 1);
  uVar9 = 0;
  if ((uVar8 != 0) && (uVar9 = uVar8, (*(uint1 *)(iVar4 + 0x590f) & 0x10) != 0)) {
    uVar9 = 0;
  }
  bVar1 = (*(uint1 *)(iVar4 + 0x590f) >> 3 & 1) != 0;
  xStack_2 = 0;
  xStack_1 = 0;
  func_0x00011ce3f3c0(1,xRam000000011ce1b088,bVar1,uVar9);
  if (uVar9 == 0) {
    *pcRam000000011ce1b090 = '\x01';
    cVar7 = func_0x00011ce1bba0();
    if (cVar7 == '\0') {
      func_0x00011ce15b20(1);
      goto code_r0x00011ce1af2c;
    }
  }
  else {
    *pcRam000000011ce1b090 = '\0';
  }
  func_0x00011ce15b20(0);
code_r0x00011ce1af2c:
  xVar10 = func_0x00011ce065e0();
  pcVar2 = pcRam000000011ce1b098;
  cVar7 = *pcRam000000011ce1b090;
  if (*pcRam000000011ce1b098 != cVar7) {
    *pcRam000000011ce1b0a0 = '\x01';
    *pcVar2 = cVar7;
  }
  cVar7 = func_0x00011ce1bb80();
  pcVar2 = pcRam000000011ce1b0a8;
  if (cVar7 == '\0') {
    if ((*pcRam000000011ce1b0a8 != '\0') || (*pcRam000000011ce1b0a0 != '\0')) {
      func_0x00011ce1dc50(0);
      cVar7 = func_0x00011ce1bba0();
      if (cVar7 == '\0') {
        func_0x00011ce1dcc0(0,xVar10);
      }
      else {
        func_0x00011ce1dcc0(1,xVar10);
      }
      *pcRam000000011ce1b0a8 = '\0';
      *pcRam000000011ce1b0a0 = '\0';
    }
  }
  else if (*pcRam000000011ce1b0a8 == '\0') {
    func_0x00011ce1dc50(1);
    *pcVar2 = '\x01';
  }
  *puRam000000011ce1b0b0 = (uint4)bVar1;
  puVar3 = puRam000000011ce1b0b8;
  uVar8 = 0x1f;
  if (uVar9 < 0x21) {
    uVar8 = uVar9;
  }
  *puRam000000011ce1b0b8 = uVar8;
  func_0x00011ce1ac20(&xStack_2,&xStack_1);
  func_0x00011ce1ae70(xStack_2,xStack_1);
  func_0x00011cec4430(*puVar3,*puRam000000011ce1b0b0 == 0);
  return;
}
