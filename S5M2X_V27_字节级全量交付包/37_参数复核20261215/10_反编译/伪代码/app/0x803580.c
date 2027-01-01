
/* WARNING: Possible PIC construction at 0x00011d23b168: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d23b50c: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d23b558: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d23b584: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d23b5ac: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d23b5d4: Changing call to branch */
/* WARNING: Possible PIC construction at 0x00011d23b530: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011d23b5d8) */
/* WARNING: Removing unreachable block (ram,0x00011d23b5b0) */
/* WARNING: Removing unreachable block (ram,0x00011d23b588) */
/* WARNING: Removing unreachable block (ram,0x00011d23b55c) */
/* WARNING: Removing unreachable block (ram,0x00011d23b560) */
/* WARNING: Removing unreachable block (ram,0x00011d23b510) */
/* WARNING: Removing unreachable block (ram,0x00011d23b520) */
/* WARNING: Removing unreachable block (ram,0x00011d23b16c) */
/* WARNING: Removing unreachable block (ram,0x00011d23b4e0) */
/* WARNING: Removing unreachable block (ram,0x00011d23b178) */
/* WARNING: Removing unreachable block (ram,0x00011d23b4bc) */
/* WARNING: Removing unreachable block (ram,0x00011d23b17c) */
/* WARNING: Removing unreachable block (ram,0x00011d23b498) */
/* WARNING: Removing unreachable block (ram,0x00011d23b184) */
/* WARNING: Removing unreachable block (ram,0x00011d23b2bc) */
/* WARNING: Removing unreachable block (ram,0x00011d23b18c) */
/* WARNING: Removing unreachable block (ram,0x00011d23b1c0) */
/* WARNING: Removing unreachable block (ram,0x00011d23b1ec) */
/* WARNING: Removing unreachable block (ram,0x00011d23b428) */
/* WARNING: Removing unreachable block (ram,0x00011d23b5f0) */
/* WARNING: Removing unreachable block (ram,0x00011d23b600) */
/* WARNING: Removing unreachable block (ram,0x00011d23b610) */
/* WARNING: Removing unreachable block (ram,0x00011d23b628) */
/* WARNING: Removing unreachable block (ram,0x00011d23b438) */
/* WARNING: Removing unreachable block (ram,0x00011d23b444) */
/* WARNING: Removing unreachable block (ram,0x00011d23b1fc) */
/* WARNING: Removing unreachable block (ram,0x00011d23b204) */
/* WARNING: Removing unreachable block (ram,0x00011d23b20c) */
/* WARNING: Removing unreachable block (ram,0x00011d23b218) */
/* WARNING: Removing unreachable block (ram,0x00011d23b238) */
/* WARNING: Removing unreachable block (ram,0x00011d23b2dc) */
/* WARNING: Removing unreachable block (ram,0x00011d23b538) */
/* WARNING: Removing unreachable block (ram,0x00011d23b2ec) */
/* WARNING: Removing unreachable block (ram,0x00011d23b524) */
/* WARNING: Removing unreachable block (ram,0x00011d23b258) */
/* WARNING: Removing unreachable block (ram,0x00011d23b3d4) */
/* WARNING: Removing unreachable block (ram,0x00011d23b534) */
/* WARNING: Removing unreachable block (ram,0x00011d23b300) */
/* WARNING: Removing unreachable block (ram,0x00011d23b5dc) */
/* WARNING: Removing unreachable block (ram,0x00011d23b314) */
/* WARNING: Removing unreachable block (ram,0x00011d23b5c8) */
/* WARNING: Removing unreachable block (ram,0x00011d23b328) */
/* WARNING: Removing unreachable block (ram,0x00011d23b5b4) */
/* WARNING: Removing unreachable block (ram,0x00011d23b340) */
/* WARNING: Removing unreachable block (ram,0x00011d23b5a0) */
/* WARNING: Removing unreachable block (ram,0x00011d23b354) */
/* WARNING: Removing unreachable block (ram,0x00011d23b58c) */
/* WARNING: Removing unreachable block (ram,0x00011d23b36c) */
/* WARNING: Removing unreachable block (ram,0x00011d23b578) */
/* WARNING: Removing unreachable block (ram,0x00011d23b380) */
/* WARNING: Removing unreachable block (ram,0x00011d23b564) */
/* WARNING: Removing unreachable block (ram,0x00011d23b398) */
/* WARNING: Removing unreachable block (ram,0x00011d23b54c) */
/* WARNING: Removing unreachable block (ram,0x00011d23b3ac) */
/* WARNING: Removing unreachable block (ram,0x00011d23b3d8) */
/* WARNING: Removing unreachable block (ram,0x00011d23b500) */
/* WARNING: Removing unreachable block (ram,0x00011d23b3ec) */
/* WARNING: Removing unreachable block (ram,0x00011d23b3fc) */
/* WARNING: Removing unreachable block (ram,0x00011d23b3b0) */
/* WARNING: Removing unreachable block (ram,0x00011d23b25c) */
/* WARNING: Removing unreachable block (ram,0x00011d2391e0) */
/* WARNING: Removing unreachable block (ram,0x00011d239204) */
/* WARNING: Removing unreachable block (ram,0x00011d2391ec) */
/* WARNING: Removing unreachable block (ram,0x00011d23b3b4) */

bool F_803580(uint4 param_1,int8 param_2)

{
  int8 iVar1;
  int4 iVar2;
  bool bVar3;
  
  if (((param_1 < 0x109) && (param_2 != 0)) &&
     (*(char *)(iRam000000011d2395e8 + (uint8)param_1 * 0x9a00 + 0x64c0) != '\0')) {
    iVar1 = iRam000000011d2395e8 + (uint8)param_1 * 0x9a00 + 0x64c0;
    iVar2 = *(int4 *)(param_2 + 8);
    if (((iVar2 == 0) || (iVar2 == 1)) || (iVar2 == 2)) {
      func_0x00011d239110(*(xunknown4 *)(iVar1 + -0x64c0),*(xunknown4 *)(iVar1 + 4),param_2,
                          iRam000000011d2395f8 + 0x9c);
      bVar3 = *(int4 *)(param_2 + 0x28) == 2;
    }
    else {
      bVar3 = false;
    }
  }
  else {
    bVar3 = false;
  }
  return bVar3;
}
