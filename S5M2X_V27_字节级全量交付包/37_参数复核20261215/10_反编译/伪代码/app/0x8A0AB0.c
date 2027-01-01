
void F_8A0AB0(void)

{
  int4 *piVar1;
  uint4 uVar2;
  int8 iVar3;
  int8 unaff_x21;
  xunknown1 xStack0000000000000058;
  int8 in_stack_00000060;
  int8 in_stack_00000068;
  xunknown8 xStack0000000000000078;
  xunknown8 in_stack_00000080;
  xunknown8 in_stack_00000088;
  xunknown8 in_stack_00000090;
  xunknown8 in_stack_00000098;
  int4 *in_stack_000000a0;
  xunknown8 in_stack_000000a8;
  xunknown8 in_stack_000000b8;
  int4 in_stack_000000c0;
  xunknown8 in_stack_00000138;
  xunknown8 in_stack_00000140;
  int4 iStack0000000000000178;
  int4 iStack000000000000017c;
  xunknown8 in_stack_00000180;
  xunknown8 in_stack_00000188;
  xunknown8 in_stack_00000190;
  char in_stack_00000198;
  
  func_0x00011d300890();
  func_0x00011d3364c0();
  uVar2 = *(uint1 *)(iRam000000011d2d6bf0 + 0x18809) & 0xf;
  if ((*(uint1 *)(iRam000000011d2d6bf0 + 0x18809) & 0xf) == 0) {
    *piRam000000011d2d6bf8 = 0;
    xStack0000000000000078 = 0;
    in_stack_00000080 = 0;
    in_stack_00000088 = 0;
    in_stack_00000090 = 0;
    in_stack_00000098 = 0;
    in_stack_000000a0 = (int4 *)0x0;
    in_stack_000000a8 = 0;
    if (in_stack_000000c0 == -1) goto code_r0x00011d2d6a64;
    iVar3 = func_0x00011d26cae0();
    piVar1 = piRam000000011d2d6bf8;
    if ((((*(char *)(iVar3 + 0x120) == '\0') || (*(char *)(iVar3 + 0x121) == '\0')) ||
        (*(char *)(iVar3 + 0x122) == '\0')) || (*(char *)(iVar3 + 0x123) == '\0')) goto code_r0x00011d2d6a64;
    xStack0000000000000078 = in_stack_00000138;
    in_stack_00000080 = in_stack_00000140;
    if (in_stack_00000198 == '\0') {
      in_stack_00000088 = CONCAT44(iStack000000000000017c,iStack0000000000000178);
      in_stack_00000090 = in_stack_00000180;
    }
    else {
      in_stack_00000090 = in_stack_00000190;
      in_stack_00000088._4_4_ = (int4)((uint8)in_stack_00000188 >> 0x20);
      in_stack_00000088 =
           CONCAT44(in_stack_00000088._4_4_ + iStack000000000000017c,iStack0000000000000178 + (int4)in_stack_00000188)
      ;
    }
    in_stack_00000098 = CONCAT44(in_stack_000000b8._4_4_,in_stack_000000c0);
    *piRam000000011d2d6bf8 = in_stack_000000c0;
    in_stack_000000a0 = piVar1;
    in_stack_000000a8 = xRam000000011d2d6c00;
    uVar2 = func_0x00011cdc04e0(&xStack0000000000000078);
  }
  if (uVar2 == 1) {
    func_0x00011d2e7e50(in_stack_000000c0);
  }
code_r0x00011d2d6a64:
  func_0x00011d2f9aa0();
  in_stack_00000060 = in_stack_00000068 + 0x18;
  func_0x00011d300c00(unaff_x21 + 0x10,&xStack0000000000000058);
  func_0x00011d2d67f0();
  func_0x00011d303440(*(xunknown4 *)(in_stack_00000068 + 0x18));
  return;
}
