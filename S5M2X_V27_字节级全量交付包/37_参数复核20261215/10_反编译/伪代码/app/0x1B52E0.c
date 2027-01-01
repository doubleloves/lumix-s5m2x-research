
void F_1B52E0(void)

{
  if (*puRam000000011cbec108 - 1 < 0x14a) {
                    /* WARNING: Could not recover jumptable at 0x00011cbeb318. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)((int8)*(int2 *)(iRam000000011cbec110 + (uint8)(*puRam000000011cbec108 - 1) * 2) * 4 + 0x11cbeb31c))();
    return;
  }
  *(xunknown1 *)(iRam000000011cf949a8 + 0x910) = 1;
  return;
}
