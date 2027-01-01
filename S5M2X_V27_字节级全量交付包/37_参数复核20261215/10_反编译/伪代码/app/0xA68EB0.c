
xunknown4 F_A68EB0(int2 param_1,xunknown1 param_2,int2 *param_3)

{
  int4 iVar1;
  code *pcVar2;
  xunknown4 xVar3;
  int2 iStack_1c;
  int2 iStack_1a;
  int2 iStack_18;
  int2 iStack_16;
  int2 iStack_14;
  int2 iStack_12;
  int2 iStack_10;
  int2 iStack_e;
  int2 iStack_c;
  int2 iStack_a;
  int2 iStack_8;
  int2 iStack_6;
  int2 iStack_4;
  xunknown1 xStack_2;
  
  iStack_1c = *param_3 -
              *(int2 *)(iRam000000011d49efd8 +
                        ((uint8)*(uint1 *)(iRam000000011d49efd8 + (int8)param_1 * 0x2d0 + 0x139) +
                        (int8)param_1 * 0x2d) * 0x10 + 0xac);
  iStack_1a = param_3[1];
  iStack_18 = param_3[2];
  iStack_16 = param_3[3];
  iStack_14 = param_3[4];
  iStack_12 = param_3[5];
  iStack_10 = param_3[6];
  iStack_e = param_3[7];
  iStack_c = param_3[8];
  iStack_a = param_3[9];
  iStack_8 = param_3[10];
  iStack_6 = param_3[0xb];
  iStack_4 = param_3[0xc];
  xStack_2 = (xunknown1)param_3[0xd];
  iVar1 = func_0x00011dade0e0(param_2,&iStack_1c);
  xVar3 = 0;
  if (iVar1 != 0) {
    if ((((*puRam000000011d49efe0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49efe8 >> 2 & 1) != 0)) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011d49f008,0x1a4a,xRam000000011d49f000,xRam000000011d49eff8,0x1a4a,xRam000000011d49eff0,
                iVar1);
    }
    xVar3 = 2;
  }
  return xVar3;
}
