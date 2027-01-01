
void F_81D6F0(int8 param_1,char *param_2)

{
  int8 iVar1;
  int4 *piVar2;
  int4 iVar3;
  uint2 uVar4;
  int4 iVar5;
  int4 iVar6;
  uint4 uVar7;
  bool bVar8;
  int4 iVar9;
  int8 iVar10;
  int4 iVar11;
  uint2 uVar12;
  int4 *extraout_x12;
  int4 *piVar13;
  int4 *extraout_x12_00;
  char *pcVar14;
  char *pcVar15;
  char *pcVar16;
  xunknown1 xStack0000000000000000;
  int4 iStack_190;
  int4 iStack_18c;
  xunknown1 axStack_188 [196];
  int4 aiStack_c4 [49];
  
  iVar10 = iRam000000011d253a90;
  iVar1 = param_1 + 0x10a;
  param_1 = param_1 + 0x16c;
  pcVar16 = param_2 + 0x12a;
  param_2[0x250] = '\0';
  param_2[0x251] = '\0';
  param_2[0x254] = '[';
  param_2[0x255] = '0';
  param_2[0x256] = '-';
  param_2[599] = '[';
  param_2[600] = -0x46;
  param_2[0x259] = '*';
  param_2[0x25a] = '\x1b';
  param_2[0x25b] = -0x66;
  param_2[0x25c] = -0x65;
  param_2[0x25d] = 'R';
  param_2[0x25e] = -100;
  param_2[0x25f] = '!';
  param_2[0x260] = '+';
  param_2[0x261] = -0x76;
  param_2[0x262] = '\x1e';
  param_2[0x263] = -0x6f;
  *param_2 = '\x01';
  if (*(int2 *)(iVar10 + 0x144ac) == 0x20) {
    param_2[2] = '\0';
    func_0x00011ca370a4(pcVar16,iVar1,0x62);
    func_0x00011ca370a4(param_2 + 0x18c,param_1,0x62);
    if (*param_2 != '\x01') {
      func_0x00011d2534f0(iVar1,param_1,axStack_188,&iStack_190);
      bVar8 = false;
      piVar13 = extraout_x12;
      goto code_r0x00011d253878;
    }
  }
  else {
    param_2[2] = '\x01';
    func_0x00011ca370a4(pcVar16,iVar1,0x62);
    func_0x00011ca370a4(param_2 + 0x18c,param_1,0x62);
    func_0x00011ca370a4(param_2 + 4,iVar1,0x62);
    iVar10 = 0;
    do {
      uVar4 = *(uint2 *)(param_1 + iVar10);
      uVar12 = 0;
      if ((uVar4 != 0) && (uVar12 = uVar4, 0x3ff < uVar4)) {
        uVar12 = 0x3ff;
      }
      *(uint2 *)(param_2 + iVar10 + 0x66) = uVar12;
      iVar10 = iVar10 + 2;
    } while (iVar10 != 0x62);
    if (*param_2 != '\x01') {
      func_0x00011d2534f0(iVar1,param_1,axStack_188,&iStack_190);
      func_0x00011d2534f0(iVar1,param_2 + 0x66,aiStack_c4,&iStack_18c);
      if (iStack_18c < iStack_190) {
        iStack_18c = iStack_190;
      }
      bVar8 = true;
      piVar13 = extraout_x12_00;
      iStack_190 = iStack_18c;
code_r0x00011d253878:
      iVar11 = 0x10 - (int4)LZCOUNT(iStack_190 + -1);
      if (0xf < iVar11) {
        iVar11 = 0xf;
      }
      if (iVar11 < 4) {
        iVar11 = 4;
      }
      param_2[1] = (char)(0xfU - iVar11) + '\x02';
      uVar7 = 0x10 - (0xfU - iVar11 & 0xff);
      iVar11 = 0x7fff << (uint8)(uVar7 & 0x1f);
      iVar5 = -0x8000 << (uint8)(uVar7 & 0x1f);
      iVar6 = 1 << (uint8)((uVar7 & 0xff) - 1 & 0x1f);
      piVar2 = piVar13 + 0x31;
      pcVar16 = param_2 + 0x1ee;
      do {
        iVar3 = *piVar13;
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(1);
        func_0x00011d3c1460(iVar3 == 0x7fffffff || iVar3 <= iVar11);
        iVar9 = iVar5;
        if ((iVar5 < iVar3) && (iVar9 = iVar3, iVar11 < iVar3)) {
          iVar9 = iVar11;
        }
        *(int2 *)pcVar16 = (int2)(iVar6 + iVar9 >> (uVar7 & 0x1f));
        piVar13 = piVar13 + 1;
        pcVar16 = pcVar16 + 2;
      } while (piVar13 != piVar2);
      if (bVar8) {
        piVar13 = aiStack_c4;
        pcVar16 = param_2 + 200;
        do {
          iVar3 = *piVar13;
          func_0x00011d3c1460(1);
          func_0x00011d3c1460(1);
          func_0x00011d3c1460(iVar3 == 0x7fffffff || iVar3 <= iVar11);
          iVar9 = iVar5;
          if ((iVar5 < iVar3) && (iVar9 = iVar3, iVar11 < iVar3)) {
            iVar9 = iVar11;
          }
          *(int2 *)pcVar16 = (int2)(iVar6 + iVar9 >> (uVar7 & 0x1f));
          piVar13 = piVar13 + 1;
          pcVar16 = pcVar16 + 2;
        } while (piVar13 != (int4 *)&xStack0000000000000000);
      }
      return;
    }
  }
  param_2[1] = '\r';
  pcVar14 = param_2 + 200;
  do {
    pcVar14[0x126] = '\0';
    pcVar14[0x127] = '\0';
    pcVar15 = pcVar14 + 2;
    pcVar14[0] = '\0';
    pcVar14[1] = '\0';
    pcVar14 = pcVar15;
  } while (pcVar16 != pcVar15);
  return;
}
