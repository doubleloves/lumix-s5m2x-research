
void F_3E1820(char param_1,char param_2)

{
  uint4 uVar1;
  int8 iVar2;
  xunknown4 xVar3;
  
  func_0x00011d228ee0(0x5002,1);
  iVar2 = iRam000000011ce17958;
  func_0x00011ce17300(0,*(xunknown4 *)(iRam000000011ce17958 + 8));
  func_0x00011ce15e80(0x300,0xf);
  func_0x00011ce15e80(0x30c,2);
  func_0x00011ce15e80(0x311,0x2180);
  func_0x00011ce15e80(0x315,0x2180);
  func_0x00011ce15e80(0x319,0x2180);
  func_0x00011ce15e80(0x31d,0x2180);
  xVar3 = func_0x00011ca37a4c(5);
  *(xunknown1 *)(iVar2 + 0x25) = 1;
  func_0x00011ca36c9c(5,xVar3);
  uVar1 = *puRam000000011ce17960 | 0x8000;
  func_0x00011ce15e80(0x310,uVar1);
  func_0x00011ce15e80(0x314,uVar1);
  func_0x00011ce15e80(0x318,uVar1);
  func_0x00011ce15e80(0x31c,uVar1);
  func_0x00011ce142b0(0);
  func_0x00011ce06270();
  func_0x00011ce14200();
  if (param_2 == '\0') {
    func_0x00011ce15e80(0x740,0x73);
    func_0x00011ce15e80(0x748,0x73);
  }
  else {
    func_0x00011ce15e80(0x740,99);
    func_0x00011ce15e80(0x748,99);
  }
  if (param_1 == '\0') {
    return;
  }
  func_0x00011ce17640();
  return;
}
