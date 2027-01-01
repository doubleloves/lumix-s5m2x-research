
xunknown8 F_A2CA90(int2 param_1,char *param_2)

{
  int4 iVar1;
  int4 iVar2;
  xunknown4 xVar3;
  char cVar4;
  
  iVar2 = *(int4 *)(iRam000000011d462b80 + (int8)param_1 * 0x2d0);
  iVar1 = *(int4 *)(iRam000000011d462b80 + (int8)param_1 * 0x2d0 + 8);
  cVar4 = (char)iVar1;
  if (iVar2 == 0xb) {
    *param_2 = cVar4 * '\x02';
    xVar3 = 0x100;
    if (iVar1 == 0) {
      xVar3 = 0x2010302;
    }
    *(xunknown4 *)(param_2 + 1) = xVar3;
    return 0;
  }
  if (iVar2 == 0xc) {
    *param_2 = cVar4 * '\x02' + '\x01';
    xVar3 = 0x10001ff;
    if (iVar1 == 0) {
      xVar3 = 0x30103ff;
    }
    *(xunknown4 *)(param_2 + 1) = xVar3;
  }
  else {
    *param_2 = cVar4;
    if (iVar1 == 1) {
      param_2[1] = -1;
      param_2[2] = '\x03';
      param_2[3] = '\x01';
      param_2[4] = '\x03';
    }
    else if (iVar1 == 0) {
      param_2[1] = '\x02';
      param_2[2] = -1;
      param_2[3] = '\0';
      param_2[4] = '\x02';
    }
    else {
      if (iVar1 != 2) {
        xVar3 = 0x10301ff;
        if (iVar1 != 3) {
          xVar3 = 0xffffffff;
        }
        *(xunknown4 *)(param_2 + 1) = xVar3;
        return 0;
      }
      param_2[1] = '\0';
      param_2[2] = -1;
      param_2[3] = '\x02';
      param_2[4] = '\0';
    }
  }
  return 0;
}
