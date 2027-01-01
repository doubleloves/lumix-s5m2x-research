
/* WARNING: Possible PIC construction at 0x00011d237b2c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d2379c8: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d237b70: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d237a78: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d237a50: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d237a24: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d2379fc: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d237ad0: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d237aa8: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d237b00: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d2379ac: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d237bcc: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011d2379b0) */
/* WARNING: Removing unreachable block (ram,0x00011d237b04) */
/* WARNING: Removing unreachable block (ram,0x00011d237b18) */
/* WARNING: Removing unreachable block (ram,0x00011d237aac) */
/* WARNING: Removing unreachable block (ram,0x00011d237ad4) */
/* WARNING: Removing unreachable block (ram,0x00011d237aec) */
/* WARNING: Removing unreachable block (ram,0x00011d237a00) */
/* WARNING: Removing unreachable block (ram,0x00011d237a28) */
/* WARNING: Removing unreachable block (ram,0x00011d237a54) */
/* WARNING: Removing unreachable block (ram,0x00011d237a7c) */
/* WARNING: Removing unreachable block (ram,0x00011d237a94) */
/* WARNING: Removing unreachable block (ram,0x00011d237b74) */
/* WARNING: Removing unreachable block (ram,0x00011d237b88) */
/* WARNING: Removing unreachable block (ram,0x00011d2379cc) */
/* WARNING: Removing unreachable block (ram,0x00011d2379e8) */
/* WARNING: Removing unreachable block (ram,0x00011d237b30) */
/* WARNING: Removing unreachable block (ram,0x00011d237bd0) */
/* WARNING: Removing unreachable block (ram,0x00011d237b40) */

xunknown1  [16] F_8038D0(uint4 param_1,int8 param_2)

{
  int8 iVar1;
  int8 iVar2;
  xunknown4 xVar3;
  xunknown4 xVar4;
  xunknown1 xVar5;
  xunknown1 axVar6 [16];
  char cVar7;
  char cVar8;
  int4 iVar9;
  uint8 uVar10;
  xunknown1 axVar11 [16];
  
  if (((0x108 < param_1) || (param_2 == 0)) ||
     (*(char *)(iRam000000011d239938 + (uint8)param_1 * 0x9a00 + 0x8ff8) == '\0')) {
    uVar10 = uRam000000011d239940;
    goto code_r0x00011d3c1440;
  }
  iVar1 = iRam000000011d239948 + 0x108;
  iVar2 = iRam000000011d239938 + (uint8)param_1 * 0x9a00 + 0x8ff8;
  xVar3 = *(xunknown4 *)(iVar2 + -0x8ff8);
  xVar4 = *(xunknown4 *)(iVar2 + 4);
  cVar7 = func_0x00011d2391a0(xVar3,xVar4,param_2,iVar1);
  xVar5 = *(xunknown1 *)(param_2 + 8);
  cVar8 = func_0x00011d239100(param_2);
  if (cVar8 != '\0') {
    iVar9 = func_0x00011da8a830(xVar5,iVar2 + 0x198);
    if (iVar9 != 0) {
      uVar10 = uRam000000011d237c08;
      goto code_r0x00011d3c1440;
    }
    iVar9 = func_0x00011da8af60(xVar5,iVar2 + 0x1e0);
    if (iVar9 != 0) {
      func_0x00011d3c1440(0,uRam000000011d237c08,600);
    }
    iVar9 = func_0x00011da8c140(xVar5,iVar2 + 0x286);
    if (iVar9 != 0) {
      uVar10 = uRam000000011d237c08;
      goto code_r0x00011d3c1440;
    }
  }
  if (cVar7 == '\0') {
code_r0x00011d237940:
    *(xunknown4 *)(iVar1 + (uint8)*(uint4 *)(param_2 + 8) * 8) = xVar3;
    axVar11._0_8_ = CONCAT44(0,*(uint4 *)(param_2 + 8));
    *(xunknown4 *)(iVar1 + axVar11._0_8_ * 8 + 4) = xVar4;
    axVar11._8_4_ = xVar4;
    axVar11._12_4_ = 0;
    return axVar11;
  }
  iVar9 = func_0x00011da89020(xVar5,iVar2 + 10);
  if (iVar9 == 0) {
    iVar9 = func_0x00011da89390(xVar5,iVar2 + 0x26);
    if (iVar9 == 0) {
      iVar9 = func_0x00011da89700(xVar5,iVar2 + 0x42);
      if (iVar9 == 0) {
        iVar9 = func_0x00011da89a70(xVar5,iVar2 + 0x5e);
        if (iVar9 == 0) {
          iVar9 = func_0x00011da89de0(xVar5,iVar2 + 0x7a);
          if (iVar9 == 0) {
            iVar9 = func_0x00011da8a150(xVar5,iVar2 + 0x96);
            if (iVar9 == 0) {
              iVar9 = func_0x00011da882a0(xVar5,iVar2 + 0xec);
              if (iVar9 == 0) {
                iVar9 = func_0x00011da889d0(xVar5,iVar2 + 0x180);
                if (iVar9 == 0) {
                  iVar9 = func_0x00011da88c40(xVar5,iVar2 + 0xb2);
                  if (iVar9 == 0) {
                    iVar9 = func_0x00011da8a4c0(xVar5,iVar2 + 0xce);
                    if (iVar9 == 0) {
                      iVar9 = func_0x00011da8b790(xVar5,iVar2 + 0x228);
                      if (iVar9 == 0) goto code_r0x00011d237940;
                      uVar10 = uRam000000011d237c08;
                    }
                    else {
                      uVar10 = uRam000000011d237c08;
                    }
                  }
                  else {
                    uVar10 = uRam000000011d237c08;
                  }
                }
                else {
                  uVar10 = uRam000000011d237c08;
                }
              }
              else {
                uVar10 = uRam000000011d237c08;
              }
            }
            else {
              uVar10 = uRam000000011d237c08;
            }
          }
          else {
            uVar10 = uRam000000011d237c08;
          }
        }
        else {
          uVar10 = uRam000000011d237c08;
        }
      }
      else {
        uVar10 = uRam000000011d237c08;
      }
    }
    else {
      uVar10 = uRam000000011d237c08;
    }
  }
  else {
    uVar10 = uRam000000011d237c08;
  }
code_r0x00011d3c1440:
  axVar6._8_8_ = 0;
  axVar6._0_8_ = uVar10;
  return axVar6 << 0x40;
}
