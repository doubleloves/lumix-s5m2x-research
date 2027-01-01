
xunknown8 F_AFF0C0(uint4 param_1)

{
  xunknown8 xVar1;
  xunknown8 xVar2;
  
  xVar1 = xRam000000011d535120;
  xVar2 = func_0x00011ca363ac(xRam000000011d535120);
  *(uint4 *)(iRam000000011d535128 + 0x6000) =
       (param_1 & 1) << 0xc | *(uint4 *)(iRam000000011d535128 + 0x6000) & 0xffffefff;
  func_0x00011ca379dc(xVar1);
  func_0x00011ca368cc(xVar2);
  return 0;
}
