
/* WARNING: Type propagation algorithm not settling */

xunknown8 F_AD2660(uint4 param_1,int4 *param_2)

{
  int8 iVar1;
  bool bVar2;
  int4 iVar3;
  code *pcVar4;
  xunknown8 xVar5;
  int8 iVar6;
  xunknown4 xVar7;
  xunknown8 xStack_58;
  xunknown8 xStack_50;
  uint4 uStack_48;
  xunknown8 axStack_40 [8];
  
  if (7 < param_1) {
    if ((*(uint2 *)*pxRam000000011d5089c8 >> 2 & 1) == 0) {
      return 2;
    }
    pcVar4 = (code *)func_0x00011ca368dc();
    if (pcVar4 == (code *)0x0) {
      return 2;
    }
    (*pcVar4)(xRam000000011d5089d8,0x227e,xRam000000011d5089d0,param_1);
    return 2;
  }
  if (*param_2 == 0) {
    xStack_50._0_4_ = 0;
  }
  else {
    if (*param_2 != 1) {
      if ((*(uint2 *)*pxRam000000011d5089c8 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar4 = (code *)func_0x00011ca368dc();
      if (pcVar4 == (code *)0x0) {
        return 2;
      }
      (*pcVar4)(xRam000000011d5089e0,0x228d,xRam000000011d5089d0,*param_2);
      return 2;
    }
    xStack_50._0_4_ = 1;
  }
  iVar3 = param_2[1];
  xStack_50._4_4_ = 1;
  if (iVar3 != 1) {
    if (iVar3 == 0) {
      xStack_50._4_4_ = 0;
    }
    else {
      if (iVar3 != 2) {
        if ((*(uint2 *)*pxRam000000011d5089c8 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar4 = (code *)func_0x00011ca368dc();
        if (pcVar4 == (code *)0x0) {
          return 2;
        }
        (*pcVar4)(xRam000000011d5089e8,0x229f,xRam000000011d5089d0,param_2[1]);
        return 2;
      }
      xStack_50._4_4_ = 3;
    }
  }
  uStack_48 = param_2[2];
  if (uStack_48 != 2) {
    if (uStack_48 < 3) {
      if (uStack_48 == 0) {
        uStack_48 = 0;
      }
      else if (uStack_48 != 1) goto code_r0x00011d508888;
    }
    else if ((uStack_48 != 3) && (uStack_48 != 4)) {
code_r0x00011d508888:
      if ((*(uint2 *)*pxRam000000011d5089c8 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar4 = (code *)func_0x00011ca368dc();
      if (pcVar4 == (code *)0x0) {
        return 2;
      }
      (*pcVar4)(xRam000000011d5089f0,0x22b9,xRam000000011d5089d0,param_2[2]);
      return 2;
    }
  }
  if ((param_1 & 0xfffffff9) == 0) {
    bVar2 = false;
    xVar7 = 0x43;
  }
  else {
    bVar2 = (param_1 & 0xfffffff9) == 1;
    xVar7 = 0;
    if (bVar2) {
      xVar7 = 0x43;
    }
  }
  iVar6 = 0x10;
  do {
    iVar3 = func_0x00011ca36adc(xVar7,bVar2,*(xunknown8 *)((int8)param_2 + iVar6),&xStack_58,1,0,0);
    if (iVar3 != 0) {
      if ((*(uint2 *)*pxRam000000011d5089c8 >> 2 & 1) == 0) {
        return 1;
      }
      pcVar4 = (code *)func_0x00011ca368dc();
      if (pcVar4 == (code *)0x0) {
        return 1;
      }
      xVar5 = 0x22d2;
code_r0x00011d508994:
      (*pcVar4)(xRam000000011d5089f8,xVar5,xRam000000011d5089d0,iVar3);
      return 1;
    }
    *(xunknown8 *)(iVar6 + (int8)&xStack_50) = xStack_58;
    iVar3 = func_0x00011ca36adc(xVar7,bVar2,*(xunknown8 *)((int8)param_2 + iVar6 + 0x20),&xStack_58,1,0,0);
    if (iVar3 != 0) {
      if ((*(uint2 *)*pxRam000000011d5089c8 >> 2 & 1) == 0) {
        return 1;
      }
      pcVar4 = (code *)func_0x00011ca368dc();
      if (pcVar4 == (code *)0x0) {
        return 1;
      }
      xVar5 = 0x22d9;
      goto code_r0x00011d508994;
    }
    iVar1 = iVar6 + 8;
    *(xunknown8 *)((int8)axStack_40 + iVar6 + 0x10) = xStack_58;
    iVar6 = iVar1;
    if (iVar1 == 0x30) {
      iVar3 = func_0x00011dac6bc0(param_1,&xStack_50);
      if (iVar3 == 0) {
        return 0;
      }
      if (((*(uint2 *)*pxRam000000011d5089c8 >> 2 & 1) == 0) ||
         (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 == (code *)0x0)) {
        return 2;
      }
      (*pcVar4)(xRam000000011d508a00,0x22e1,xRam000000011d5089d0,iVar3);
      return 2;
    }
  } while( true );
}
