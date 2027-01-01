
void F_1067370(uint8 param_1,int8 param_2)

{
  int8 iVar1;
  
  if ((param_2 == 0) || ((*(int4 *)(param_2 + 0x2c) == 0 && (*(int4 *)(param_2 + 0x30) == 0)))) {
    return;
  }
  iVar1 = iRam000000011da9d400 + (param_1 & 0xffffffff) * 0x4000;
  *(uint4 *)(iVar1 + 0x2ac) = *(uint4 *)(param_2 + 0x28) & 0xffff;
  *(uint4 *)(iVar1 + 0x288) = *(uint4 *)(param_2 + 0x2c) & 0xffff | (*(uint4 *)(param_2 + 0x30) & 0x3fff) << 0x10;
  *(xunknown4 *)(iVar1 + 0x2a0) = *(xunknown4 *)(param_2 + 0x34);
  *(xunknown4 *)(iVar1 + 0x2a4) = *(xunknown4 *)(param_2 + 0x38);
  *(uint4 *)(iVar1 + 0x2b0) = *(uint4 *)(param_2 + 0x3c) & 0xffff;
  *(uint4 *)(iVar1 + 0x2c8) = *(uint4 *)(param_2 + 0x48) & 0xffff | (*(uint4 *)(param_2 + 0x4c) & 0x3fff) << 0x10;
  return;
}
