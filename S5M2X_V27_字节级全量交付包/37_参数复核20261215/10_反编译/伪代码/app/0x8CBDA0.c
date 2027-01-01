
void F_8CBDA0(xunknown8 param_1,xunknown4 *param_2,int8 param_3,xunknown2 param_4,xunknown8 param_5,xunknown4 *param_6
             ,xunknown4 *param_7)

{
  xunknown4 xVar1;
  xunknown4 *pxVar2;
  xunknown4 *pxVar3;
  int4 iVar4;
  xunknown4 *pxVar5;
  xunknown4 *pxVar6;
  
  func_0x00011ca3625c(param_7,0,0x120);
  pxVar6 = (xunknown4 *)(param_3 + 0x98);
  iVar4 = 0;
  *param_7 = *param_2;
  xVar1 = param_2[1];
  *(xunknown2 *)(param_7 + 2) = param_4;
  param_7[1] = xVar1;
  pxVar3 = param_7 + 0x22;
  pxVar2 = param_6;
  do {
    pxVar5 = pxVar2 + 2;
    if (iVar4 == 0) {
      *(xunknown8 *)(param_7 + 0x24) = param_5;
      *pxVar3 = param_6[1];
      pxVar3[4] = *pxVar6;
      pxVar3[5] = *pxVar5;
      pxVar3[6] = pxVar2[3];
    }
    else {
      *(uint8 *)(pxVar3 + 2) =
           *(int8 *)(param_7 + (uint8)(iVar4 - 1) * 8 + 0x24) +
           (uint8)*(uint4 *)(param_3 + (uint8)(iVar4 - 1) * 4 + 0x88);
      *pxVar3 = param_6[1];
      pxVar3[4] = *pxVar6;
      pxVar3[5] = *pxVar5;
      pxVar3[6] = pxVar2[3];
      if (iVar4 == 3) {
        param_7[0x45] = param_6[0x2b];
        *(xunknown1 *)(param_7 + 0x46) = *(xunknown1 *)(param_6 + 0x2c);
        param_7[0x42] = param_6[0x28];
        param_7[0x43] = param_6[0x29];
        *(xunknown1 *)((int8)param_7 + 0x119) = *(xunknown1 *)((int8)param_6 + 0xb1);
        *(xunknown1 *)((int8)param_7 + 0x11a) = *(xunknown1 *)((int8)param_6 + 0xb2);
        *(xunknown1 *)((int8)param_7 + 0x11b) = *(xunknown1 *)((int8)param_6 + 0xb3);
        func_0x00011ca370a4(param_7 + 3,param_6 + 10,0x78);
        param_7[0x44] = param_6[0x2a];
        return;
      }
    }
    iVar4 = iVar4 + 1;
    pxVar3 = pxVar3 + 8;
    pxVar6 = pxVar6 + 1;
    pxVar2 = pxVar5;
  } while( true );
}
