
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

uint8 F_8017E0(int8 param_1,int8 param_2,int8 param_3)

{
  xunknown4 xVar1;
  xunknown4 xVar2;
  uint4 uVar3;
  xunknown1 xVar4;
  char cVar5;
  char cVar6;
  int4 iVar7;
  
  xVar1 = *(xunknown4 *)(param_2 + -0x8ff8);
  xVar2 = *(xunknown4 *)(param_2 + 4);
  cVar5 = func_0x00011d2391a0(xVar1,xVar2,param_1,param_3);
  xVar4 = *(xunknown1 *)(param_1 + 8);
  cVar6 = func_0x00011d239100(param_1);
  if (cVar6 != '\0') {
    iVar7 = func_0x00011da8a830(xVar4,param_2 + 0x198);
    if (iVar7 != 0) {
      return 0;
    }
    iVar7 = func_0x00011da8af60(xVar4,param_2 + 0x1e0);
    if (iVar7 != 0) {
      func_0x00011d3c1440(0,xRam000000011d237c08,600);
    }
    iVar7 = func_0x00011da8c140(xVar4,param_2 + 0x286);
    if (iVar7 != 0) {
      return 0;
    }
  }
  if (cVar5 == '\0') {
code_r0x00011d237940:
    *(xunknown4 *)(param_3 + (uint8)*(uint4 *)(param_1 + 8) * 8) = xVar1;
    uVar3 = *(uint4 *)(param_1 + 8);
    *(xunknown4 *)(param_3 + (uint8)uVar3 * 8 + 4) = xVar2;
    return (uint8)uVar3;
  }
  iVar7 = func_0x00011da89020(xVar4,param_2 + 10);
  if ((((((iVar7 == 0) && (iVar7 = func_0x00011da89390(xVar4,param_2 + 0x26), iVar7 == 0)) &&
        (iVar7 = func_0x00011da89700(xVar4,param_2 + 0x42), iVar7 == 0)) &&
       ((iVar7 = func_0x00011da89a70(xVar4,param_2 + 0x5e), iVar7 == 0 &&
        (iVar7 = func_0x00011da89de0(xVar4,param_2 + 0x7a), iVar7 == 0)))) &&
      ((iVar7 = func_0x00011da8a150(xVar4,param_2 + 0x96), iVar7 == 0 &&
       ((iVar7 = func_0x00011da882a0(xVar4,param_2 + 0xec), iVar7 == 0 &&
        (iVar7 = func_0x00011da889d0(xVar4,param_2 + 0x180), iVar7 == 0)))))) &&
     (iVar7 = func_0x00011da88c40(xVar4,param_2 + 0xb2), iVar7 == 0)) {
    iVar7 = func_0x00011da8a4c0(xVar4,param_2 + 0xce);
    if ((iVar7 == 0) && (iVar7 = func_0x00011da8b790(xVar4,param_2 + 0x228), iVar7 == 0)) goto code_r0x00011d237940;
  }
  return 0;
}
