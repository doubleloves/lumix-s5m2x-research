
/* WARNING: Control flow encountered bad instruction data */

void F_5B60C0(void)

{
  code *pcVar1;
  bool in_OV;
  
  if (in_OV) {
                    /* WARNING: Does not return */
    pcVar1 = (code *)UndefinedInstructionException(0,0x11f9cc0c4);
    (*pcVar1)();
  }
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}
