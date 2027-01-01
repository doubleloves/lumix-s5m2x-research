
void F_43F210(void)

{
  xunknown8 xVar1;
  xunknown8 xVar2;
  xunknown8 xVar3;
  int8 iVar4;
  int8 unaff_x21;
  int8 unaff_x23;
  int8 unaff_x24;
  int8 unaff_x26;
  xunknown4 *unaff_x27;
  xunknown2 *unaff_x28;
  xunknown8 xVar5;
  xunknown8 xVar6;
  xunknown8 xVar7;
  int8 in_stack_00000080;
  xunknown8 in_stack_00000088;
  xunknown8 xStack00000000000000a8;
  xunknown2 xStack00000000000000b0;
  xunknown1 xStack00000000000000b2;
  xunknown1 xStack00000000000000b4;
  xunknown1 xStack00000000000000b5;
  xunknown1 xStack00000000000000b6;
  xunknown1 xStack00000000000000b7;
  xunknown1 xStack00000000000000b8;
  xunknown1 xStack00000000000000b9;
  xunknown1 xStack00000000000000ba;
  xunknown1 xStack00000000000000bb;
  xunknown2 xStack00000000000000bc;
  xunknown2 xStack00000000000000be;
  xunknown8 xStack00000000000000c0;
  xunknown8 in_stack_000000c8;
  xunknown8 xStack00000000000000d0;
  xunknown8 in_stack_000000d8;
  xunknown8 xStack00000000000000e0;
  xunknown8 in_stack_000000e8;
  xunknown8 xStack00000000000000f0;
  xunknown8 in_stack_000000f8;
  xunknown2 xStack0000000000000100;
  xunknown2 xStack0000000000000102;
  xunknown2 xStack0000000000000104;
  xunknown2 xStack0000000000000108;
  xunknown2 xStack000000000000010a;
  xunknown2 xStack000000000000010c;
  xunknown2 xStack000000000000010e;
  xunknown2 xStack0000000000000110;
  xunknown1 xStack0000000000000112;
  xunknown1 xStack0000000000000113;
  xunknown8 xStack0000000000000118;
  xunknown8 in_stack_00000120;
  xunknown8 in_stack_00000128;
  xunknown8 in_stack_00000130;
  xunknown8 in_stack_00000138;
  xunknown2 xStack0000000000000140;
  xunknown2 xStack0000000000000146;
  xunknown2 xStack0000000000000148;
  xunknown2 xStack000000000000014e;
  unkbyte7 Stack0000000000000150;
  xunknown1 xStack0000000000000157;
  xunknown8 in_stack_00000158;
  xunknown4 xStack0000000000000160;
  unkbyte3 Stack0000000000000168;
  unkbyte5 Stack000000000000016b;
  unkbyte3 Stack0000000000000170;
  unkbyte5 Stack0000000000000173;
  xunknown1 xStack0000000000000178;
  xunknown2 in_stack_000002a0;
  xunknown2 in_stack_000002a2;
  xunknown2 in_stack_000002b0;
  xunknown2 in_stack_000002b2;
  xunknown1 in_stack_000002b5;
  xunknown1 in_stack_000002bc;
  xunknown8 in_stack_000002c0;
  xunknown8 in_stack_000002c8;
  int4 in_stack_0000070c;
  xunknown1 in_stack_00000774;
  xunknown1 axStack_7ffffffe [2147483646];
  
  iVar4 = *(int8 *)(unaff_x21 + 0xd60);
  func_0x00011ca3625c(iVar4 + 0x107c,0,0x414);
  func_0x00011ca3625c(iVar4 + 0x1490,0,0x1a4);
  func_0x00011ca3625c(iVar4 + 0x1634,0,0x40);
  func_0x00011ce79750(axStack_7ffffffe + 0x800002ae,axStack_7ffffffe + 0x800002f6);
  if (0x10 < in_stack_0000070c - 9U) {
    func_0x00011ca3625c(iVar4 + 0x24,0,0x1058);
    func_0x00011ced5880(axStack_7ffffffe + 0x80000306,1,0,&xStack0000000000000178);
    func_0x00011ce6de60(axStack_7ffffffe + 0x800002f6,&xStack0000000000000178,axStack_7ffffffe + 0x80000212,
                        iVar4 + 0x24);
    if ((**(char **)(unaff_x24 + 0xd78) != '\0') && ((*(uint2 *)(iRam000000011ce75d80 + 2) >> 3 & 1) != 0)) {
      func_0x00011d130240(xRam000000011ce75e78,xRam000000011ce75e58,0xc8b,in_stack_000002a0,in_stack_000002a2);
    }
  }
  func_0x00011ce72c20(axStack_7ffffffe + 0x800002ae,axStack_7ffffffe + 0x80000212,(int8)&xStack00000000000000a8 + 6,
                      *(xunknown8 *)(unaff_x21 + 0xd60));
  if ((**(char **)(unaff_x24 + 0xd78) != '\0') && ((*(uint2 *)(iRam000000011ce75d80 + 2) >> 3 & 1) != 0)) {
    func_0x00011d130240(xRam000000011ce75e78,xRam000000011ce75e58,0xc93,xStack00000000000000a8._6_2_,
                        xStack00000000000000b0);
  }
  if (*(int4 *)(unaff_x26 + 0x46c) == 1) {
    xStack00000000000000a8._6_2_ = *unaff_x28;
    xStack00000000000000b0 = unaff_x28[1];
    xStack00000000000000b2 = 1;
  }
  func_0x00011ce727d0(axStack_7ffffffe + 0x800002ae,(int8)&xStack00000000000000a8 + 6,
                      **(int8 **)(unaff_x23 + 0xe68) + 0x26e,in_stack_00000088,*(xunknown8 *)(unaff_x21 + 0xd60));
  *unaff_x27 = _xStack0000000000000100;
  unaff_x27[1] = _xStack0000000000000104;
  *(xunknown2 *)(unaff_x27 + 2) = xStack0000000000000108;
  *(xunknown2 *)((int8)unaff_x27 + 10) = xStack000000000000010a;
  *(xunknown2 *)(unaff_x27 + 3) = xStack000000000000010c;
  *(xunknown2 *)((int8)unaff_x27 + 0xe) = xStack000000000000010e;
  *(xunknown2 *)(unaff_x27 + 4) = xStack0000000000000110;
  *(xunknown1 *)((int8)unaff_x27 + 0x12) = xStack0000000000000112;
  *(xunknown1 *)((int8)unaff_x27 + 0x13) = xStack0000000000000113;
  func_0x00011ce72a40();
  xStack0000000000000118 = 0;
  in_stack_00000120 = 0;
  in_stack_00000128 = 0;
  in_stack_00000130 = 0;
  in_stack_00000138 = 0;
  _xStack0000000000000140 = 0;
  _xStack0000000000000148 = 0;
  _Stack0000000000000150 = 0;
  in_stack_00000158 = 0;
  _xStack0000000000000160 = 0;
  _Stack0000000000000168 = 0;
  _Stack0000000000000170 = 0;
  func_0x00011ce6a600(&xStack00000000000000c0);
  xVar7 = xRam000000011ce75e80;
  xVar5 = NEON_umin(xStack00000000000000c0,xRam000000011ce75e80,4);
  xVar5 = NEON_umin(CONCAT44((int4)((uint8)xVar5 >> 0x20) + 0x20U >> 6,(int4)xVar5 + 0x20U >> 6),0x1fff00001fff,4);
  xVar6 = NEON_umin(in_stack_000000c8,xRam000000011ce75e80,4);
  xVar6 = NEON_umin(CONCAT44((int4)((uint8)xVar6 >> 0x20) + 0x20U >> 6,(int4)xVar6 + 0x20U >> 6),0x1fff00001fff,4);
  xStack0000000000000118 =
       CONCAT26((int2)((uint8)xVar6 >> 0x20),CONCAT24((int2)xVar6,CONCAT22((int2)((uint8)xVar5 >> 0x20),(int2)xVar5)))
  ;
  xVar5 = NEON_umin(in_stack_000002c8,xRam000000011ce75e80,4);
  xVar6 = NEON_umin(CONCAT44((int4)((uint8)xVar5 >> 0x20) + 0x20U >> 6,(int4)xVar5 + 0x20U >> 6),0x1fff00001fff,4);
  xVar5 = NEON_umin(in_stack_000002c0,xRam000000011ce75e80,4);
  xVar5 = NEON_umin(CONCAT44((int4)((uint8)xVar5 >> 0x20) + 0x20U >> 6,(int4)xVar5 + 0x20U >> 6),0x1fff00001fff,4);
  in_stack_00000120 =
       CONCAT26((int2)((uint8)xVar6 >> 0x20),CONCAT24((int2)xVar6,CONCAT22((int2)((uint8)xVar5 >> 0x20),(int2)xVar5)))
  ;
  func_0x00011ce6a730(0x100,0,&xStack00000000000000d0);
  func_0x00011ce6a730(0x500,0,&xStack00000000000000e0);
  func_0x00011ce6a730(0x700,0,&xStack00000000000000f0);
  xVar3 = _Stack0000000000000170;
  xVar2 = _Stack0000000000000168;
  xVar1 = _Stack0000000000000150;
  xVar6 = _xStack0000000000000148;
  xVar5 = _xStack0000000000000140;
  _xStack0000000000000140 = CONCAT71(stack0x00000141,in_stack_00000774);
  xStack0000000000000146 = SUB82(xVar5,6);
  _xStack0000000000000140 = CONCAT24(xStack0000000000000102,CONCAT22(xStack0000000000000100,xStack0000000000000140));
  xStack000000000000014e = SUB82(xVar6,6);
  _xStack0000000000000148 = CONCAT24(xStack0000000000000108,CONCAT22(xStack0000000000000104,xStack0000000000000148));
  xVar5 = NEON_umin(xStack00000000000000d0,xVar7,4);
  xVar5 = NEON_umin(CONCAT44((int4)((uint8)xVar5 >> 0x20) + 0x20U >> 6,(int4)xVar5 + 0x20U >> 6),0x1fff00001fff,4);
  xVar6 = NEON_umin(in_stack_000000d8,xVar7,4);
  xVar6 = NEON_umin(CONCAT44((int4)((uint8)xVar6 >> 0x20) + 0x20U >> 6,(int4)xVar6 + 0x20U >> 6),0x1fff00001fff,4);
  in_stack_00000128 =
       CONCAT26((int2)((uint8)xVar6 >> 0x20),CONCAT24((int2)xVar6,CONCAT22((int2)((uint8)xVar5 >> 0x20),(int2)xVar5)))
  ;
  xVar5 = NEON_umin(in_stack_000000e8,xVar7,4);
  xVar6 = NEON_umin(CONCAT44((int4)((uint8)xVar5 >> 0x20) + 0x20U >> 6,(int4)xVar5 + 0x20U >> 6),0x1fff00001fff,4);
  xVar5 = NEON_umin(xStack00000000000000e0,xVar7,4);
  xVar5 = NEON_umin(CONCAT44((int4)((uint8)xVar5 >> 0x20) + 0x20U >> 6,(int4)xVar5 + 0x20U >> 6),0x1fff00001fff,4);
  in_stack_00000130 =
       CONCAT26((int2)((uint8)xVar6 >> 0x20),CONCAT24((int2)xVar6,CONCAT22((int2)((uint8)xVar5 >> 0x20),(int2)xVar5)))
  ;
  xVar5 = NEON_umin(xStack00000000000000f0,xVar7,4);
  xVar5 = NEON_umin(CONCAT44((int4)((uint8)xVar5 >> 0x20) + 0x20U >> 6,(int4)xVar5 + 0x20U >> 6),0x1fff00001fff,4);
  xVar7 = NEON_umin(in_stack_000000f8,xVar7,4);
  xVar7 = NEON_umin(CONCAT44((int4)((uint8)xVar7 >> 0x20) + 0x20U >> 6,(int4)xVar7 + 0x20U >> 6),0x1fff00001fff,4);
  in_stack_00000138 =
       CONCAT26((int2)((uint8)xVar7 >> 0x20),CONCAT24((int2)xVar7,CONCAT22((int2)((uint8)xVar5 >> 0x20),(int2)xVar5)))
  ;
  xStack0000000000000157 = SUB81(xVar1,7);
  Stack0000000000000150 =
       CONCAT16(*(xunknown1 *)(unaff_x26 + 0x45f),
                CONCAT15(in_stack_000002b5,CONCAT14(in_stack_000002bc,*(xunknown4 *)(unaff_x28 + 0xe))));
  _xStack0000000000000160 = CONCAT71(stack0x00000161,*(xunknown1 *)(*(int8 *)(unaff_x26 + 8) + 0x102));
  _xStack0000000000000160 = CONCAT44(*(xunknown4 *)(unaff_x26 + 0x4d0),xStack0000000000000160);
  Stack000000000000016b = SUB85(xVar2,3);
  Stack0000000000000168 = CONCAT12(xStack00000000000000b5,CONCAT11(xStack00000000000000b9,xStack00000000000000b4));
  _Stack0000000000000168 =
       CONCAT17(xStack00000000000000b7,
                CONCAT16(xStack00000000000000b6,CONCAT24(xStack00000000000000bc,_Stack0000000000000168)));
  Stack0000000000000173 = SUB85(xVar3,3);
  Stack0000000000000170 = CONCAT12(xStack00000000000000bb,CONCAT11(xStack00000000000000ba,xStack00000000000000b8));
  xVar7 = _Stack0000000000000170;
  Stack0000000000000173._3_2_ = SUB82(xVar3,6);
  _Stack0000000000000170 = CONCAT24(xStack00000000000000be,(int4)xVar7);
  func_0x00011d3d0d60(&xStack0000000000000118);
  iVar4 = *(int8 *)(in_stack_00000080 + 0xdf8);
  *(int4 *)(iVar4 + 0x20) = in_stack_0000070c;
  *(xunknown2 *)(iVar4 + 0x24) = in_stack_000002b0;
  *(xunknown2 *)(iVar4 + 0x26) = in_stack_000002b2;
  return;
}
