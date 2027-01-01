
xunknown1 * F_140EE0(uint4 param_1,xunknown1 *param_2)

{
  int8 *piVar1;
  xunknown1 *pxVar2;
  
  piVar1 = piRam000000011cb76ff8;
  if (param_1 < 0x1000) {
    if (param_1 - 1 < 0x242) {
                    /* WARNING: Could not recover jumptable at 0x00011cb76f58. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      pxVar2 = (xunknown1 *)
               (*(code *)((int8)*(char *)(iRam000000011cb76ff0 + (uint8)(param_1 - 1)) * 4 + 0x11cb76f5c))();
      return pxVar2;
    }
  }
  else if (param_1 < 0x2000) {
    if (param_1 < 0x11a4) {
      if ((0x1017 < param_1) || (param_1 - 0x1001 < 0xd)) {
code_r0x00011cb76f34:
        *param_2 = *(xunknown1 *)*piRam000000011cb76ff8;
        param_2[1] = *(xunknown1 *)(*piVar1 + 1);
        param_2[2] = *(xunknown1 *)(*piVar1 + 2);
        param_2[3] = *(xunknown1 *)(*piVar1 + 3);
        *(xunknown2 *)(param_2 + 4) = *(xunknown2 *)piVar1[1];
        *(xunknown2 *)(param_2 + 6) = *(xunknown2 *)(piVar1[1] + 2);
        *(xunknown2 *)(param_2 + 8) = *(xunknown2 *)(piVar1[1] + 4);
        *(xunknown2 *)(param_2 + 10) = *(xunknown2 *)(piVar1[1] + 6);
        *(xunknown2 *)(param_2 + 0xc) = *(xunknown2 *)(piVar1[1] + 8);
        *(xunknown2 *)(param_2 + 0xe) = *(xunknown2 *)(piVar1[1] + 10);
        *(xunknown2 *)(param_2 + 0x10) = *(xunknown2 *)(piVar1[1] + 0xc);
        *(xunknown2 *)(param_2 + 0x12) = *(xunknown2 *)(piVar1[1] + 0xe);
        *(xunknown2 *)(param_2 + 0x14) = *(xunknown2 *)(piVar1[1] + 0x10);
        *(xunknown2 *)(param_2 + 0x16) = *(xunknown2 *)(piVar1[1] + 0x12);
        *(xunknown2 *)(param_2 + 0x18) = *(xunknown2 *)(piVar1[1] + 0x14);
        *(xunknown2 *)(param_2 + 0x1a) = *(xunknown2 *)(piVar1[1] + 0x16);
        param_2[0x1c] = (char)piVar1[2];
        *(xunknown2 *)(param_2 + 0x1e) = *(xunknown2 *)((int8)piVar1 + 0x12);
        *(xunknown2 *)(param_2 + 0x20) = *(xunknown2 *)((int8)piVar1 + 0x14);
        *(xunknown4 *)(param_2 + 0x24) = *(xunknown4 *)piVar1[3];
        *(xunknown4 *)(param_2 + 0x28) = *(xunknown4 *)(piVar1[3] + 4);
        *(xunknown4 *)(param_2 + 0x2c) = *(xunknown4 *)(piVar1[3] + 8);
        *(xunknown4 *)(param_2 + 0x30) = *(xunknown4 *)(piVar1[3] + 0xc);
        return param_2;
      }
    }
    else if ((0x11a8 < param_1) && ((param_1 < 0x11bd || (param_1 - 0x120f < 0x32)))) goto code_r0x00011cb76f34;
  }
  return (xunknown1 *)0x0;
}
