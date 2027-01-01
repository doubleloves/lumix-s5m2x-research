
void F_4356B0(uint2 *param_1,int2 *param_2,xunknown4 *param_3,int4 *param_4)

{
  int2 iVar1;
  int4 iVar2;
  uint4 uVar3;
  xunknown4 xVar4;
  int4 iVar5;
  xunknown8 xVar6;
  uint8 uVar7;
  int4 iVar8;
  int4 iVar9;
  uint8 uVar10;
  int8 iVar11;
  int4 iVar12;
  uint8 uVar13;
  int4 iVar14;
  uint2 auStack_4 [2];
  
  uVar3 = F_434FE0(param_1[1]);
  if ((uint4)*param_1 == (uVar3 & 0xffff)) {
    xVar4 = F_435240(param_1[1]);
    *param_3 = xVar4;
    if (param_4 != (int4 *)0x0) {
      *param_4 = 0;
      return;
    }
  }
  else {
    iVar8 = *(int4 *)(param_2 + 2);
    iVar9 = (uint4)*param_1 - (int4)((uint8)((int8)iVar8 * (int8)(int4)(uint4)param_1[1] + 0x8000) >> 0x10);
    iVar5 = (uint4)*(uint2 *)(iRam000000011ce6b948 + 0x300) -
            (int4)((uint8)((int8)iVar8 * (int8)(int4)(uint4)*(uint2 *)(iRam000000011ce6b948 + 0x302) + 0x8000) >> 0x10
                  );
    iVar12 = (uint4)*(uint2 *)(iRam000000011ce6b948 + 0x368) -
             (int4)((uint8)((int8)iVar8 * (int8)(int4)(uint4)*(uint2 *)(iRam000000011ce6b948 + 0x36a) + 0x8000) >>
                   0x10);
    if (iVar9 < iVar5 || iVar12 < iVar9) {
      xVar4 = F_435240((uint4)param_1[1]);
      *param_3 = xVar4;
      if (param_4 != (int4 *)0x0) {
        *param_4 = 0;
        return;
      }
    }
    else {
      uVar3 = 0x1a;
      uVar7 = 0;
      while( true ) {
        iVar14 = (int4)uVar7;
        if (uVar3 <= iVar14 + 1U) break;
        uVar10 = (uint8)(uVar3 + iVar14 >> 1);
        iVar11 = iRam000000011ce6b950 + uVar10 * 0x18;
        iVar2 = (uint4)**(uint2 **)(iVar11 + 8) -
                (int4)((uint8)((int8)iVar8 * (int8)(int4)(uint4)**(uint2 **)(iVar11 + 0x10) + 0x8000) >> 0x10);
        uVar13 = uVar10;
        if (iVar2 < iVar9) {
          uVar13 = (uint8)uVar3;
        }
        else {
          while( true ) {
            iVar12 = iVar2;
            if ((uint4)uVar13 <= iVar14 + 1U) goto code_r0x00011ce6b7d0;
            uVar10 = (uint8)(iVar14 + (uint4)uVar13 >> 1);
            iVar11 = iRam000000011ce6b950 + uVar10 * 0x18;
            iVar2 = (uint4)**(uint2 **)(iVar11 + 8) -
                    (int4)((uint8)((int8)iVar8 * (int8)(int4)(uint4)**(uint2 **)(iVar11 + 0x10) + 0x8000) >> 0x10);
            if (iVar2 < iVar9) break;
            uVar13 = uVar10;
          }
        }
        iVar5 = iVar2;
        uVar3 = (uint4)uVar13;
        uVar7 = uVar10;
      }
      uVar13 = (uint8)uVar3;
code_r0x00011ce6b7d0:
      xVar6 = func_0x00011cf04910(iVar5,iVar12,*(xunknown4 *)(iRam000000011ce6b950 + uVar7 * 0x18 + 4),
                                  *(xunknown4 *)(iRam000000011ce6b950 + uVar13 * 0x18 + 4));
      *param_3 = (int4)xVar6;
      if (param_4 != (int4 *)0x0) {
        func_0x00011ce6b480(xVar6,auStack_4);
        uVar3 = (uint4)*param_1 - (uint4)auStack_4[0];
        iVar1 = *param_2;
        iVar8 = (int4)iVar1;
        if (iVar8 == 0) {
          iVar8 = 0x20000;
          if (0x7fffffff < uVar3) {
            iVar8 = -0x20000;
          }
          *param_4 = iVar8;
        }
        else {
          iVar9 = (int4)iVar1;
          if (iVar8 < 1) {
            uVar7 = -(uint8)(-uVar3 >> 0x1f);
            uVar13 = uVar7 & 0xffff000000000000 | (uint8)-uVar3 << 0x10;
            uVar10 = (uint8)-iVar8;
            if ((int8)uVar7 < 0) {
              iVar5 = 0;
              if (uVar10 != 0) {
                iVar5 = (int4)((int8)(uVar13 - (int8)((1 - iVar9 >> 1) + -1)) / (int8)uVar10);
              }
            }
            else {
              iVar5 = 0;
              if (uVar10 != 0) {
                iVar5 = (int4)((uVar13 + (int8)(-iVar8 >> 1)) / uVar10);
              }
            }
          }
          else {
            uVar7 = -(uint8)(uVar3 >> 0x1f) & 0xffff000000000000 | (uint8)uVar3 << 0x10;
            iVar11 = (int8)iVar1;
            if ((int8)-(uint8)(uVar3 >> 0x1f) < 0) {
              iVar5 = 0;
              if (iVar11 != 0) {
                iVar5 = (int4)((int8)(uVar7 - (int8)((iVar9 + 1 >> 1) + -1)) / iVar11);
              }
            }
            else {
              iVar5 = 0;
              if (iVar11 != 0) {
                iVar5 = (int4)((int8)(uVar7 + (int8)(iVar9 >> 1)) / iVar11);
              }
            }
          }
          if (iVar5 < -0x1ffff) {
            *param_4 = -0x20000;
          }
          else {
            if (0x20000 < iVar5) {
              iVar5 = 0x20000;
            }
            *param_4 = iVar5;
          }
        }
      }
    }
  }
  return;
}
