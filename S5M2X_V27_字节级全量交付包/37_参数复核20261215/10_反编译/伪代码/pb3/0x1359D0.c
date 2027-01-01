
/* WARNING: Possible PIC construction at 0x00011f54ba38: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x00011f54ba3c) */

void F_1359D0(xunknown8 *param_1)

{
  int4 iVar1;
  
  F_12F020();
  *param_1 = 0x11f9b7990;
  func_0x00011f58ab80(param_1 + 0x105);
  func_0x00011f58ab80(param_1 + 0x10b);
  *(xunknown4 *)(param_1 + 0x111) = 0;
  param_1[0x114] = 0;
  *(xunknown4 *)(param_1 + 0x115) = 0;
  param_1[0x116] = 0xffffffff;
  *(xunknown1 *)(param_1 + 0x117) = 0;
  *(xunknown1 *)((int8)param_1 + 0x8b9) = 1;
  param_1[0x113] = 0;
  param_1[0x112] = 0;
  iVar1 = *(int4 *)(param_1 + 0x10a);
  while (iVar1 != 0) {
    func_0x00011f58abc0(param_1 + 0x105,*(xunknown8 *)(param_1[0x108] + 0x18),1);
    iVar1 = *(int4 *)(param_1 + 0x10a);
  }
  return;
}
