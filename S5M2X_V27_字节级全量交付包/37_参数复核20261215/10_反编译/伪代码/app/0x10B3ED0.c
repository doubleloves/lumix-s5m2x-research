
xunknown8 F_10B3ED0(uint4 param_1)

{
  int8 iVar1;
  code *pcVar2;
  int8 iVar3;
  
  iVar1 = iRam000000011daea010;
  param_1 = param_1 & 0xff;
  if (2 < param_1) {
    if (((*(uint2 *)*pxRam000000011dae9ff8 >> 2 & 1) != 0) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011daea008,0xf2,xRam000000011daea000,param_1);
    }
    return 0x12000001;
  }
  iVar3 = ((int8)(int4)param_1 + 0x10) * 0x100;
  if ((*(uint4 *)(iRam000000011daea010 + iVar3 + 4) & 3) == 2) {
    *(uint4 *)(iRam000000011daea010 + iVar3) = *(uint4 *)(iRam000000011daea010 + iVar3) | 1;
    func_0x00011ca377ec(100);
    *(uint4 *)(iVar1 + iVar3) = *(uint4 *)(iVar1 + iVar3) & 0xfffffffe;
    *(xunknown4 *)(iRam000000011daea020 + (int8)(int4)param_1 * 4) = 0;
    return 0;
  }
  if (((*(uint2 *)*pxRam000000011dae9ff8 >> 2 & 1) != 0) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011daea018,0xff,xRam000000011daea000,param_1);
  }
  return 0x12000005;
}
