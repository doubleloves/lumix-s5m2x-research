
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

uint8 F_8013A0(xunknown4 *param_1,int8 param_2,int8 param_3)

{
  xunknown4 xVar1;
  xunknown4 xVar2;
  uint4 uVar3;
  char cVar4;
  int4 iVar5;
  
  xVar1 = *(xunknown4 *)(param_2 + -0x8ff8);
  xVar2 = *(xunknown4 *)(param_2 + 4);
  cVar4 = func_0x00011d239100();
  if (cVar4 != '\0') {
    iVar5 = func_0x00011d821fb0(*param_1,param_1[2],param_2 + 8);
    if (iVar5 != 0) {
      return 0;
    }
    iVar5 = func_0x00011da8abd0(0,param_2 + 0x198);
    if (iVar5 != 0) {
      return 0;
    }
    iVar5 = func_0x00011da8b300(0,param_2 + 0x1e0);
    if (iVar5 != 0) {
      func_0x00011d3c1440(0,xRam000000011d2377d0,0x1e9);
    }
    iVar5 = func_0x00011da8c290(0,param_2 + 0x286);
    if (iVar5 != 0) {
      return 0;
    }
  }
  cVar4 = func_0x00011d2391a0(xVar1,xVar2,param_1,param_3);
  if (cVar4 == '\0') {
code_r0x00011d2374f8:
    *(xunknown4 *)(param_3 + (uint8)(uint4)param_1[2] * 8) = xVar1;
    uVar3 = param_1[2];
    *(xunknown4 *)(param_3 + (uint8)uVar3 * 8 + 4) = xVar2;
    return (uint8)uVar3;
  }
  iVar5 = func_0x00011da891e0(0,param_2 + 10);
  if ((((((iVar5 == 0) && (iVar5 = func_0x00011da89550(0,param_2 + 0x26), iVar5 == 0)) &&
        (iVar5 = func_0x00011da898c0(0,param_2 + 0x42), iVar5 == 0)) &&
       ((iVar5 = func_0x00011da89c30(0,param_2 + 0x5e), iVar5 == 0 &&
        (iVar5 = func_0x00011da89fa0(0,param_2 + 0x7a), iVar5 == 0)))) &&
      ((iVar5 = func_0x00011da8a310(0,param_2 + 0x96), iVar5 == 0 &&
       ((iVar5 = func_0x00011da88640(0,param_2 + 0xec), iVar5 == 0 &&
        (iVar5 = func_0x00011da88b10(0,param_2 + 0x180), iVar5 == 0)))))) &&
     (iVar5 = func_0x00011da88e30(0,param_2 + 0xb2), iVar5 == 0)) {
    iVar5 = func_0x00011da8a680(0,param_2 + 0xce);
    if ((iVar5 == 0) && (iVar5 = func_0x00011da8bcb0(0,param_2 + 0x228), iVar5 == 0)) goto code_r0x00011d2374f8;
  }
  return 0;
}
