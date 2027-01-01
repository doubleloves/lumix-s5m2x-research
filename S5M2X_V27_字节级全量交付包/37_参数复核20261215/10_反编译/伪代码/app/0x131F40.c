
void F_131F40(int8 param_1)

{
  int4 iVar1;
  xunknown8 xStack_8;
  
  *(xunknown1 *)(param_1 + 0x10) = 0;
  xStack_8 = 0xdeadcafebeef0001;
  iVar1 = func_0x00011ca36d24(0x400080c08,&xStack_8,8);
  if (iVar1 == 0) {
    *(xunknown1 *)(param_1 + 0x10) = 1;
  }
  return;
}
