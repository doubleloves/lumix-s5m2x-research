
int4 F_B246F0(int8 param_1,int4 param_2)

{
  uint4 uVar1;
  xunknown4 xVar2;
  xunknown4 xVar3;
  bool bVar4;
  int4 iVar5;
  int4 iVar6;
  xunknown8 xVar7;
  int8 iVar8;
  uint4 uStack_10;
  uint4 uStack_c;
  uint4 uStack_8;
  int4 iStack_4;
  
  uStack_10 = 0;
  xVar7 = *(xunknown8 *)(*(int8 *)(param_1 + 8) + 0x28);
  if (param_2 == 0) {
    iVar5 = func_0x00011d557570(xVar7);
    if (*(int4 *)(param_1 + 0x248) != 0) {
      iVar5 = func_0x00011d557570(*(xunknown8 *)(*(int8 *)(param_1 + 8) + 0x150),0);
      return iVar5;
    }
  }
  else {
    iVar5 = func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x10,&uStack_10);
    if (-1 < iVar5) {
      iVar5 = 6;
      if (uStack_10 != 0) {
        if ((uStack_10 >> 0x1d & 1) != 0) {
          do {
            func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),4,&iStack_4);
          } while (iStack_4 != 0x7fffffff);
          func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x664,&uStack_8);
          func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x664,&uStack_8);
          uVar1 = uStack_8;
          bVar4 = *(int4 *)(param_1 + 0x24c) != 0;
          xVar3 = 0x210002;
          if (bVar4) {
            xVar3 = 0x210003;
          }
          xVar2 = 0x10002;
          if (bVar4) {
            xVar2 = 0x10003;
          }
          func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x14,0xffffffff);
          func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x654,uVar1);
          if (*(int4 *)(param_1 + 0x98) == 0) {
            xVar3 = xVar2;
          }
          func_0x00011d568d00(*(xunknown8 *)(param_1 + 0x10),0);
          if (*(int4 *)(param_1 + 0x8c) == 0) {
            func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x658,xVar3);
          }
          else if (*(int4 *)(param_1 + 0x8c) == 1) {
            func_0x00011d568600(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x3a4,xVar3);
          }
          uStack_10 = uStack_10 & 0xdfffffff;
          *(int4 *)(param_1 + 0x228) = *(int4 *)(param_1 + 0x228) + 1;
          *(uint4 *)(param_1 + 0x22c) = uVar1;
        }
        iVar5 = func_0x00011d557550(xVar7);
      }
      if ((*(int4 *)(param_1 + 0x248) != 0) &&
         (iVar6 = func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0xd4,&uStack_c),
         -1 < iVar6)) {
        uStack_c = uStack_c & 0x7fffffff;
        iVar8 = *(int8 *)(*(int8 *)(param_1 + 8) + 0x148);
        iVar6 = func_0x00011d568540(*(xunknown8 *)(param_1 + 0x10),*(xunknown4 *)(param_1 + 0x18),0x7e4,&uStack_8);
        if ((iVar6 == 0) && (uVar1 = uStack_8 & 0x7f, uStack_8 = uVar1 - 1, uVar1 != 0)) {
          do {
            func_0x00011d568bf0(*(xunknown8 *)(param_1 + 0x10),*(xunknown8 *)(iVar8 + 0x28),&iStack_4);
            bVar4 = uStack_8 != 0;
            uStack_8 = uStack_8 - 1;
          } while (bVar4);
          uStack_8 = 0xffffffff;
        }
        if ((uStack_c != 0) &&
           (iVar6 = func_0x00011d557550(*(xunknown8 *)(*(int8 *)(param_1 + 8) + 0x150)), iVar6 == 0)) {
          iVar5 = 0;
        }
      }
    }
  }
  return iVar5;
}
