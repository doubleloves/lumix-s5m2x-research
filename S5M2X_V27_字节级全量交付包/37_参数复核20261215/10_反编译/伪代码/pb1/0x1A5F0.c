
void F_1A5F0(float4 param_1,float4 param_2,int4 param_3,uint1 *param_4,float4 *param_5,float4 *param_6)

{
  float4 *pfVar1;
  uint1 uVar2;
  uint1 *puVar4;
  uint1 *puVar3;
  float4 fVar5;
  
  if (0 < param_3) {
    puVar4 = param_4;
    do {
      puVar3 = puVar4 + 1;
      uVar2 = *puVar4;
      if (uVar2 == 0xc) {
        *param_6 = *param_5 + param_1;
        param_6[1] = param_5[1] + param_2;
        param_6[2] = param_5[2] + param_1;
        param_6[3] = param_5[3] + param_2;
        param_6[4] = param_5[4] + param_1;
        pfVar1 = param_5 + 5;
        param_5 = param_5 + 6;
        param_6[5] = *pfVar1 + param_2;
        param_6 = param_6 + 6;
      }
      else if (uVar2 < 0xd) {
        if (uVar2 == 6) {
          fVar5 = *param_5;
          param_5 = param_5 + 1;
          *param_6 = fVar5 + param_1;
          param_6 = param_6 + 1;
        }
        else if (uVar2 < 7) {
          if ((uVar2 == 2) || (uVar2 == 4)) goto code_r0x00011edd06d0;
        }
        else if (uVar2 == 8) {
          fVar5 = *param_5;
          param_5 = param_5 + 1;
          *param_6 = fVar5 + param_2;
          param_6 = param_6 + 1;
        }
        else if (uVar2 == 10) goto code_r0x00011edd0664;
      }
      else if (uVar2 == 0x12) {
code_r0x00011edd070c:
        *param_6 = *param_5;
        param_6[1] = param_5[1];
        param_6[2] = param_5[2];
        param_6[3] = param_5[3] + param_1;
        pfVar1 = param_5 + 4;
        param_5 = param_5 + 5;
        param_6[4] = *pfVar1 + param_2;
        param_6 = param_6 + 5;
      }
      else if (uVar2 < 0x13) {
        if (uVar2 == 0xe) {
code_r0x00011edd06d0:
          *param_6 = *param_5 + param_1;
          param_6[1] = param_5[1] + param_2;
          param_5 = param_5 + 2;
          param_6 = param_6 + 2;
        }
        else if (uVar2 == 0x10) {
code_r0x00011edd0664:
          *param_6 = *param_5 + param_1;
          param_6[1] = param_5[1] + param_2;
          param_6[2] = param_5[2] + param_1;
          param_6[3] = param_5[3] + param_2;
          param_5 = param_5 + 4;
          param_6 = param_6 + 4;
        }
      }
      else if (((uVar2 == 0x16) || (uVar2 == 0x18)) || (uVar2 == 0x14)) goto code_r0x00011edd070c;
      puVar4 = puVar3;
    } while (param_4 + (uint8)(param_3 - 1) + 1 != puVar3);
  }
  return;
}
