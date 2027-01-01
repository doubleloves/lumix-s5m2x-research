
xunknown8 F_3CBDD0(uint4 param_1,xunknown8 *param_2)

{
  uint4 uVar1;
  xunknown4 xVar2;
  xunknown4 *pxVar3;
  xunknown4 *pxVar4;
  xunknown4 *pxVar5;
  
  pxVar3 = (xunknown4 *)param_2[5];
  uVar1 = param_1 & 0xf0;
  *param_2 = 0x11f8f7570;
  *(xunknown4 *)(param_2 + 1) = 0xff;
  pxVar5 = pxVar3 + 1;
  *(xunknown4 *)((int8)param_2 + 0x1c) = 0;
  pxVar4 = (xunknown4 *)param_2[6];
  if ((uVar1 == 0x40) || ((param_1 & 0x80f0) == 0x8050)) {
    *pxVar3 = 0x19;
    *pxVar4 = 0x2a;
    if (uVar1 == 0x40) {
      *(xunknown4 *)(param_2 + 8) = 100;
      pxVar3[1] = 0xc6;
      xVar2 = 1;
    }
    else {
      if ((param_1 & 0x80f0) != 0x8050) goto code_r0x00011f7e1f1c;
      xVar2 = 120000;
code_r0x00011f7e1ef4:
      *(xunknown4 *)(param_2 + 8) = xVar2;
      pxVar3[1] = 0xc6;
      xVar2 = 0x3e9;
    }
  }
  else {
    *pxVar3 = 0x19;
    *pxVar4 = 0x29;
    if (uVar1 == 0) {
      pxVar5 = pxVar3 + 3;
      if ((param_1 >> 0xf & 1) == 0) {
        *(xunknown4 *)(param_2 + 8) = 0x30;
        pxVar3[1] = 0xc6;
        xVar2 = 1;
      }
      else {
        *(xunknown4 *)(param_2 + 8) = 48000;
        pxVar3[1] = 0xc6;
        xVar2 = 0x3e9;
      }
      pxVar4[1] = xVar2;
      pxVar3[2] = 200;
      pxVar4[2] = *(xunknown4 *)(param_2 + 8);
      goto code_r0x00011f7e1f1c;
    }
    if (uVar1 != 0x10) {
      if ((param_1 & 0x80f0) != 0x8020) goto code_r0x00011f7e1f1c;
      xVar2 = 60000;
      goto code_r0x00011f7e1ef4;
    }
    *(xunknown4 *)(param_2 + 8) = 0x32;
    pxVar3[1] = 0xc6;
    xVar2 = 1;
  }
  pxVar4[1] = xVar2;
  pxVar3[2] = 200;
  pxVar5 = pxVar3 + 3;
  pxVar4[2] = *(xunknown4 *)(param_2 + 8);
code_r0x00011f7e1f1c:
  *pxVar5 = 0;
  return 0;
}
