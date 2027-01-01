
xunknown4 F_31D60(void)

{
  uint4 uVar1;
  int8 iVar2;
  int4 iVar3;
  code *pcVar4;
  
  iVar3 = func_0x00010f93cef0(*pxRam000000010f957e00,5000);
  iVar2 = iRam000000010f957e20;
  if (iVar3 == 0) {
    *(uint4 *)(iRam000000010f957e20 + 0x20a4) =
         *(uint4 *)(iRam000000010f957e20 + 0x20a4) & 0xfc000000 |
         *(uint4 *)(iRam000000010f957e20 + 0x20a4) & 0xffffff | 0x2000000;
    uVar1 = *(uint4 *)(iVar2 + 0x20a4);
    *(uint4 *)(iVar2 + 0x20a4) = uVar1 & 0xf0000000 | uVar1 & 0x3ffffff | 0x8000000;
    return 0;
  }
  if (((*(uint2 *)*pxRam000000010f957e08 >> 2 & 1) != 0) &&
     (pcVar4 = (code *)func_0x00010f94ed80(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000010f957e18,0x290,xRam000000010f957e10,iVar3);
  }
  return 0xffffffff;
}
