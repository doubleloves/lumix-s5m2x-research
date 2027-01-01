
xunknown8 F_A3B730(int2 param_1,char param_2)

{
  int4 iVar1;
  code *pcVar2;
  int8 iVar3;
  xunknown1 axStack_10 [12];
  int4 iStack_4;
  
  iVar1 = (int4)param_1;
  if ((param_2 == '\x01') && (iVar3 = iRam000000011d4718f0 + (int8)iVar1 * 0x2d0, *(int4 *)(iVar3 + 0x7c) != 2)) {
    if (((*puRam000000011d4718f8 & 1) != 0) &&
       (((*(uint2 *)*pxRam000000011d471900 >> 2 & 1) != 0 &&
        (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)))) {
      (*pcVar2)(xRam000000011d471920,0x541,xRam000000011d471918,xRam000000011d471910,0x541,xRam000000011d471908,
                (int8)*(int2 *)(iVar3 + 4),*(xunknown4 *)(iVar3 + 0x7c));
    }
    return 4;
  }
  iVar3 = iRam000000011d4718f0 + (int8)iVar1 * 0x2d0;
  func_0x00011ca37254(*(xunknown4 *)(iRam000000011d471928 + (uint8)*(uint1 *)(iVar3 + 8) * 4),axStack_10);
  if (iStack_4 == 0xf) {
    if ((((*puRam000000011d4718f8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d471900 >> 3 & 1) != 0)) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011d471938,xRam000000011d471910,0x54f,xRam000000011d471908,(int8)*(int2 *)(iVar3 + 4),
                param_2);
    }
  }
  else if ((((*puRam000000011d4718f8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d471900 >> 3 & 1) != 0)) &&
          (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d471930,xRam000000011d471910,0x54c,xRam000000011d471908,(int8)*(int2 *)(iVar3 + 4));
  }
  if (param_2 == '\x01') {
    *(xunknown4 *)(iRam000000011d4718f0 + (int8)iVar1 * 0x2d0 + 0x7c) = 3;
  }
  return 0;
}
