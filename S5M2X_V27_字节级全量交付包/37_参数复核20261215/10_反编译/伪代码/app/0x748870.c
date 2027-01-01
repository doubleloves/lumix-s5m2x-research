
xunknown8 F_748870(uint4 param_1,uint4 *param_2,uint4 param_3)

{
  uint4 *puVar1;
  uint4 uVar2;
  int4 *piVar3;
  char cVar4;
  int4 iVar5;
  uint4 uVar6;
  xunknown8 xVar7;
  uint8 uVar8;
  uint8 uVar9;
  uint1 auStack_86 [134];
  
  func_0x00011ca3625c(auStack_86,0,0x86);
  xVar7 = 4;
  iVar5 = 4;
  if (param_1 < 0x3000) {
    iVar5 = 2;
  }
  if (*piRam000000011d17ea78 == 1) {
    if (param_2 == (uint4 *)0x0) {
      func_0x00011d3c1450(0,xRam000000011d17ea88,xRam000000011d17ea80,0x27c);
      xVar7 = 2;
    }
    else {
      uVar2 = (param_3 & 0xff) - 1;
      if (0x1f < (uVar2 & 0xff)) {
        func_0x00011d3c1450(0,xRam000000011d17ea90,xRam000000011d17ea80,0x281);
        return 2;
      }
      cVar4 = func_0x00011ca3770c();
      if (cVar4 == '\0') {
        auStack_86[0] = (uint1)(param_1 >> 0x18);
        auStack_86[1] = (uint1)(param_1 >> 0x10);
        auStack_86[2] = (uint1)(param_1 >> 8);
        auStack_86[3] = (uint1)param_1;
        puVar1 = param_2 + (uint8)uVar2 + 1;
        uVar9 = 6;
        do {
          uVar2 = *param_2;
          uVar8 = uVar9;
          uVar6 = iVar5 * 8 - 8;
          do {
            auStack_86[uVar8] = (uint1)(uVar2 >> (uint8)(uVar6 & 0x1f));
            uVar6 = uVar6 - 8;
            uVar8 = (uint8)((int4)uVar8 + 1);
          } while (uVar6 != 0xfffffff8);
          param_2 = param_2 + 1;
          uVar9 = (uint8)(uint4)((int4)uVar9 + iVar5);
        } while (puVar1 != param_2);
        func_0x00011d3c1450((uint4)~(int4)(char)auStack_86[0] >> 0x1f,xRam000000011d17eaa0,xRam000000011d17ea80,0x298)
        ;
        auStack_86[0] = auStack_86[0] & 0x7f;
        func_0x00011d228ee0(0x132,0);
        piVar3 = piRam000000011d17ea78;
        *piRam000000011d17ea78 = 2;
        func_0x00011d229d50(0xc,auStack_86,0,(param_3 & 0xff) * iVar5 + 6);
        *piVar3 = 1;
        func_0x00011d228ee0(0x132);
        xVar7 = 0;
      }
      else {
        func_0x00011d3c1450(0,xRam000000011d17ea98,xRam000000011d17ea80,0x287);
        xVar7 = 3;
      }
    }
  }
  return xVar7;
}
