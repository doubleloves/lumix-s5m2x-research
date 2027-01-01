
void F_12310(int4 param_1)

{
  int8 unaff_x19;
  int8 unaff_x20;
  int4 unaff_w21;
  int8 unaff_x22;
  xunknown1 unaff_w23;
  xunknown4 *unaff_x24;
  int8 unaff_x25;
  int8 unaff_x26;
  xunknown8 unaff_x27;
  xunknown1 xStack0000000000000058;
  uint4 in_stack_00000060;
  xunknown4 xStack0000000000000070;
  xunknown4 xStack0000000000000074;
  xunknown4 in_stack_00000078;
  xunknown8 in_stack_000000a0;
  
  do {
    *(int4 *)(*(int8 *)(unaff_x25 + 1000) + unaff_x26 * 4) = param_1;
    *(xunknown1 *)(unaff_x20 + unaff_w21) = unaff_w23;
    unaff_w21 = *(int4 *)(unaff_x22 + 0x58);
    *(xunknown8 *)(unaff_x19 + unaff_x26 * 8) = *(xunknown8 *)(unaff_x22 + -8);
    unaff_x22 = unaff_x22 + 0x68;
    if (unaff_w21 == -1) {
      return;
    }
    unaff_x26 = (int8)unaff_w21;
    *(xunknown1 *)(unaff_x20 + unaff_w21) = 0;
    *(xunknown8 *)(unaff_x19 + unaff_x26 * 8) = unaff_x27;
    func_0x00010f98f780(&xStack0000000000000058,unaff_x22);
    in_stack_00000060 = in_stack_00000060 | 0x20000;
    xStack0000000000000070 = unaff_x24[4];
    in_stack_000000a0 = *(xunknown8 *)(unaff_x24 + 6);
    xStack0000000000000074 = in_stack_00000078;
    in_stack_00000078 = 0;
    param_1 = func_0x00010f93cd60(&xStack0000000000000058);
    unaff_x24 = unaff_x24 + 4;
  } while (-1 < param_1);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}
