
void F_849700(xunknown8 *param_1,int8 param_2)

{
  if ((code *)param_1[1] == (code *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00011d27f710. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)param_1[1])(*param_1,*(xunknown8 *)(param_2 + 8));
  return;
}
