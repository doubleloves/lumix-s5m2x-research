
xunknown8 F_7486B0(uint8 param_1,uint4 *param_2)

{
  int4 *piVar1;
  char cVar2;
  uint4 uVar3;
  xunknown8 xVar4;
  int4 iVar5;
  uint1 *puVar6;
  uint4 uVar7;
  xunknown4 xStack_14;
  xunknown4 xStack_10;
  xunknown2 xStack_c;
  xunknown2 xStack_a;
  xunknown2 xStack_8;
  xunknown2 xStack_6;
  uint1 auStack_4 [4];
  
  piVar1 = piRam000000011d17e848;
  xStack_c = 0;
  xStack_a = 0;
  xStack_8 = 0;
  xStack_6 = 0;
  auStack_4[0] = 0;
  auStack_4[1] = 0;
  auStack_4[2] = 0;
  auStack_4[3] = 0;
  iVar5 = 4;
  if ((uint4)param_1 < 0x3000) {
    iVar5 = 2;
  }
  xStack_14 = 0;
  xStack_10 = 0;
  if (*piRam000000011d17e848 != 1) {
    return 4;
  }
  param_1 = param_1 & 0xffffffff;
  if (param_2 == (uint4 *)0x0) {
    func_0x00011d3c1450(0,xRam000000011d17e858,xRam000000011d17e850,0x227);
    xVar4 = 2;
  }
  else {
    cVar2 = func_0x00011ca3770c();
    if (cVar2 == '\0') {
      cVar2 = (char)(param_1 >> 0x18);
      xStack_14 = CONCAT13((char)param_1,CONCAT12((char)(param_1 >> 8),CONCAT11((char)(param_1 >> 0x10),cVar2)));
      func_0x00011d3c1450((uint4)~(int4)cVar2 >> 0x1f,xRam000000011d17e860,xRam000000011d17e850,0x237);
      xStack_14 = xStack_14 | 0x80;
      func_0x00011d228ee0(0x132,0);
      *piVar1 = 2;
      func_0x00011d229d50(0xc,&xStack_14,&xStack_a,iVar5 + 6);
      *piVar1 = 1;
      func_0x00011d228ee0(0x132,1);
      uVar3 = iVar5 * 8 - 8;
      uVar7 = 0;
      puVar6 = auStack_4;
      do {
        uVar7 = uVar7 | (uint4)*puVar6 << (uint8)(uVar3 & 0x1f);
        uVar3 = uVar3 - 8;
        puVar6 = puVar6 + 1;
      } while (uVar3 != 0xfffffff8);
      xVar4 = 0;
      *param_2 = uVar7;
    }
    else {
      func_0x00011d3c1450(0,xRam000000011d17e868,xRam000000011d17e850,0x22d);
      xVar4 = 3;
    }
  }
  return xVar4;
}
