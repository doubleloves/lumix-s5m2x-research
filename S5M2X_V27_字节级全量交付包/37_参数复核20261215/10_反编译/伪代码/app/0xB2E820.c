
xunknown8 F_B2E820(int8 param_1)

{
  uint1 uVar1;
  char cVar2;
  xunknown8 xVar3;
  uint4 uStack_4;
  
  cVar2 = *(char *)(param_1 + 0x534);
  xVar3 = F_B2DF40(*(xunknown8 *)(*(int8 *)(param_1 + 8) + 0x10),&uStack_4);
  if (-1 < (int4)xVar3) {
    uStack_4 = uStack_4 & 0xfffffffe;
    if (uStack_4 == 0) {
      return 6;
    }
    uVar1 = cVar2 + 1;
    if (*(uint1 *)(param_1 + 0x535) == uVar1) {
      param_1 = param_1 + (uint8)*(uint1 *)(param_1 + 0x534) * 4;
      *(uint4 *)(param_1 + 0x130) = *(uint4 *)(param_1 + 0x130) | uStack_4;
      return xVar3;
    }
    *(uint1 *)(param_1 + 0x534) = uVar1;
    *(uint4 *)(param_1 + (uint8)uVar1 * 4 + 0x130) = uStack_4;
    xVar3 = func_0x00011d56a470(*(xunknown8 *)(param_1 + 0x10),*(xunknown8 *)(param_1 + 0x128));
  }
  return xVar3;
}
