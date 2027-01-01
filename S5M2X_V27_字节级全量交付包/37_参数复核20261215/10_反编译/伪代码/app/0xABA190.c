
xunknown8 F_ABA190(uint4 param_1,int4 *param_2)

{
  int4 iVar1;
  code *pcVar2;
  xunknown8 xVar3;
  
  if (param_1 < 9) {
    if (param_2 == (int4 *)0x0) {
      if (((*(uint2 *)*pxRam000000011d4f0400 >> 2 & 1) != 0) &&
         (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
        (*pcVar2)(xRam000000011d4f0418,0x187,xRam000000011d4f0408,0x187,0);
        return 2;
      }
    }
    else {
      param_1 = param_1 & 0xff;
      if (*param_2 == 0) {
        iVar1 = func_0x00011d51e490(param_1,*(xunknown8 *)(param_2 + 2));
        if (iVar1 == 0x200001) {
          if (((*(uint2 *)*pxRam000000011d4f0400 >> 2 & 1) != 0) &&
             (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
            xVar3 = 399;
code_r0x00011d4f0254:
            (*pcVar2)(xRam000000011d4f0420,xVar3,xRam000000011d4f0408,xVar3,0x200001);
            return 2;
          }
        }
        else {
          iVar1 = func_0x00011d51e5f0(param_1);
          if (iVar1 == 0) {
            return 0;
          }
          if (((*(uint2 *)*pxRam000000011d4f0400 >> 2 & 1) != 0) &&
             (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
            (*pcVar2)(xRam000000011d4f0420,0x197,xRam000000011d4f0408,0x197,iVar1);
          }
          if (iVar1 != 0x200001) {
            return 1;
          }
        }
      }
      else {
        iVar1 = func_0x00011d51eb20(param_1,*(xunknown8 *)(param_2 + 2),param_2[4]);
        if (iVar1 == 0x200001) {
          if (((*(uint2 *)*pxRam000000011d4f0400 >> 2 & 1) != 0) &&
             (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
            xVar3 = 0x1a5;
            goto code_r0x00011d4f0254;
          }
        }
        else {
          iVar1 = func_0x00011d51ec80(param_1);
          if (iVar1 == 0) {
            return 0;
          }
          if (((*(uint2 *)*pxRam000000011d4f0400 >> 2 & 1) != 0) &&
             (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
            (*pcVar2)(xRam000000011d4f0420,0x1ad,xRam000000011d4f0408,0x1ad,iVar1);
          }
          if (iVar1 != 0x200001) {
            if (iVar1 == 0x200008) {
              return 0x201;
            }
            return 1;
          }
        }
      }
    }
  }
  else if (((*(uint2 *)*pxRam000000011d4f0400 >> 2 & 1) != 0) &&
          (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d4f0410,0x183,xRam000000011d4f0408,0x183,param_1);
  }
  return 2;
}
