
xunknown8 F_1862B0(xunknown8 param_1,int8 param_2,xunknown4 *param_3,xunknown8 param_4)

{
  xunknown4 xVar1;
  int4 iVar2;
  char cVar3;
  char cVar4;
  xunknown8 xVar5;
  xunknown8 xVar6;
  xunknown4 xVar7;
  
  if (param_3 == (xunknown4 *)0x0) {
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f953b80,0x102);
    func_0x00011f570380(0,0x11f9c1808,0x11f9bcd80,1,0x11f9bdbe0,0x103);
    return 1;
  }
  xVar1 = *(xunknown4 *)(param_2 + 0x21c);
  xVar5 = *(xunknown8 *)(param_2 + 0x220);
  cVar3 = *(char *)(param_2 + 0x24);
  cVar4 = *(char *)(param_2 + 0x218);
  xVar6 = *(xunknown8 *)(param_2 + 0x228);
  xVar7 = func_0x00011f561260(*(xunknown4 *)(param_2 + 0x400));
  *param_3 = xVar7;
  if (*(int4 *)(param_2 + 4) == 2) {
    param_3[1] = 6;
    *(xunknown8 *)(param_3 + 2) = xRam000000011f9bdbb8;
    iVar2 = *(int4 *)(param_2 + 4);
  }
  else {
    xVar7 = 4;
    if (cVar3 != '\0') {
      xVar7 = 1;
    }
    param_3[1] = xVar7;
    *(xunknown8 *)(param_3 + 2) = xRam000000011f9bdbb8;
    iVar2 = *(int4 *)(param_2 + 4);
  }
  if (iVar2 != 1) {
    return 2;
  }
  if (*(int4 *)(param_2 + 0x444) == 0) {
    param_3[4] = 4;
  }
  else {
    if (*(int4 *)(param_2 + 0x444) == 1) {
      param_3[4] = 5;
      *(xunknown1 *)(param_3 + 5) = 0;
      goto joined_r0x00011f59c37c;
    }
    param_3[4] = 5;
    func_0x00011f570380(4,0x11f9c1808,0x11f9bcd40,0x11f9f25f0,0x11f953b80,0x119);
  }
  *(xunknown1 *)(param_3 + 5) = 0;
joined_r0x00011f59c37c:
  if (cVar4 == '\0') {
    param_4 = 0;
  }
  else {
    param_3[8] = xVar1;
    *(uint8 *)(param_3 + 9) =
         CONCAT26((int2)((uint8)xVar6 >> 0x20),
                  CONCAT24((int2)xVar6,CONCAT22((int2)((uint8)xVar5 >> 0x20),(int2)xVar5)));
  }
  *(xunknown8 *)(param_3 + 6) = param_4;
  param_3[0xc] = 1;
  return 0;
}
