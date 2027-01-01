
int8 F_9D5870(int2 param_1,int4 param_2)

{
  code *pcVar1;
  int8 iVar2;
  int8 iVar3;
  
  iVar3 = (int8)param_1;
  if (((*puRam000000011d40b9d8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d40b9e0 >> 3 & 1) != 0)) {
    pcVar1 = (code *)func_0x00011ca368dc();
    if (pcVar1 != (code *)0x0) {
      iVar2 = iRam000000011d40b9e8 + iVar3 * 0x2d0;
      (*pcVar1)(xRam000000011d40ba00,xRam000000011d40b9f8,0x1da8,xRam000000011d40b9f0,*(xunknown4 *)(iVar2 + 0x7c),
                param_2,(int8)*(int2 *)(iVar2 + 4));
    }
    if ((((*puRam000000011d40b9d8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d40b9e0 >> 3 & 1) != 0)) &&
       (pcVar1 = (code *)func_0x00011ca368dc(), pcVar1 != (code *)0x0)) {
      iVar2 = iRam000000011d40b9e8 + iVar3 * 0x2d0;
      (*pcVar1)(xRam000000011d40ba10,xRam000000011d40b9f8,0x1da9,xRam000000011d40b9f0,*(xunknown2 *)(iVar2 + 0x48),
                (int8)*(int2 *)(iRam000000011d40ba08 + (uint8)*(uint2 *)(iVar2 + 0x50) * 0x2e0 + 0x2b0),
                (int8)*(int2 *)(iVar2 + 4));
    }
  }
  iVar2 = iRam000000011d40b9e8 + iVar3 * 0x2d0;
  iVar3 = 0;
  if (param_2 != *(int4 *)(iVar2 + 0x7c)) {
    iVar3 = (uint8)((uint4)*(uint2 *)(iVar2 + 0x48) ==
                   (int4)*(int2 *)(iRam000000011d40ba08 + (uint8)*(uint2 *)(iVar2 + 0x50) * 0x2e0 + 0x2b0)) << 2;
  }
  return iVar3;
}
