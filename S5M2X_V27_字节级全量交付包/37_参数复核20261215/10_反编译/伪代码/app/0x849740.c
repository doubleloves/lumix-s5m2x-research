
/* WARNING: Removing unreachable block (ram,0x00011d27f85c) */
/* WARNING: Removing unreachable block (ram,0x00011d27f8a0) */
/* WARNING: Removing unreachable block (ram,0x00011d27f918) */
/* WARNING: Removing unreachable block (ram,0x00011d27f924) */
/* WARNING: Removing unreachable block (ram,0x00011d27f928) */
/* WARNING: Removing unreachable block (ram,0x00011d27f9ac) */
/* WARNING: Removing unreachable block (ram,0x00011d27f9bc) */
/* WARNING: Removing unreachable block (ram,0x00011d27f92c) */
/* WARNING: Removing unreachable block (ram,0x00011d27f938) */

void F_849740(int8 param_1)

{
  bool bVar1;
  bool bVar2;
  char cVar3;
  xunknown4 xVar4;
  int8 iVar5;
  int8 iVar6;
  
  if ((*(uint2 *)(iRam000000011d27f9d0 + 0x18808) & 0xf) == 1) {
    return;
  }
  iVar5 = func_0x00011d38c890();
  cVar3 = func_0x00011d2f2370();
  if (cVar3 == '\0') {
    if (*(int4 *)(param_1 + 8) == -1) {
      xVar4 = 0xffffffff;
      if (*(char *)(param_1 + 0x12) == '\0') {
        return;
      }
      goto code_r0x00011d27f790;
    }
    iVar6 = F_836AE0();
    if (*(char *)(iVar6 + 0x120) != '\0') {
      if (*(char *)(iVar6 + 0x121) == '\0') {
        if (*(char *)(param_1 + 0x12) == '\0') {
          return;
        }
        xVar4 = *(xunknown4 *)(param_1 + 8);
        goto code_r0x00011d27f790;
      }
      if ((*(char *)(param_1 + 0x12) == '\0') && (*(char *)(iVar5 + 0x228) != '\0')) {
        return;
      }
      iVar5 = F_836AE0(*(xunknown4 *)(param_1 + 8));
      bVar1 = false;
      if (*(char *)(iVar5 + 0x120) != '\0') {
        bVar1 = *(int8 *)(iVar5 + 0x218) == 0;
      }
      bVar2 = false;
      if (*(char *)(iVar5 + 0x121) != '\0') {
        bVar2 = *(int8 *)(iVar5 + 0x238) == 0;
      }
      if ((((*(char *)(iVar5 + 0x122) == '\0') || (*(int8 *)(iVar5 + 600) != 0)) &&
          ((*(char *)(iVar5 + 0x123) == '\0' || (*(int8 *)(iVar5 + 0x278) != 0)))) && (!bVar1 && !bVar2)) {
        func_0x00011d2f2310();
      }
      goto code_r0x00011d27f818;
    }
    cVar3 = *(char *)(param_1 + 0x12);
  }
  else {
code_r0x00011d27f818:
    cVar3 = *(char *)(param_1 + 0x12);
  }
  if (cVar3 == '\0') {
    return;
  }
  xVar4 = *(xunknown4 *)(param_1 + 8);
code_r0x00011d27f790:
  func_0x00011d2e7e50(xVar4);
  return;
}
