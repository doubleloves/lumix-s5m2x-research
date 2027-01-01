
char F_88B190(uint4 param_1)

{
  char cVar1;
  
  param_1 = param_1 & 0xf00;
  cVar1 = '\x03';
  if ((param_1 != 0x300) && (cVar1 = '\x04', param_1 != 0x400)) {
    cVar1 = (param_1 == 0x200) + '\x01';
  }
  return cVar1;
}
