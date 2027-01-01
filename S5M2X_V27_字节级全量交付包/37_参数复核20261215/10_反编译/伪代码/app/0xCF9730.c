
int4 F_CF9730(void)

{
  xunknown2 xVar1;
  int4 iVar2;
  char cVar3;
  int4 in_w3;
  xunknown4 in_w4;
  xunknown2 *in_x5;
  
  iVar2 = 0xd;
  if (in_x5 != (xunknown2 *)0x0) {
    iVar2 = func_0x00011d72f3f0();
    if (iVar2 != 0) {
      return iVar2;
    }
    cVar3 = '\0';
    if (in_w3 != 0) {
      cVar3 = (in_w3 != 1) + '\x01';
    }
    xVar1 = func_0x00011d40c500(0xffffffff,in_w4,cVar3);
    *in_x5 = xVar1;
    iVar2 = 0;
  }
  return iVar2;
}
