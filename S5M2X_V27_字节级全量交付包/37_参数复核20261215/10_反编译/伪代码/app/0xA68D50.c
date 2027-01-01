
xunknown8 F_A68D50(int2 param_1)

{
  int4 iVar1;
  code *pcVar2;
  int8 iVar3;
  
  iVar3 = iRam000000011d49ee70 + (int8)param_1 * 0x2d0;
  iVar1 = func_0x00011ca372f4(*(xunknown4 *)(iRam000000011d49ee68 + (uint8)*(uint1 *)(iVar3 + 8) * 4));
  if (iVar1 == 0) {
    func_0x00011d40ba20((int8)param_1 & 0xffffffff,8);
    if ((((*puRam000000011d49ee78 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49ee80 >> 3 & 1) != 0)) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011d49eea8,xRam000000011d49ee90,0xfc6,xRam000000011d49ee88,(int8)*(int2 *)(iVar3 + 4));
    }
    return 0;
  }
  if ((((*puRam000000011d49ee78 & 1) != 0) && ((*(uint2 *)*pxRam000000011d49ee80 >> 2 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d49eea0,0xfc0,xRam000000011d49ee98,xRam000000011d49ee90,0xfc0,xRam000000011d49ee88,
              (int8)*(int2 *)(iVar3 + 4));
  }
  return 4;
}
