
void F_3C9610(void)

{
  xunknown4 xVar1;
  xunknown1 *pxVar2;
  int4 iVar3;
  xunknown1 axStack_20 [32];
  
  pxVar2 = pxRam000000011cdff680;
  xVar1 = *pxRam000000011cdff678;
  do {
    do {
      *pxVar2 = 0;
      func_0x00011cdfe860();
      iVar3 = func_0x00011cb65780(xVar1,axStack_20,0xffffffff);
    } while (iVar3 != 0);
    do {
      *pxVar2 = 1;
      F_3C9460(axStack_20);
      *pxVar2 = 0;
      func_0x00011cdfe860();
      iVar3 = func_0x00011cb65780(xVar1,axStack_20,0xffffffff);
    } while (iVar3 == 0);
  } while( true );
}
