
void F_B2E510(xunknown8 param_1,int8 param_2)

{
  uint1 uVar1;
  uint1 uVar2;
  int4 iVar3;
  uint4 uVar4;
  xunknown8 *pxVar5;
  
code_r0x00011d564528:
  iVar3 = func_0x00011d56a4a0(*(xunknown8 *)(param_2 + 0x10),*(xunknown8 *)(param_2 + 0x128));
  if (-1 < iVar3 && iVar3 != 0x13) {
    do {
      if (*(int4 *)(param_2 + 0x120) != 0) break;
      uVar1 = *(uint1 *)(param_2 + 0x535);
      uVar2 = uVar1 + 1;
      *(uint1 *)(param_2 + 0x535) = uVar2;
      pxVar5 = (xunknown8 *)(param_2 + 0x18);
      *(uint4 *)(param_2 + 0x530) = (uint4)*(uint1 *)(param_2 + 0x534) - (uint4)uVar1 & 0xff;
      uVar4 = *(uint4 *)(param_2 + (uint8)uVar2 * 4 + 0x130);
      do {
        if (((uVar4 & 1) != 0) && ((code *)*pxVar5 != (code *)0x0)) {
          (*(code *)*pxVar5)(*(xunknown8 *)(param_2 + 8));
        }
        uVar4 = uVar4 >> 1;
        if (uVar4 == 0) goto code_r0x00011d564528;
        pxVar5 = pxVar5 + 1;
      } while ((xunknown8 *)(param_2 + 0x818) != pxVar5);
      iVar3 = func_0x00011d56a4a0(*(xunknown8 *)(param_2 + 0x10),*(xunknown8 *)(param_2 + 0x128));
    } while (-1 < iVar3 && iVar3 != 0x13);
  }
  func_0x00011ca36d04();
  return;
}
