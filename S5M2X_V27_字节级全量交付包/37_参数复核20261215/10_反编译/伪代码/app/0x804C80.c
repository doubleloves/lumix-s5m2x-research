
void F_804C80(char param_1,int8 param_2,int8 param_3)

{
  int8 iVar1;
  int8 iVar2;
  uint4 uVar3;
  
  if (param_1 == '\x02') {
    uVar3 = (uint4)*(uint2 *)(iRam000000011d23ad58 + 0x17d76);
  }
  else if (param_1 == '\x03') {
    uVar3 = 0xff;
  }
  else if (param_1 == '\x01') {
    uVar3 = (uint4)*(uint2 *)(iRam000000011d23ad58 + 0x17d78);
  }
  else {
    func_0x00011d3c1440(0,xRam000000011d23ad60,0xad4);
    uVar3 = 0;
  }
  iVar1 = iRam000000011d23ad58;
  iVar2 = 0;
  do {
    *(int2 *)(param_2 + iVar2) = (int2)((uint8)(*(uint2 *)(iVar2 + iVar1 + 0x17d22) * uVar3 + 0x7f) / 0xff);
    *(xunknown2 *)(param_3 + iVar2) = *(xunknown2 *)(iVar2 + iVar1 + 0x17d30);
    iVar2 = iVar2 + 2;
  } while (iVar2 != 0xe);
  return;
}
