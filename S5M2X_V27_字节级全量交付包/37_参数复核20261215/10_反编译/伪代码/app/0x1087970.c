
xunknown8 F_1087970(int8 param_1,xunknown8 *param_2)

{
  xunknown8 *pxVar1;
  int8 iVar2;
  int8 iVar3;
  xunknown8 xVar4;
  int8 iVar5;
  
  iVar5 = 0;
  do {
    xVar4 = *param_2;
    iVar3 = param_1 + iVar5 * 8;
    iVar2 = param_1 + (int8)(int4)iVar5 * 8;
    iVar5 = iVar5 + 1;
    *(xunknown4 *)(iVar3 + 0x60) = *(xunknown4 *)param_2;
    *(int4 *)(iVar2 + 100) = (int4)((uint8)xVar4 >> 0x20);
    xVar4 = param_2[1];
    *(xunknown4 *)(iVar3 + 0x80) = *(xunknown4 *)(param_2 + 1);
    *(int4 *)(iVar2 + 0x84) = (int4)((uint8)xVar4 >> 0x20);
    xVar4 = param_2[2];
    *(xunknown4 *)(iVar3 + 0xa0) = *(xunknown4 *)(param_2 + 2);
    *(int4 *)(iVar2 + 0xa4) = (int4)((uint8)xVar4 >> 0x20);
    xVar4 = param_2[3];
    *(xunknown4 *)(iVar3 + 0xc0) = *(xunknown4 *)(param_2 + 3);
    *(int4 *)(iVar2 + 0xc4) = (int4)((uint8)xVar4 >> 0x20);
    xVar4 = param_2[0x10];
    *(xunknown4 *)(iVar3 + 0x100) = *(xunknown4 *)(param_2 + 0x10);
    *(int4 *)(iVar2 + 0x104) = (int4)((uint8)xVar4 >> 0x20);
    xVar4 = param_2[0x11];
    *(xunknown4 *)(iVar3 + 0x120) = *(xunknown4 *)(param_2 + 0x11);
    *(int4 *)(iVar2 + 0x124) = (int4)((uint8)xVar4 >> 0x20);
    xVar4 = param_2[0x12];
    *(xunknown4 *)(iVar3 + 0x140) = *(xunknown4 *)(param_2 + 0x12);
    *(int4 *)(iVar2 + 0x144) = (int4)((uint8)xVar4 >> 0x20);
    pxVar1 = param_2 + 0x13;
    xVar4 = *pxVar1;
    param_2 = param_2 + 4;
    *(xunknown4 *)(iVar3 + 0x160) = *(xunknown4 *)pxVar1;
    *(int4 *)(iVar2 + 0x164) = (int4)((uint8)xVar4 >> 0x20);
  } while (iVar5 != 4);
  return 0;
}
