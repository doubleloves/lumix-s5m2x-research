
void F_83C550(void)

{
  uint1 *puVar1;
  
  *pxRam000000011d2725c0 = 1;
  puVar1 = puRam000000011d2725d0;
  *puRam000000011d2725c8 = (uint4)*puRam000000011d2725d0;
  *puRam000000011d2725d8 = (uint4)puVar1[1];
  *puRam000000011d2725e0 = (uint4)puVar1[2];
  *pxRam000000011d2725e8 = 0;
  *pxRam000000011d2725f0 = 0;
  *pxRam000000011d2725f8 = 0;
  return;
}
