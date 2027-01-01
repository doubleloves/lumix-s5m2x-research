
void F_19F70(int8 param_1,int2 *param_2,int4 param_3,xunknown8 *param_4,int4 *param_5,xunknown8 *param_6,int4 *param_7
            )

{
  xunknown1 *pxVar1;
  xunknown1 *pxVar2;
  int2 iVar3;
  int2 iVar4;
  int4 *piVar5;
  xunknown1 *pxVar6;
  int2 *piVar7;
  int2 *piVar8;
  int8 iVar9;
  int4 iVar10;
  xunknown1 *pxVar11;
  int4 iVar12;
  int4 iVar13;
  xunknown1 *pxVar14;
  
  pxVar14 = *(xunknown1 **)(*(int8 *)(param_1 + 0x1cd0) + 0x18);
  pxVar1 = pxVar14 + *piRam000000011edd0120;
  if (param_2 + param_3 <= param_2) {
    *param_4 = pxVar14;
    *param_5 = 0;
    *param_6 = pxVar1;
    *param_7 = 0;
    return;
  }
  iVar12 = 0;
  iVar13 = 0;
  pxVar6 = pxVar14;
  piVar8 = param_2;
  pxVar11 = pxVar1;
  do {
    piVar7 = piVar8 + 2;
    iVar4 = *piVar8;
    if (0 < iVar4) {
      pxVar2 = pxVar6 + (uint8)((int4)iVar4 - 1) + 1;
      iVar10 = 0;
      piVar8 = piVar7;
      do {
        while( true ) {
          piVar7 = piVar8 + 1;
          iVar3 = *piVar8;
          if (iVar3 != 2) break;
          *pxVar6 = 4;
code_r0x00011edd0024:
          iVar9 = (int8)iVar10;
          *(float4 *)(pxVar11 + iVar9 * 4) = (float4)(int4)piVar8[1];
          iVar10 = iVar10 + 2;
          piVar7 = piVar8 + 3;
          *(float4 *)(pxVar11 + iVar9 * 4 + 4) = (float4)(*piRam000000011edd0128 - (int4)piVar8[2]);
          pxVar6 = pxVar6 + 1;
          piVar8 = piVar7;
          if (pxVar2 == pxVar6) goto code_r0x00011edd0064;
        }
        if (iVar3 < 3) {
          if (iVar3 == 1) {
            *pxVar6 = 2;
            goto code_r0x00011edd0024;
          }
        }
        else if (iVar3 == 3) {
          *pxVar6 = 10;
          iVar9 = (int8)iVar10;
          *(float4 *)(pxVar11 + iVar9 * 4) = (float4)(int4)piVar8[1];
          piVar5 = piRam000000011edd0128;
          iVar10 = iVar10 + 4;
          *(float4 *)(pxVar11 + iVar9 * 4 + 4) = (float4)(*piRam000000011edd0128 - (int4)piVar8[2]);
          *(float4 *)(pxVar11 + iVar9 * 4 + 8) = (float4)(int4)piVar8[3];
          piVar7 = piVar8 + 5;
          *(float4 *)(pxVar11 + iVar9 * 4 + 0xc) = (float4)(*piVar5 - (int4)piVar8[4]);
        }
        else if (iVar3 == 4) {
          *pxVar6 = 0;
        }
        pxVar6 = pxVar6 + 1;
        piVar8 = piVar7;
      } while (pxVar2 != pxVar6);
code_r0x00011edd0064:
      iVar13 = iVar13 + iVar4;
      iVar12 = iVar12 + iVar10;
    }
    pxVar6 = pxVar14 + iVar13;
    pxVar11 = pxVar1 + (int8)iVar12 * 4;
    piVar8 = piVar7;
    if (param_2 + param_3 <= piVar7) {
      *param_4 = pxVar14;
      *param_5 = iVar13;
      *param_6 = pxVar1;
      *param_7 = iVar12;
      return;
    }
  } while( true );
}
