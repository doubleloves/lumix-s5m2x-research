
void F_939F40(int8 param_1,int8 param_2)

{
  int8 iVar1;
  xunknown1 xVar2;
  xunknown1 xVar3;
  char cVar4;
  char cVar5;
  uint1 uVar6;
  uint1 uVar7;
  uint4 uVar8;
  xunknown4 xVar9;
  int4 iVar10;
  uint4 uVar11;
  uint4 uVar12;
  char cStack_51;
  xunknown1 axStack_50 [80];
  
  cStack_51 = '\0';
  if (((*(char *)(iRam000000011d3703b0 + 0xcf0) == '\0') || (cVar4 = func_0x00011d388bc0(), cVar4 == '\0')) ||
     (cVar4 = func_0x00011d388250(), cVar4 != '\x01')) {
    uVar8 = func_0x00011d1e6c40();
    if (uVar8 != 0) {
      uVar12 = *puRam000000011d3703c8 + 1;
      *puRam000000011d3703c8 = uVar12;
      if (uVar12 < uVar8) goto code_r0x00011d3701d4;
    }
code_r0x00011d36ff84:
    *puRam000000011d3703c8 = 0;
code_r0x00011d36ff8c:
    func_0x00011d386a40();
    func_0x00011d379970();
    func_0x00011d3823e0();
    func_0x00011d382550();
    func_0x00011d37b860();
    func_0x00011cb3f8a0();
    cVar4 = func_0x00011d36ee10();
    func_0x00011cee9270(&cStack_51);
    func_0x00011d36e9f0();
  }
  else {
    uVar11 = func_0x00011d272ca0(xRam000000011d3703b8);
    uVar8 = func_0x00011d272ca0(xRam000000011d3703c0);
    if (uVar11 != uVar8) goto code_r0x00011d36ff84;
    uVar12 = *puRam000000011d3703c8;
    if (uVar11 < 0x78) {
code_r0x00011d3701d4:
      if (uVar12 != 0) goto code_r0x00011d3701d8;
      goto code_r0x00011d36ff8c;
    }
    uVar12 = uVar12 + 1;
    *puRam000000011d3703c8 = uVar12;
    if (uVar11 < 0x12d) {
      uVar11 = uVar11 / 0x3c;
    }
    else {
      uVar11 = uVar11 / 0x1e;
    }
    if (uVar11 <= uVar12) goto code_r0x00011d36ff84;
    if (uVar12 == 0) goto code_r0x00011d36ff8c;
code_r0x00011d3701d8:
    func_0x00011cb3f8a0();
    cVar4 = func_0x00011d36ee10();
    func_0x00011cee9270(&cStack_51);
    func_0x00011d36e9f0();
  }
  if (cVar4 != '\0') {
    func_0x00011d36ec60(*pxRam000000011d3703d0);
  }
  func_0x00011d36eea0();
  func_0x00011cecfe60();
  func_0x00011d36f370();
  func_0x00011d36e870();
  func_0x00011d371c80();
  xVar2 = *(xunknown1 *)(iRam000000011d3703d8 + 0x259);
  xVar3 = *(xunknown1 *)(iRam000000011d3703d8 + 0xcc);
  xVar9 = func_0x00011d1ccc40();
  func_0x00011d371e40(xVar2,xVar3,xVar9);
  func_0x00011d36e7e0();
  F_937050(param_2);
  func_0x00011cdac940();
  func_0x00011d36d540();
  func_0x00011cd4ee90();
  func_0x00011d371d90();
  func_0x00011d375ef0();
  if (*pcRam000000011d3703e0 != '\0') {
    *pcRam000000011d3703e0 = '\0';
    func_0x00011d37b860();
  }
  cVar4 = func_0x00011d2d0ef0(param_2 + 0xa8);
  if (cVar4 == '\0') {
    func_0x00011cd7c5c0();
  }
  cVar4 = func_0x00011d20e580(param_2 + 0x168,axStack_50);
  uVar7 = 0;
  if (cVar4 != '\0') {
    uVar7 = func_0x00011d20f100(axStack_50);
  }
  func_0x00011d371500();
  func_0x00011d20ffc0();
  cVar4 = func_0x00011d2d0ef0(param_2 + 0xa8);
  if (((cVar4 == '\0') && (*(char *)(param_1 + 0xa4) == '\0')) && (cVar4 = func_0x00011d2d0f30(), cVar4 != '\0')) {
    *(xunknown1 *)(param_2 + 0x228) = 1;
  }
  func_0x00011d2d0ff0();
  func_0x00011d2dd400();
  cVar5 = func_0x00011cf22470(*(xunknown4 *)(param_1 + 0x14));
  xVar9 = *pxRam000000011d3703e8;
  cVar4 = '\0';
  if (cVar5 != '\0') {
    if (*(char *)(param_2 + 0x228) == '\0') {
code_r0x00011d370098:
      cVar4 = '\0';
    }
    else {
      cVar4 = func_0x00011cf150f0();
      if (cVar4 == '\0') goto code_r0x00011d370098;
      func_0x00011d34d600();
    }
    func_0x00011d36fe20(param_2);
    func_0x00011d34dbf0(param_2 + 0x78,*(xunknown1 *)(param_2 + 0x72),*(xunknown1 *)(param_2 + 0x12a));
    func_0x00011ca36aec(xVar9,2);
  }
  uVar6 = 0;
  if (*(char *)(param_2 + 0x228) == '\0') {
    iVar1 = param_2 + 600;
    cVar5 = func_0x00011d2dced0(iVar1);
    if (cVar5 == '\0') {
      uVar6 = uVar7 & (*(uint1 *)(param_2 + 0x229) ^ 1);
    }
    else {
      cVar5 = func_0x00011d2dcee0(iVar1);
      uVar6 = func_0x00011d2dcf00(iVar1);
      if (cVar5 == '\0') {
        uVar7 = *puRam000000011d3703f0;
      }
      else {
        *puRam000000011d3703f0 = uVar7;
      }
      uVar6 = uVar7 & uVar6;
    }
  }
  *(uint1 *)(param_2 + 0x309) = uVar6;
  func_0x00011cd4cf90();
  func_0x00011d1f2480();
  func_0x00011cf22430();
  func_0x00011cd75920();
  func_0x00011cdb1240();
  func_0x00011cecc050();
  func_0x00011cb3d620();
  func_0x00011d3870a0();
  func_0x00011d38b400(param_1,cVar4);
  func_0x00011ca36aec(xVar9,4);
  func_0x00011d36f770();
  if (*pcRam000000011d3703f8 != '\0') {
    iVar10 = func_0x00011cf04740();
    if (iVar10 == 0) {
      if (*pcRam000000011d370400 != '\0') goto code_r0x00011d37011c;
    }
    else {
      *pcRam000000011d370400 = '\0';
    }
    cVar4 = func_0x00011d381d30();
    if (cVar4 == '\0') {
      *pcRam000000011d3703f8 = '\0';
      func_0x00011d2133b0(4);
    }
  }
code_r0x00011d37011c:
  func_0x00011d272ca0(*(xunknown8 *)(param_1 + 8));
  func_0x00011d38a480();
  if (cStack_51 != '\0') {
    func_0x00011cee8a20();
  }
  func_0x00011cdfd220(xRam000000011d370408);
  if ((*pcRam000000011d370410 == '\0') && (*(char *)(iRam000000011d3703b0 + 0x1470) != '\0')) {
    *pcRam000000011d370410 = '\x01';
    func_0x00011d1fca70(0x28000000);
  }
  if ((*pcRam000000011d370418 == '\0') && (cVar4 = *(char *)(iRam000000011d3703b0 + 0x1471), cVar4 != '\0')) {
    if (cVar4 == '\x01') {
      xVar9 = 0x28000001;
    }
    else {
      xVar9 = 0x28000002;
      if (cVar4 != '\x02') {
        xVar9 = 0x28000003;
      }
    }
    *pcRam000000011d370418 = '\x01';
    func_0x00011d1fca70(xVar9);
  }
  return;
}
