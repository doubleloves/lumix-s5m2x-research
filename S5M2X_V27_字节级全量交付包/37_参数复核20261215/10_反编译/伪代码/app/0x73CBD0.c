
xunknown8 F_73CBD0(uint4 *param_1,xunknown8 param_2)

{
  char cVar1;
  uint2 uVar2;
  xunknown8 xVar3;
  
  xVar3 = 1;
  if (*pcRam000000011d173128 != '\0') {
    cVar1 = *(char *)((int8)param_1 + 5);
    *puRam000000011d173130 = *param_1;
    *pxRam000000011d173138 = 0;
    uVar2 = *puRam000000011d173140;
    if (cVar1 == '\0') {
      uVar2 = uVar2 + 1;
      *puRam000000011d173140 = uVar2;
    }
    cVar1 = (char)param_1[1];
    if ((uint4)uVar2 % 3 == 1) {
      if (cVar1 == '\0') {
        func_0x00011d171fe0(xRam000000011d173150);
      }
      else {
        func_0x00011d172a20(xRam000000011d173150);
      }
    }
    else if ((uint4)uVar2 % 3 == 2) {
      if (cVar1 == '\0') {
        func_0x00011d171fe0(xRam000000011d173158);
      }
      else {
        func_0x00011d172a20(xRam000000011d173158);
      }
    }
    else if (cVar1 == '\0') {
      func_0x00011d171fe0(xRam000000011d173148);
    }
    else {
      func_0x00011d172a20(xRam000000011d173148);
    }
    if (*param_1 < 0x1a) {
                    /* WARNING: Could not recover jumptable at 0x00011d172d04. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      xVar3 = (*(code *)((int8)*(int2 *)(iRam000000011d173160 + (uint8)*param_1 * 2) * 4 + 0x11d172d08))();
      return xVar3;
    }
    xVar3 = 2;
    *puRam000000011d173130 = 0xffff;
    if ((char)param_1[1] != '\0') {
      func_0x00011d172b00(param_2);
      return 2;
    }
  }
  return xVar3;
}
