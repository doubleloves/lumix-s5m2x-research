
/* WARNING: Possible PIC construction at 0x00011cb4f174: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011cb4f194: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011cb4f1e8: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011cb4f218: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011cb4f288: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011cb4f2cc: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011cb4f258: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011cb4f278: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011cb4f25c) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f2d0) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f28c) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f21c) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f2ac) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f23c) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f1ec) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f1fc) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f280) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f210) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f198) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f1a8) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f1b8) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f2c0) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f1dc) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f27c) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f178) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f250) */
/* WARNING: Removing unreachable block (ram,0x00011cb4f18c) */

void F_119150(void)

{
  int2 iVar1;
  char cVar2;
  xunknown1 xVar3;
  int2 *piVar4;
  
  cVar2 = func_0x00011d012ff0();
  piVar4 = piRam000000011cb4f2e8;
  if (cVar2 == '\0') {
    xVar3 = 2;
  }
  else {
    xVar3 = 4;
  }
  func_0x00011d3c1440(piRam000000011cb4f2e8 != (int2 *)0x0,xRam000000011ccd3a50,0x284);
  iVar1 = *piVar4;
  while( true ) {
    if (iVar1 == -1) {
      return;
    }
    if (iVar1 == 0x25c) break;
    piVar4 = piVar4 + 8;
    iVar1 = *piVar4;
  }
  if ((char)piVar4[1] == '\0') {
    return;
  }
  *(xunknown1 *)(piVar4 + 1) = xVar3;
  return;
}
