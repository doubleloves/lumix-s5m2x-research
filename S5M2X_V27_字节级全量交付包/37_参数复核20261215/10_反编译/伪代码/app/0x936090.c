
void F_936090(int8 param_1)

{
  uint4 uVar1;
  int8 iVar2;
  xunknown8 unaff_x19;
  xunknown1 axStack_20 [16];
  
  if (param_1 == 0) {
    func_0x00011d269dc0(0x124d);
    *(xunknown1 *)(iRam000000011d36c0f0 + 0x2f47) = 1;
  }
  else {
    func_0x00011ca370a4(iRam000000011d36c0f0 + 0x2f38,param_1,8);
    *(xunknown1 *)(iRam000000011d36c0f0 + 0x2f47) = 1;
  }
  if (*(char *)(iRam000000011cd19688 + 0x2f39) != '\x01' && *(char *)(iRam000000011cd19688 + 0x2f39) != '\x1d') {
    func_0x00011cb3f820();
  }
  iVar2 = iRam000000011cd19688;
  if (*(char *)(iRam000000011cd19688 + 0x2f38) != '0') {
    return;
  }
  func_0x00011cd18dc0(*(xunknown1 *)(iRam000000011cd19688 + 0x2f39),xRam000000011cd196a0,iRam000000011cd19688 + 0x9f8,
                      xRam000000011cd19698,iRam000000011cd19688 + 0xa00,iRam000000011cd19688 + 0xa04,
                      iRam000000011cd19688 + 0x9ae,xRam000000011cd19690,axStack_20 + 0x1c,axStack_20 + 0x1e,unaff_x19)
  ;
  *(xunknown1 *)(iRam000000011cd196a8 + 0x227) = *(xunknown1 *)(iVar2 + 0x1467);
  *(uint1 *)(iVar2 + 0x2f4c) = *(uint1 *)(iVar2 + 0x2f4c) & 0xf9 | 1;
  *(xunknown2 *)(iRam000000011cd196b0 + 0x1e34) = 0xf;
  *pxRam000000011cd196b8 = 0;
  uVar1 = *(uint1 *)(iVar2 + 0x2f39) - 1;
  if (uVar1 < 0xfd) {
                    /* WARNING: Could not recover jumptable at 0x00011cd190ec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int8)*(int2 *)(iRam000000011cd196c0 + (uint8)uVar1 * 2) * 4 + 0x11cd190f0))();
    return;
  }
  return;
}
