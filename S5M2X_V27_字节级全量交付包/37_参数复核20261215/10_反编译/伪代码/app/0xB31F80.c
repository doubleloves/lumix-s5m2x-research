
void F_B31F80(xunknown8 param_1,int8 param_2)

{
  uint4 uStack_4;
  
  while( true ) {
    func_0x00011d56b4a0(param_2,0x80000001,&uStack_4,0xffffffff);
    if ((int4)uStack_4 < 0) break;
    if ((uStack_4 & 1) != 0) {
      (**(code **)(param_2 + 0x10))(*(xunknown8 *)(param_2 + 0x18));
    }
  }
  func_0x00011ca36d04();
  return;
}
