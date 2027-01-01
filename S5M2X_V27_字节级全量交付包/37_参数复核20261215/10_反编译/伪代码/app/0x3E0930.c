
void F_3E0930(void)

{
  uint4 uVar1;
  uint4 uVar2;
  int8 iVar3;
  int4 iVar4;
  xunknown8 xVar5;
  xunknown8 xVar6;
  xunknown1 axStack_40 [32];
  
  func_0x00011ce3f3c0(2,xRam000000011ce169d0,xRam000000011ce169c8);
  iVar3 = iRam000000011ce169d8;
  *(xunknown1 *)(iRam000000011ce169d8 + 0x23) = 0;
  uVar1 = *(uint4 *)(iVar3 + 0x18);
  uVar2 = *(uint4 *)(iVar3 + 0x1c);
  F_3DFE80(0x429,0x300);
  *pxRam000000011ce169e0 = 0;
  if (*pcRam000000011ce169e8 == '\0') {
    F_3DFE80(0x400,0);
  }
  else {
    F_3DFE80(0x400,3);
  }
  F_3DFE80(0xe10,0x6319);
  F_3DFE80(0xe11,0x6300);
  F_3DFE80(0xe26,0x6319);
  F_3DFE80(0xe27,0x6300);
  if (uVar1 == 3) {
    F_3DFE80(0x880,0);
    F_3DFE80(0x882,0);
    F_3DFE80(0x884,0);
    F_3DFE80(0x886,0x29);
    F_3DFE80(0x887,0x80);
  }
  else if (uVar1 < 4) {
    if (uVar1 == 1) {
      F_3DFE80(0x880,0);
      F_3DFE80(0x882,0x21);
      xVar6 = 0x80;
      xVar5 = 0x883;
    }
    else {
      if (1 < uVar1) {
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
      xVar6 = 0;
      xVar5 = 0x882;
    }
code_r0x00011ce162a8:
    F_3DFE80(xVar5,xVar6);
    F_3DFE80(0x884,0);
    F_3DFE80(0x886,0);
  }
  else if (uVar1 == 5) {
    F_3DFE80(0x880,0);
    F_3DFE80(0x882,0);
    F_3DFE80(0x884,0x28);
    F_3DFE80(0x885,0x74);
    F_3DFE80(0x886,0x29);
    F_3DFE80(0x887,0x74);
  }
  else {
    if (uVar1 < 5) {
      F_3DFE80(0x880,0x20);
      F_3DFE80(0x881,0x74);
      F_3DFE80(0x882,0x21);
      xVar6 = 0x74;
      xVar5 = 0x883;
      goto code_r0x00011ce162a8;
    }
    if (uVar1 != 6) {
      func_0x00011d3c1460(0,uVar1,xRam000000011ce165d8,0x5d7);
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
  if (uVar2 == 3) {
    F_3DFE80(0x888,0);
    F_3DFE80(0x88a,0);
    F_3DFE80(0x88c,0);
    F_3DFE80(0x88e,0x29);
    xVar6 = 0x80;
    xVar5 = 0x88f;
    goto code_r0x00011ce15e80;
  }
  if (uVar2 < 4) {
    if (uVar2 == 1) {
code_r0x00011ce16394:
      F_3DFE80(0x888,0);
      F_3DFE80(0x88a,0x21);
      xVar5 = 0x80;
      goto code_r0x00011ce163b0;
    }
    if (1 < uVar2) {
      F_3DFE80(0x888,0);
      F_3DFE80(0x88a,0);
      F_3DFE80(0x88c,0x28);
      F_3DFE80(0x88d,0x80);
      xVar6 = 0;
      xVar5 = 0x88e;
      goto code_r0x00011ce15e80;
    }
    F_3DFE80(0x888,0x20);
    F_3DFE80(0x889,0x80);
    xVar5 = 0;
    xVar6 = 0x88a;
  }
  else {
    if (uVar2 == 5) {
      F_3DFE80(0x888,0);
      F_3DFE80(0x88a,0);
      F_3DFE80(0x88c,0x28);
      F_3DFE80(0x88d,0x74);
      F_3DFE80(0x88e,0x29);
      xVar6 = 0x74;
      xVar5 = 0x88f;
      goto code_r0x00011ce15e80;
    }
    if (4 < uVar2) {
      if (uVar2 == 6) {
        F_3DFE80(0x888,0x20);
        F_3DFE80(0x889,0x68);
        F_3DFE80(0x88a,0x21);
        F_3DFE80(0x88b,0x68);
        F_3DFE80(0x88c,0x28);
        F_3DFE80(0x88d,0x68);
        F_3DFE80(0x88e,0x29);
        xVar6 = 0x68;
        xVar5 = 0x88f;
        goto code_r0x00011ce15e80;
      }
      func_0x00011d3c1460(0,uVar2,xRam000000011ce165d8,0x62d);
      goto code_r0x00011ce16394;
    }
    F_3DFE80(0x888,0x20);
    F_3DFE80(0x889,0x74);
    F_3DFE80(0x88a,0x21);
    xVar5 = 0x74;
code_r0x00011ce163b0:
    xVar6 = 0x88b;
  }
  F_3DFE80(xVar6,xVar5);
  F_3DFE80(0x88c,0);
  xVar6 = 0;
  xVar5 = 0x88e;
code_r0x00011ce15e80:
  func_0x00011d17e460();
  iVar4 = func_0x00011d17e540(xVar5,xVar6);
  func_0x00011d17e4d0();
  if (iVar4 != 0) {
    func_0x00011ca377fc(axStack_40,xRam000000011ce15ef0,xVar5,xVar6,iVar4);
    func_0x00011d3c1450(0,axStack_40,xRam000000011ce15ef8,0x260);
  }
  return;
}
