
void F_3E0170(uint4 param_1,uint4 param_2)

{
  int4 iVar1;
  xunknown8 xVar2;
  xunknown8 xVar3;
  xunknown1 axStack_40 [32];
  
  F_3DFE80(0xe10,0x6319);
  F_3DFE80(0xe11,0x6300);
  F_3DFE80(0xe26,0x6319);
  F_3DFE80(0xe27,0x6300);
  if (param_1 == 3) {
    F_3DFE80(0x880,0);
    F_3DFE80(0x882,0);
    F_3DFE80(0x884,0);
    F_3DFE80(0x886,0x29);
    F_3DFE80(0x887,0x80);
  }
  else if (param_1 < 4) {
    if (param_1 == 1) {
      F_3DFE80(0x880,0);
      F_3DFE80(0x882,0x21);
      xVar3 = 0x80;
      xVar2 = 0x883;
    }
    else {
      if (1 < param_1) {
        F_3DFE80(0x880,0);
        F_3DFE80(0x882,0);
        F_3DFE80(0x884,0x28);
        F_3DFE80(0x885,0x80);
        F_3DFE80(0x886,0);
        goto joined_r0x00011ce162c8;
      }
code_r0x00011ce16288:
      F_3DFE80(0x880,0x20);
      F_3DFE80(0x881,0x80);
      xVar3 = 0;
      xVar2 = 0x882;
    }
code_r0x00011ce162a8:
    F_3DFE80(xVar2,xVar3);
    F_3DFE80(0x884,0);
    F_3DFE80(0x886,0);
  }
  else if (param_1 == 5) {
    F_3DFE80(0x880,0);
    F_3DFE80(0x882,0);
    F_3DFE80(0x884,0x28);
    F_3DFE80(0x885,0x74);
    F_3DFE80(0x886,0x29);
    F_3DFE80(0x887,0x74);
  }
  else {
    if (param_1 < 5) {
      F_3DFE80(0x880,0x20);
      F_3DFE80(0x881,0x74);
      F_3DFE80(0x882,0x21);
      xVar3 = 0x74;
      xVar2 = 0x883;
      goto code_r0x00011ce162a8;
    }
    if (param_1 != 6) {
      func_0x00011d3c1460(0,param_1,xRam000000011ce165d8,0x5d7);
      goto code_r0x00011ce16288;
    }
    F_3DFE80(0x880,0x20);
    F_3DFE80(0x881,0x68);
    F_3DFE80(0x882,0x21);
    F_3DFE80(0x883,0x68);
    F_3DFE80(0x884,0x28);
    F_3DFE80(0x885,0x68);
    F_3DFE80(0x886,0x29);
    F_3DFE80(0x887,0x68);
  }
joined_r0x00011ce162c8:
  if (param_2 == 3) {
    F_3DFE80(0x888,0);
    F_3DFE80(0x88a,0);
    F_3DFE80(0x88c,0);
    F_3DFE80(0x88e,0x29);
    xVar3 = 0x80;
    xVar2 = 0x88f;
    goto code_r0x00011ce15e80;
  }
  if (param_2 < 4) {
    if (param_2 == 1) {
code_r0x00011ce16394:
      F_3DFE80(0x888,0);
      F_3DFE80(0x88a,0x21);
      xVar2 = 0x80;
      goto code_r0x00011ce163b0;
    }
    if (1 < param_2) {
      F_3DFE80(0x888,0);
      F_3DFE80(0x88a,0);
      F_3DFE80(0x88c,0x28);
      F_3DFE80(0x88d,0x80);
      xVar3 = 0;
      xVar2 = 0x88e;
      goto code_r0x00011ce15e80;
    }
    F_3DFE80(0x888,0x20);
    F_3DFE80(0x889,0x80);
    xVar2 = 0;
    xVar3 = 0x88a;
  }
  else {
    if (param_2 == 5) {
      F_3DFE80(0x888,0);
      F_3DFE80(0x88a,0);
      F_3DFE80(0x88c,0x28);
      F_3DFE80(0x88d,0x74);
      F_3DFE80(0x88e,0x29);
      xVar3 = 0x74;
      xVar2 = 0x88f;
      goto code_r0x00011ce15e80;
    }
    if (4 < param_2) {
      if (param_2 == 6) {
        F_3DFE80(0x888,0x20);
        F_3DFE80(0x889,0x68);
        F_3DFE80(0x88a,0x21);
        F_3DFE80(0x88b,0x68);
        F_3DFE80(0x88c,0x28);
        F_3DFE80(0x88d,0x68);
        F_3DFE80(0x88e,0x29);
        xVar3 = 0x68;
        xVar2 = 0x88f;
        goto code_r0x00011ce15e80;
      }
      func_0x00011d3c1460(0,param_2,xRam000000011ce165d8,0x62d);
      goto code_r0x00011ce16394;
    }
    F_3DFE80(0x888,0x20);
    F_3DFE80(0x889,0x74);
    F_3DFE80(0x88a,0x21);
    xVar2 = 0x74;
code_r0x00011ce163b0:
    xVar3 = 0x88b;
  }
  F_3DFE80(xVar3,xVar2);
  F_3DFE80(0x88c,0);
  xVar3 = 0;
  xVar2 = 0x88e;
code_r0x00011ce15e80:
  func_0x00011d17e460();
  iVar1 = func_0x00011d17e540(xVar2,xVar3);
  func_0x00011d17e4d0();
  if (iVar1 != 0) {
    func_0x00011ca377fc(axStack_40,xRam000000011ce15ef0,xVar2,xVar3,iVar1);
    func_0x00011d3c1450(0,axStack_40,xRam000000011ce15ef8,0x260);
  }
  return;
}
