
xunknown8 F_10CDBF0(uint4 *param_1)

{
  uint4 uVar1;
  uint4 *puVar2;
  
  puVar2 = puRam000000011db03cc0;
  if (*piRam000000011db03cb8 == 1) {
    *puRam000000011db03cc0 = *param_1 & 0xfffffffe;
    puVar2[1] = param_1[1] & 0xfffffffe;
    puVar2[2] = param_1[2];
    puVar2[3] = param_1[3];
    puVar2[4] = param_1[4];
    puVar2[5] = param_1[5];
    puVar2[6] = param_1[6];
    puVar2[7] = param_1[7];
    puVar2[8] = param_1[8];
    puVar2[9] = param_1[9];
    puVar2[10] = param_1[10];
    puVar2[0xb] = param_1[0xb];
    puVar2[0xc] = param_1[0xc];
    puVar2[0xd] = param_1[0xd];
    puVar2[0xe] = param_1[0xe];
    puVar2[0xf] = param_1[0xf];
    uVar1 = param_1[0x11];
    puVar2[0x10] = param_1[0x10];
    puVar2[0x11] = uVar1;
    return 0x1000000;
  }
  return 0x1000001;
}
