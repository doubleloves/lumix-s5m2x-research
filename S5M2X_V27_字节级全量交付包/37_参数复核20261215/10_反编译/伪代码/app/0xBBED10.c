
void F_BBED10(void)

{
  int4 iVar1;
  xunknown1 axStack_38 [48];
  code *pcStack_8;
  
  iVar1 = func_0x00011d606380(0x97,axStack_38);
  if (iVar1 == 0) {
    if (pcStack_8 == (code *)0x0) {
      func_0x00011d5e8290();
    }
    else {
      (*pcStack_8)();
    }
  }
  return;
}
