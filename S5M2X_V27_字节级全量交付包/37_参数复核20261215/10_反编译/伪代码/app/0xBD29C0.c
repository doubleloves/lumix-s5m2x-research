
int4 F_BD29C0(int8 param_1,int8 param_2,xunknown8 param_3)

{
  xunknown4 xVar1;
  int4 iVar2;
  xunknown8 xVar3;
  
  if (param_1 == 0) {
    func_0x00011ca37134(0,xRam000000011d608b28,0x18c,xRam000000011d608b20);
    return 4;
  }
  xVar1 = *(xunknown4 *)(param_1 + 4);
  if (param_2 == 0) {
    func_0x00011ca37134(0,xRam000000011d608b28,0x19c,xRam000000011d608b30);
    return 4;
  }
  iVar2 = func_0x00011da7d380(xVar1);
  if (iVar2 == 0) {
    iVar2 = func_0x00011da7d500();
    if (iVar2 == 0) {
      iVar2 = func_0x00011da7d540(xVar1);
      if (iVar2 == 0) {
        iVar2 = func_0x00011da7d580(xVar1);
        if (iVar2 == 0) {
          iVar2 = func_0x00011da7d390(xVar1,0x10,param_3,param_1,param_2);
          if (iVar2 == 0) {
            return 0;
          }
          xVar3 = 0x1c2;
        }
        else {
          xVar3 = 0x1b7;
        }
      }
      else {
        xVar3 = 0x1ae;
      }
      goto code_r0x00011d608a10;
    }
  }
  else {
    iVar2 = 6;
  }
  xVar3 = 0x1a4;
code_r0x00011d608a10:
  func_0x00011ca37134(0,xRam000000011d608b28,xVar3,xRam000000011d608b38,iVar2);
  return iVar2;
}
