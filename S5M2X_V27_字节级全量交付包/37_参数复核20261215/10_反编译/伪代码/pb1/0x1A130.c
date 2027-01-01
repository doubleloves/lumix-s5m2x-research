
void F_1A130(int8 param_1,int2 *param_2,int4 param_3,xunknown8 *param_4,int4 *param_5,xunknown8 *param_6,int4 *param_7
            )

{
  xunknown1 *pxVar1;
  xunknown1 *pxVar2;
  int2 iVar3;
  int2 iVar4;
  xunknown1 *pxVar5;
  int2 *piVar6;
  int2 *piVar7;
  int8 iVar8;
  int4 iVar9;
  xunknown1 *pxVar10;
  int4 iVar11;
  int4 iVar12;
  xunknown1 *pxVar13;
  
  pxVar13 = *(xunknown1 **)(*(int8 *)(param_1 + 0x1cd0) + 0x18);
  pxVar1 = pxVar13 + *piRam000000011edd02b8;
  if (param_2 + param_3 <= param_2) {
    *param_4 = pxVar13;
    *param_5 = 0;
    *param_6 = pxVar1;
    *param_7 = 0;
    return;
  }
  iVar11 = 0;
  iVar12 = 0;
  pxVar5 = pxVar13;
  piVar7 = param_2;
  pxVar10 = pxVar1;
  do {
    piVar6 = piVar7 + 2;
    iVar4 = *piVar7;
    if (0 < iVar4) {
      pxVar2 = pxVar5 + (uint8)((int4)iVar4 - 1) + 1;
      iVar9 = 0;
      piVar7 = piVar6;
      do {
        while( true ) {
          piVar6 = piVar7 + 1;
          iVar3 = *piVar7;
          if (iVar3 != 2) break;
          *pxVar5 = 4;
code_r0x00011edd01dc:
          iVar8 = (int8)iVar9;
          *(float4 *)(pxVar10 + iVar8 * 4) = (float4)(int4)piVar7[1];
          iVar9 = iVar9 + 2;
          piVar6 = piVar7 + 3;
          *(float4 *)(pxVar10 + iVar8 * 4 + 4) = (float4)(int4)piVar7[2];
          pxVar5 = pxVar5 + 1;
          piVar7 = piVar6;
          if (pxVar2 == pxVar5) goto code_r0x00011edd0210;
        }
        if (iVar3 < 3) {
          if (iVar3 == 1) {
            *pxVar5 = 2;
            goto code_r0x00011edd01dc;
          }
        }
        else if (iVar3 == 3) {
          *pxVar5 = 10;
          iVar8 = (int8)iVar9;
          *(float4 *)(pxVar10 + iVar8 * 4) = (float4)(int4)piVar7[1];
          iVar9 = iVar9 + 4;
          *(float4 *)(pxVar10 + iVar8 * 4 + 4) = (float4)(int4)piVar7[2];
          *(float4 *)(pxVar10 + iVar8 * 4 + 8) = (float4)(int4)piVar7[3];
          piVar6 = piVar7 + 5;
          *(float4 *)(pxVar10 + iVar8 * 4 + 0xc) = (float4)(int4)piVar7[4];
        }
        else if (iVar3 == 4) {
          *pxVar5 = 0;
        }
        pxVar5 = pxVar5 + 1;
        piVar7 = piVar6;
      } while (pxVar2 != pxVar5);
code_r0x00011edd0210:
      iVar12 = iVar12 + iVar4;
      iVar11 = iVar11 + iVar9;
    }
    pxVar5 = pxVar13 + iVar12;
    pxVar10 = pxVar1 + (int8)iVar11 * 4;
    piVar7 = piVar6;
    if (param_2 + param_3 <= piVar6) {
      *param_4 = pxVar13;
      *param_5 = iVar12;
      *param_6 = pxVar1;
      *param_7 = iVar11;
      return;
    }
  } while( true );
}
