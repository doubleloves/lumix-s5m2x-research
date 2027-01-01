
/* WARNING: Possible PIC construction at 0x00011d238f70: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d238fb0: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011d238f74) */
/* WARNING: Removing unreachable block (ram,0x00011d238fb4) */

xunknown1  [16] F_802C90(uint4 param_1,int4 *param_2,int8 param_3)

{
  xunknown1 xVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  int4 iVar5;
  xunknown1 *pxVar6;
  uint4 uVar7;
  uint4 uVar8;
  uint4 uVar9;
  char cVar10;
  int8 iVar11;
  uint8 uVar12;
  xunknown1 axVar13 [16];
  xunknown1 axVar14 [16];
  
  uVar7 = *(uint4 *)(param_3 + 0x1b14);
  if ((*param_2 == 0) && (param_2[2] != -1)) {
    iVar11 = func_0x00011d26c890();
    uVar9 = 0x32;
    if (*(char *)(iVar11 + 0x719) == '\0') {
      uVar9 = 100;
    }
    uVar8 = 0x32;
    if (*(char *)(iVar11 + 0x71a) == '\0') {
      uVar8 = 100;
    }
  }
  else {
    uVar8 = 100;
    uVar9 = 100;
  }
  if ((param_1 < 0x109) && (param_3 != 0)) {
    uVar12 = (uint8)param_1;
    iVar11 = iRam000000011d239010 + uVar12 * 0x9a00;
    if (*(char *)(iVar11 + 0x6754) != '\0') {
      func_0x00011d262960(param_2,iRam000000011d239010 + (uint8)param_1 * 0x9a00 + 0x6754);
      *(xunknown4 *)(param_3 + 0x1b10) = 0;
      if (*(int8 *)(param_3 + 0x1b38) == 0) {
        iVar5 = *(int4 *)(iVar11 + 0x6774);
code_r0x00011d238ee0:
        *(bool *)(param_3 + 0x1b28) = iVar5 == 1;
      }
      else {
        iVar5 = 1;
        if (*(int4 *)(iVar11 + 0x6774) == 1) goto code_r0x00011d238ee0;
      }
      if (*param_2 == 1) {
        iVar11 = iRam000000011d239010 + uVar12 * 0x9a00;
        *(xunknown4 *)(param_3 + 0x1b2c) = *(xunknown4 *)(iVar11 + 0x688c);
        *(xunknown4 *)(param_3 + 0x1b30) = *(xunknown4 *)(iVar11 + 0x6890);
      }
      else {
        iVar11 = iRam000000011d239010 + uVar12 * 0x9a00;
        *(xunknown4 *)(param_3 + 0x1b2c) = *(xunknown4 *)(iVar11 + 0x687c);
        *(xunknown4 *)(param_3 + 0x1b30) = *(xunknown4 *)(iVar11 + 0x6880);
      }
      if ((*(char *)(param_3 + 0x1a0) == '\0') || (*(int4 *)(param_3 + 0x1b0) == 0)) {
        uVar7 = uVar7 & 0xffff;
        uVar2 = 0;
        if (*(uint4 *)(param_3 + 0x1b30) != 0) {
          uVar2 = (uint4)(*(int4 *)(param_3 + 0x114) << 0x10) / *(uint4 *)(param_3 + 0x1b30);
        }
        uVar3 = 0;
        if (*(uint4 *)(param_3 + 0x1b2c) != 0) {
          uVar3 = (uint4)(*(int4 *)(param_3 + 0x110) << 0x10) / *(uint4 *)(param_3 + 0x1b2c);
        }
        uVar4 = 0;
        if (uVar9 != 0) {
          uVar4 = (uVar3 & 0xffff) / uVar9;
        }
        uVar9 = -(int4)LZCOUNT(uVar4) + 0x1f;
        pxVar6 = (xunknown1 *)(uint8)uVar9;
        if (uVar9 < 3) {
          cVar10 = '\x1f';
          if (uVar7 != 1) {
            cVar10 = '!';
          }
          pxVar6 = (xunknown1 *)0x3;
        }
        else {
          uVar9 = 1 << (uint8)(uVar9 & 0x1f) & 0xffff;
          if (uVar7 == 1) {
            if (-(int4)LZCOUNT(uVar4) + 0x1cU < 2) {
              cVar10 = '\0';
              if (uVar9 != 0) {
                cVar10 = (char)(0xf0 / uVar9);
              }
              cVar10 = cVar10 + '\x01';
            }
            else {
              cVar10 = '\0';
              if (uVar9 != 0) {
                cVar10 = (char)(0xc0 / uVar9);
              }
              cVar10 = cVar10 + '\x01';
            }
          }
          else {
            cVar10 = '\0';
            if (uVar9 != 0) {
              cVar10 = (char)(0x100 / uVar9);
            }
            cVar10 = cVar10 + '\x01';
          }
        }
        uVar7 = 0;
        if (uVar8 != 0) {
          uVar7 = (uVar2 & 0xffff) / uVar8;
        }
        uVar7 = 0x1f - (int4)LZCOUNT(uVar7);
        if (uVar7 < 3) {
          uVar7 = 3;
        }
        uVar9 = 1 << (uint8)(uVar7 & 0x1f) & 0xffff;
        *(int4 *)(param_3 + 0x1b1c) = (int4)pxVar6;
        *(char *)(param_3 + 0x1b24) = cVar10;
        uVar8 = 0x100;
        if (*(uint4 *)(param_3 + 8) < 2) {
          uVar8 = 0x40;
        }
        uVar2 = 0;
        if (uVar9 != 0) {
          uVar2 = uVar8 / uVar9;
        }
        *(uint4 *)(param_3 + 0x1b20) = uVar7;
        xVar1 = (xunknown1)(uVar2 + 1);
        *(xunknown1 *)(param_3 + 0x1b25) = xVar1;
        if ((*(char *)(param_3 + 0x1a0) != '\0') && (*(int4 *)(param_3 + 0x1b0) == 0)) {
          *piRam000000011d239020 = (int4)pxVar6;
          *pcRam000000011d239030 = cVar10;
          *puRam000000011d239028 = uVar7;
          pxVar6 = pxRam000000011d239038;
          *pxRam000000011d239038 = xVar1;
        }
        axVar13._8_4_ = uVar2 + 1 & 0xff;
        axVar13._0_8_ = pxVar6;
        axVar13._12_4_ = 0;
        return axVar13;
      }
      uVar12 = (uint8)(*piRam000000011d239020 != 0);
      goto code_r0x00011d3c1440;
    }
  }
  uVar12 = 0;
code_r0x00011d3c1440:
  axVar14._8_8_ = xRam000000011d239018;
  axVar14._0_8_ = uVar12;
  return axVar14;
}
