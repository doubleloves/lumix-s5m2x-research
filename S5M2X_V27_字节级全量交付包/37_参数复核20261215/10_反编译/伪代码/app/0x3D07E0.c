
int4 F_3D07E0(uint4 param_1,int4 param_2)

{
  uint4 uVar1;
  int4 iVar2;
  
  iVar2 = 4;
  if (param_2 != 1) {
    iVar2 = 2;
  }
  uVar1 = func_0x00011ce06790();
  iVar2 = (param_1 & 0xffff) * iVar2 * (uVar1 & 0xff);
  func_0x00011ce3f3c0(2,xRam000000011ce06848,param_1 & 0xffff,param_2,iVar2);
  return iVar2;
}
