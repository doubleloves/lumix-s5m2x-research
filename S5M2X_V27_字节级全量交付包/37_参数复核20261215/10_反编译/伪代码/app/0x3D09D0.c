
/* WARNING: Removing unreachable block (ram,0x00011ce3f468) */
/* WARNING: Removing unreachable block (ram,0x00011ce3f470) */
/* WARNING: Removing unreachable block (ram,0x00011ce3f478) */
/* WARNING: Removing unreachable block (ram,0x00011ce3f584) */
/* WARNING: Removing unreachable block (ram,0x00011ce3f5a4) */
/* WARNING: Removing unreachable block (ram,0x00011ce3f52c) */
/* WARNING: Removing unreachable block (ram,0x00011ce3f45c) */
/* WARNING: Removing unreachable block (ram,0x00011ce3f464) */
/* WARNING: Removing unreachable block (ram,0x00011ce3f51c) */
/* WARNING: Removing unreachable block (ram,0x00011ce3f524) */
/* WARNING: Removing unreachable block (ram,0x00011ce3f58c) */
/* WARNING: Removing unreachable block (ram,0x00011ce3f578) */
/* WARNING: Removing unreachable block (ram,0x00011ce3f598) */

void F_3D09D0(uint4 param_1,xunknown8 param_2,xunknown8 param_3,xunknown8 param_4,xunknown8 param_5,xunknown8 param_6,
             xunknown8 param_7,xunknown8 param_8)

{
  uint4 uVar1;
  xunknown4 xVar2;
  xunknown8 xVar3;
  xunknown8 xVar4;
  int8 iVar5;
  char cVar6;
  xunknown1 *pxStack_100;
  xunknown1 *pxStack_f8;
  uint8 *puStack_f0;
  xunknown8 xStack_e8;
  xunknown4 axStack_d8 [2];
  uint8 uStack_30;
  xunknown8 xStack_28;
  xunknown8 xStack_20;
  xunknown8 xStack_18;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  xVar3 = xRam000000011ce069e8;
  uStack_30 = (uint8)(param_1 & 0xff);
  uVar1 = *puRam000000011ce3f5e8;
  if ((uVar1 != 0) && ((uVar1 == 0xffffffff || ((uVar1 & 1) != 0)))) {
    xVar2 = *pxRam000000011ce3f5f0;
    xStack_28 = param_4;
    xStack_20 = param_5;
    xStack_18 = param_6;
    xStack_10 = param_7;
    xStack_8 = param_8;
    cVar6 = func_0x00011ce40fb0(xVar2);
    xVar4 = xRam000000011ce3f5b0;
    func_0x00011d3a9a10(axStack_d8);
    func_0x00011d130240(xRam000000011ce3f5f8,xVar4,axStack_d8[0],(cVar6 == '\0') + ':');
    iVar5 = iRam000000011ce3f600;
    puStack_f0 = &uStack_30;
    xStack_e8 = 0xffffff80ffffffd0;
    pxStack_100 = (xunknown1 *)register0x00000008;
    pxStack_f8 = (xunknown1 *)register0x00000008;
    func_0x00011ca36c2c(iRam000000011ce3f600,xVar3,&pxStack_100);
    *(xunknown1 *)(iVar5 + 0xbd) = 0xd;
    *(xunknown1 *)(iVar5 + 0xbe) = 10;
    *(xunknown1 *)(iVar5 + 0xbf) = 0;
    func_0x00011d130170(iVar5);
    if (cVar6 != '\0') {
      func_0x00011ce41000(xVar2);
      return;
    }
  }
  return;
}
