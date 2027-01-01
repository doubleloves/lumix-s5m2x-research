
void F_4EA8F0(int4 *param_1,xunknown8 param_2)

{
  uint4 uVar1;
  int8 iVar2;
  uint4 *puVar3;
  char cVar4;
  int4 iVar5;
  xunknown1 axStack_c [2];
  xunknown2 xStack_a;
  int8 iStack_8;
  
  func_0x00011d274c90(param_2,&iStack_8);
  func_0x00011d2bce60(*(xunknown2 *)(iStack_8 + 0x24),*(xunknown2 *)(iStack_8 + 0x26),axStack_c,&xStack_a);
  iVar2 = iRam000000011cf20ab0;
  *(xunknown1 *)(iRam000000011cf20ab0 + 0x134) = 1;
  *(xunknown1 *)(param_1 + 2) = 0;
  *(xunknown1 *)((int8)param_1 + 9) = 0;
  *(xunknown1 *)((int8)param_1 + 10) = 0;
  *(xunknown1 *)(param_1 + 3) = 0;
  *(xunknown1 *)(param_1 + 0xe) = 0;
  *(xunknown1 *)((int8)param_1 + 0x39) = 0;
  *(xunknown2 *)((int8)param_1 + 0x3a) = xStack_a;
  *(xunknown1 *)(param_1 + 0xf) = 0;
  param_1[1] = 0;
  iVar5 = func_0x00011d272d20(param_2);
  *param_1 = iVar5;
  puVar3 = puRam000000011cf20ab8;
  uVar1 = *puRam000000011cf20ab8;
  if (uVar1 < 5) {
    *(xunknown1 *)(iVar2 + 0x74) = 1;
    *pxRam000000011cf20ac0 = 1;
    *puVar3 = uVar1 + 1;
  }
  else if (*pcRam000000011cf20ac8 == '\0') goto code_r0x00011cf209ac;
  *(xunknown1 *)((int8)param_1 + 0x39) = 1;
  *pcRam000000011cf20ac8 = '\0';
code_r0x00011cf209ac:
  if (*pcRam000000011cf20ad0 != '\0') {
    *pcRam000000011cf20ad0 = '\0';
  }
  cVar4 = func_0x00011d2768c0(0xe);
  if (((cVar4 != '\0') ||
      (((cVar4 = func_0x00011d2768c0(0xc), cVar4 != '\0' && (cVar4 = func_0x00011d272230(param_2), cVar4 == '\0')) &&
       (cVar4 = func_0x00011d272160(param_2), cVar4 == '\0')))) || (cVar4 = func_0x00011d37b620(), cVar4 != '\0')) {
    *(xunknown1 *)(param_1 + 0xf) = 1;
  }
  iVar5 = *param_1;
  if (iVar5 != *piRam000000011cf20ad8) {
    if (iVar5 + 0xeffffffaU < 4) {
      cVar4 = func_0x00011d278510();
      if (cVar4 == '\0') {
        func_0x00011d2159d0(0);
        iVar5 = *param_1;
      }
      else {
        func_0x00011d2159d0(1);
        iVar5 = *param_1;
      }
    }
    *piRam000000011cf20ad8 = iVar5;
  }
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  return;
}
