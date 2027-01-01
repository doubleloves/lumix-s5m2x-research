
xunknown8 F_99D580(uint8 param_1,int8 param_2)

{
  char *pcVar1;
  xunknown8 xVar2;
  char *pcVar3;
  
  pcVar3 = *(char **)(iRam000000011d3d3608 + (param_1 & 0xffffffff) * 8);
  xVar2 = func_0x00011ca363ac(xRam000000011d3d3610);
  pcVar1 = pcVar3 + 6;
  param_2 = param_2 + (int8)pcVar3 * -4;
  do {
    while (*pcVar3 < '\0') {
      *(xunknown4 *)(param_2 + (int8)pcVar3 * 4) = 1;
      pcVar3 = pcVar3 + 1;
      if (pcVar3 == pcVar1) goto code_r0x00011d3d35e4;
    }
    *(xunknown4 *)(param_2 + (int8)pcVar3 * 4) = 0;
    pcVar3 = pcVar3 + 1;
  } while (pcVar3 != pcVar1);
code_r0x00011d3d35e4:
  func_0x00011ca379dc(xRam000000011d3d3610);
  func_0x00011ca368cc(xVar2);
  return 4;
}
