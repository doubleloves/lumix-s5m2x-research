
uint8 F_83CC20(int8 param_1)

{
  char cVar1;
  uint8 uVar2;
  uint4 uStack_8;
  xunknown1 axStack_4 [4];
  
  cVar1 = func_0x00011d272380();
  if (cVar1 == '\0') {
    uVar2 = (uint8)puRam000000011d272c90[*(uint4 *)(param_1 + 0x1c)];
  }
  else {
    cVar1 = F_83CB20(param_1,&uStack_8,axStack_4);
    if (cVar1 != '\0') {
      return (uint8)uStack_8;
    }
    if (param_1 == 0) {
      uVar2 = (uint8)*puRam000000011d272c90;
    }
    else {
      uVar2 = F_83CC20(param_1);
    }
  }
  return uVar2;
}
