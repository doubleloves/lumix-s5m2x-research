
int4 F_382C70(int8 param_1,int4 param_2)

{
  int4 iVar1;
  xunknown2 xVar2;
  xunknown2 xVar3;
  uint4 uVar4;
  int4 iVar5;
  
  if (param_1 == 0) {
    xVar2 = *(xunknown2 *)(iRam000000011cdb8ce0 + 0x728);
    xVar3 = *(xunknown2 *)(iRam000000011cdb8ce8 + 0xbc);
  }
  else {
    xVar2 = *(xunknown2 *)(param_1 + 0x68);
    xVar3 = *(xunknown2 *)(param_1 + 0x6a);
  }
  iVar5 = -param_2;
  if (-1 < param_2) {
    iVar5 = param_2;
  }
  uVar4 = func_0x00011cdaf620(iVar5,xVar3,xVar2);
  iVar5 = 0;
  if (uVar4 != 0) {
    if (0x3fff < uVar4) {
      uVar4 = 0x3fff;
    }
    iVar5 = (int4)(int2)uVar4;
  }
  iVar1 = (int4)(int2)-(int2)iVar5;
  if (-1 < param_2) {
    iVar1 = iVar5;
  }
  return iVar1;
}
