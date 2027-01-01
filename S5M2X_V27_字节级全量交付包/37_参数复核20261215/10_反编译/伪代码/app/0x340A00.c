
void F_340A00(void)

{
  uint1 uVar1;
  
  *pxRam000000011cd76a48 = 1;
  uVar1 = *puRam000000011cd76a50;
  *(xunknown4 *)(iRam000000011cd76a58 + (uint8)uVar1 * 0x30c8) = 0;
  *puRam000000011cd76a60 = uVar1;
  return;
}
