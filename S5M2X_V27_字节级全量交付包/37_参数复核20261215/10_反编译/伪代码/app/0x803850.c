
/* WARNING: Possible PIC construction at 0x00011d23758c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d23771c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d2376f4: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d2376c8: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d2376a0: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d237674: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d23764c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d237620: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d2375f8: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d2375d0: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d237574: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d2377a0: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d23777c: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011d2377a4) */
/* WARNING: Removing unreachable block (ram,0x00011d237578) */
/* WARNING: Removing unreachable block (ram,0x00011d2375d4) */
/* WARNING: Removing unreachable block (ram,0x00011d2375fc) */
/* WARNING: Removing unreachable block (ram,0x00011d237624) */
/* WARNING: Removing unreachable block (ram,0x00011d237650) */
/* WARNING: Removing unreachable block (ram,0x00011d237678) */
/* WARNING: Removing unreachable block (ram,0x00011d2376a4) */
/* WARNING: Removing unreachable block (ram,0x00011d2376cc) */
/* WARNING: Removing unreachable block (ram,0x00011d2376f8) */
/* WARNING: Removing unreachable block (ram,0x00011d237720) */
/* WARNING: Removing unreachable block (ram,0x00011d23773c) */
/* WARNING: Removing unreachable block (ram,0x00011d237590) */
/* WARNING: Removing unreachable block (ram,0x00011d237780) */
/* WARNING: Removing unreachable block (ram,0x00011d2375a0) */

xunknown1  [16] F_803850(uint4 param_1,xunknown4 *param_2)

{
  int8 iVar1;
  int8 iVar2;
  xunknown4 xVar3;
  xunknown4 xVar4;
  xunknown1 axVar5 [16];
  char cVar6;
  int4 iVar7;
  uint8 uVar8;
  xunknown1 axVar9 [16];
  
  if (((0x108 < param_1) || (param_2 == (xunknown4 *)0x0)) ||
     (*(char *)(iRam000000011d2398b8 + (uint8)param_1 * 0x9a00 + 0x8ff8) == '\0')) {
    uVar8 = uRam000000011d2398c0;
    goto code_r0x00011d3c1440;
  }
  iVar1 = iRam000000011d2398c8 + 0x128;
  iVar2 = iRam000000011d2398b8 + (uint8)param_1 * 0x9a00 + 0x8ff8;
  xVar3 = *(xunknown4 *)(iVar2 + -0x8ff8);
  xVar4 = *(xunknown4 *)(iVar2 + 4);
  cVar6 = func_0x00011d239100();
  if (cVar6 != '\0') {
    iVar7 = func_0x00011d821fb0(*param_2,param_2[2],iVar2 + 8);
    if (iVar7 != 0) {
      uVar8 = uRam000000011d2377d0;
      goto code_r0x00011d3c1440;
    }
    iVar7 = func_0x00011da8abd0(0,iVar2 + 0x198);
    if (iVar7 != 0) {
      uVar8 = uRam000000011d2377d0;
      goto code_r0x00011d3c1440;
    }
    iVar7 = func_0x00011da8b300(0,iVar2 + 0x1e0);
    if (iVar7 != 0) {
      func_0x00011d3c1440(0,uRam000000011d2377d0,0x1e9);
    }
    iVar7 = func_0x00011da8c290(0,iVar2 + 0x286);
    if (iVar7 != 0) {
      uVar8 = uRam000000011d2377d0;
      goto code_r0x00011d3c1440;
    }
  }
  cVar6 = func_0x00011d2391a0(xVar3,xVar4,param_2,iVar1);
  if (cVar6 == '\0') {
code_r0x00011d2374f8:
    *(xunknown4 *)(iVar1 + (uint8)(uint4)param_2[2] * 8) = xVar3;
    axVar9._0_8_ = CONCAT44(0,param_2[2]);
    *(xunknown4 *)(iVar1 + axVar9._0_8_ * 8 + 4) = xVar4;
    axVar9._8_4_ = xVar4;
    axVar9._12_4_ = 0;
    return axVar9;
  }
  iVar7 = func_0x00011da891e0(0,iVar2 + 10);
  if (iVar7 == 0) {
    iVar7 = func_0x00011da89550(0,iVar2 + 0x26);
    if (iVar7 == 0) {
      iVar7 = func_0x00011da898c0(0,iVar2 + 0x42);
      if (iVar7 == 0) {
        iVar7 = func_0x00011da89c30(0,iVar2 + 0x5e);
        if (iVar7 == 0) {
          iVar7 = func_0x00011da89fa0(0,iVar2 + 0x7a);
          if (iVar7 == 0) {
            iVar7 = func_0x00011da8a310(0,iVar2 + 0x96);
            if (iVar7 == 0) {
              iVar7 = func_0x00011da88640(0,iVar2 + 0xec);
              if (iVar7 == 0) {
                iVar7 = func_0x00011da88b10(0,iVar2 + 0x180);
                if (iVar7 == 0) {
                  iVar7 = func_0x00011da88e30(0,iVar2 + 0xb2);
                  if (iVar7 == 0) {
                    iVar7 = func_0x00011da8a680(0,iVar2 + 0xce);
                    if (iVar7 == 0) {
                      iVar7 = func_0x00011da8bcb0(0,iVar2 + 0x228);
                      if (iVar7 == 0) goto code_r0x00011d2374f8;
                      uVar8 = uRam000000011d2377d0;
                    }
                    else {
                      uVar8 = uRam000000011d2377d0;
                    }
                  }
                  else {
                    uVar8 = uRam000000011d2377d0;
                  }
                }
                else {
                  uVar8 = uRam000000011d2377d0;
                }
              }
              else {
                uVar8 = uRam000000011d2377d0;
              }
            }
            else {
              uVar8 = uRam000000011d2377d0;
            }
          }
          else {
            uVar8 = uRam000000011d2377d0;
          }
        }
        else {
          uVar8 = uRam000000011d2377d0;
        }
      }
      else {
        uVar8 = uRam000000011d2377d0;
      }
    }
    else {
      uVar8 = uRam000000011d2377d0;
    }
  }
  else {
    uVar8 = uRam000000011d2377d0;
  }
code_r0x00011d3c1440:
  axVar5._8_8_ = 0;
  axVar5._0_8_ = uVar8;
  return axVar5 << 0x40;
}
