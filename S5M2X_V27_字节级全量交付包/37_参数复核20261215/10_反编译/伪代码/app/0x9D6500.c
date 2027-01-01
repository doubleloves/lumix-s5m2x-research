
uint4 F_9D6500(uint8 param_1,uint4 param_2,int4 param_3)

{
  uint4 uVar1;
  uint4 *puVar2;
  int4 iVar3;
  uint4 uVar4;
  code *pcVar5;
  uint4 uVar6;
  xunknown1 axStack_18 [12];
  uint4 uStack_c;
  int4 iStack_8;
  uint4 uStack_4;
  
  param_2 = param_2 & 0xffff;
  iVar3 = func_0x00011d40bdc0(param_1,axStack_18,1);
  puVar2 = puRam000000011d40c8e0;
  if (iVar3 == 0) {
    uVar1 = *puRam000000011d40c8e0;
  }
  else {
    uVar1 = *puRam000000011d40c8e0;
    if (((uVar1 & 1) != 0) && ((*(uint2 *)*pxRam000000011d40c8e8 >> 2 & 1) != 0)) {
      pcVar5 = (code *)func_0x00011ca368dc();
      if (pcVar5 != (code *)0x0) {
        (*pcVar5)(xRam000000011d40c908,0xb99,xRam000000011d40c900,xRam000000011d40c8f8,0xb99,xRam000000011d40c8f0,
                  param_1 & 0xffffffff,param_2);
      }
      uVar1 = *puVar2;
    }
  }
  if (param_3 == 0) {
    uVar6 = 0;
    uVar4 = 0;
    if (uStack_4 == 0) {
code_r0x00011d40c648:
      uVar4 = uVar4 + 1;
    }
    else {
      uVar6 = 0;
      if (uStack_4 != 0) {
        uVar6 = ((param_2 - 1) + uStack_4) / uStack_4;
      }
      uVar6 = uVar6 * uStack_4;
      uVar4 = 0;
      if (uStack_c != 0) {
        uVar4 = (uVar6 * iStack_8) / uStack_c;
      }
      uVar4 = (int4)((uVar4 & 0xffff) + 0x1ff) >> 9;
      if ((uVar4 & 1) == 0) goto code_r0x00011d40c648;
    }
    iVar3 = 0x200;
    goto code_r0x00011d40c5e0;
  }
  if ((param_1 & 0xf0000) == 0) {
    uVar4 = 0;
    uVar6 = param_2;
    if (uStack_c != 0) {
      uVar4 = (param_2 * iStack_8) / uStack_c;
    }
code_r0x00011d40c558:
    if (param_3 != 1) {
      uVar4 = (uVar4 & 0xffff) + 0x3f >> 6;
      iVar3 = 0x40;
      goto code_r0x00011d40c5e0;
    }
    uVar4 = (int4)((uVar4 & 0xffff) + 0x7f) >> 7;
    if ((uVar4 & 1) != 0) {
      iVar3 = 0x80;
      goto code_r0x00011d40c5e0;
    }
  }
  else {
    if (uStack_4 != 0) {
      uVar6 = 0;
      if (uStack_4 != 0) {
        uVar6 = ((param_2 - 1) + uStack_4) / uStack_4;
      }
      uVar6 = uVar6 * uStack_4;
      uVar4 = 0;
      if (uStack_c != 0) {
        uVar4 = (uVar6 * iStack_8) / uStack_c;
      }
      goto code_r0x00011d40c558;
    }
    if (param_3 != 1) {
      uVar6 = 0;
      uVar4 = 0;
      iVar3 = 0x40;
      goto code_r0x00011d40c5e0;
    }
    uVar4 = 0;
    uVar6 = 0;
  }
  uVar4 = uVar4 + 1;
  iVar3 = 0x80;
code_r0x00011d40c5e0:
  uVar4 = iVar3 * uVar4 & 0xffff;
  if (((uVar1 >> 2 & 1) == 0) || ((*(uint2 *)*pxRam000000011d40c8e8 >> 3 & 1) == 0)) {
    return uVar4;
  }
  pcVar5 = (code *)func_0x00011ca368dc();
  if (pcVar5 != (code *)0x0) {
    (*pcVar5)(xRam000000011d40c910,xRam000000011d40c8f8,0xbb1,xRam000000011d40c8f0);
  }
  puVar2 = puRam000000011d40c8e0;
  if ((*puRam000000011d40c8e0 >> 2 & 1) != 0) {
    if ((*(uint2 *)*pxRam000000011d40c8e8 >> 3 & 1) == 0) {
      return uVar4;
    }
    pcVar5 = (code *)func_0x00011ca368dc();
    if (pcVar5 != (code *)0x0) {
      (*pcVar5)(xRam000000011d40c918,xRam000000011d40c8f8,0xbb2,xRam000000011d40c8f0);
    }
    if ((*puVar2 & 4) == 0) {
      return uVar4;
    }
    if ((*(uint2 *)*pxRam000000011d40c8e8 >> 3 & 1) == 0) {
      return uVar4;
    }
    pcVar5 = (code *)func_0x00011ca368dc();
    if (pcVar5 != (code *)0x0) {
      (*pcVar5)(xRam000000011d40c920,xRam000000011d40c8f8,0xbb3,xRam000000011d40c8f0,param_1 & 0xffffffff,param_2);
    }
  }
  puVar2 = puRam000000011d40c8e0;
  if (((*puRam000000011d40c8e0 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d40c8e8 >> 3 & 1) != 0)) {
    pcVar5 = (code *)func_0x00011ca368dc();
    if (pcVar5 != (code *)0x0) {
      (*pcVar5)(xRam000000011d40c928,xRam000000011d40c8f8,0xbb4,xRam000000011d40c8f0,uStack_4,uStack_c,iStack_8);
    }
    if (((*puVar2 & 4) != 0) && ((*(uint2 *)*pxRam000000011d40c8e8 >> 3 & 1) != 0)) {
      pcVar5 = (code *)func_0x00011ca368dc();
      if (pcVar5 != (code *)0x0) {
        (*pcVar5)(xRam000000011d40c930,xRam000000011d40c8f8,0xbb5,xRam000000011d40c8f0,param_2,uVar6,uVar4);
      }
      if ((((*puRam000000011d40c8e0 >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d40c8e8 >> 3 & 1) != 0)) &&
         (pcVar5 = (code *)func_0x00011ca368dc(), pcVar5 != (code *)0x0)) {
        (*pcVar5)(xRam000000011d40c910,xRam000000011d40c8f8,0xbb6,xRam000000011d40c8f0);
        return uVar4;
      }
    }
  }
  return uVar4;
}
