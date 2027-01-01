
void F_437420(void)

{
  uint4 uVar1;
  xunknown2 xVar2;
  uint4 *puVar3;
  int8 *piVar4;
  uint4 uVar5;
  xunknown4 xVar6;
  xunknown4 xVar7;
  xunknown4 xVar8;
  uint8 uVar9;
  int8 unaff_x19;
  int8 iVar10;
  int8 unaff_x21;
  uint8 uVar11;
  uint8 unaff_x22;
  uint4 *unaff_x23;
  int8 *unaff_x24;
  int4 unaff_w25;
  char *unaff_x26;
  int8 unaff_x27;
  int4 unaff_w28;
  float4 unaff_s8;
  xunknown4 *in_stack_00000070;
  uint4 in_stack_00000078;
  int8 in_stack_00000080;
  uint4 in_stack_00000088;
  int8 in_stack_00000090;
  xunknown8 in_stack_000000e0;
  xunknown8 in_stack_000000e8;
  xunknown8 in_stack_000000f0;
  xunknown8 in_stack_000000f8;
  xunknown2 in_stack_00000108;
  xunknown1 xStack000000000000010a;
  xunknown1 xStack000000000000010c;
  
  do {
    func_0x00011d130240((float8)((float4)*unaff_x23 * unaff_s8),xRam000000011ce6da68,xRam000000011ce6da30,0x4c0,
                        unaff_w25,(int2)unaff_x23[1],*(xunknown2 *)((int8)unaff_x23 + 6));
    puVar3 = unaff_x23;
    piVar4 = unaff_x24;
    do {
      unaff_w25 = unaff_w25 + 1;
      if (unaff_w25 == 0x11) {
        _xStack000000000000010a = 0xffff;
        xVar8 = 0;
        if (in_stack_00000078 != 0) {
          F_436A40(in_stack_000000f8,in_stack_000000f0,in_stack_000000e8,in_stack_000000e0,in_stack_00000078,
                   &xStack000000000000010c,&xStack000000000000010a);
          xVar8 = func_0x00011cf04910(*(xunknown2 *)(*(int8 *)(in_stack_00000080 + 0xa18) + 0x7e8),
                                      *(xunknown2 *)(*(int8 *)(in_stack_00000080 + 0xa18) + 0x7ea),0,0x10000,
                                      _xStack000000000000010a);
        }
        if ((**(char **)(unaff_x19 + 0xa20) != '\0') && ((*(uint2 *)(iRam000000011ce6da28 + 2) >> 5 & 1) != 0)) {
          func_0x00011d130240(xRam000000011ce6da78,xRam000000011ce6da70,0xe0,in_stack_000000f8,in_stack_000000f0,
                              in_stack_000000e8,in_stack_000000e0,in_stack_00000078);
        }
        if (in_stack_00000088 == 0) {
          uVar9 = 0;
          uVar11 = 0;
        }
        else {
          uVar9 = 0;
          if ((uint8)in_stack_00000088 != 0) {
            uVar9 = ((uint8)in_stack_00000078 * 0x10000 + (uint8)(in_stack_00000088 >> 1)) / (uint8)in_stack_00000088;
          }
          uVar11 = uVar9 & 0xffffffff;
        }
        xVar6 = func_0x00011cf04910((uint8)((uint4)*(uint2 *)(*(int8 *)(in_stack_00000080 + 0xa18) + 0x920) * 0x10000
                                           + 0x32) / 100,
                                    (uint8)((uint4)*(uint2 *)(*(int8 *)(in_stack_00000080 + 0xa18) + 0x922) * 0x10000
                                           + 0x32) / 100,0,xVar8,uVar9);
        xVar7 = func_0x00011cf04910(0x1555,0x2aab,0,xVar6,*in_stack_00000070);
        if ((**(char **)(unaff_x19 + 0xa20) != '\0') && ((*(uint2 *)(iRam000000011ce6da28 + 2) >> 5 & 1) != 0)) {
          func_0x00011d130240(xRam000000011ce6da80,xRam000000011ce6da70,0x126,in_stack_00000078,xVar8,xVar6,
                              in_stack_00000088,uVar11);
        }
        *(xunknown4 *)(in_stack_00000090 + 0x34) = 0;
        *(uint4 *)(in_stack_00000090 + 0x38) = in_stack_00000078;
        *(xunknown4 *)(in_stack_00000090 + 0x3c) = xVar8;
        *(xunknown4 *)(in_stack_00000090 + 0x40) = xVar6;
        *(xunknown4 *)(in_stack_00000090 + 0x44) = *in_stack_00000070;
        *(int4 *)(in_stack_00000090 + 0x48) = (int4)uVar11;
        *(xunknown4 *)(in_stack_00000090 + 0x4c) = xVar7;
        *(xunknown2 *)(in_stack_00000090 + 0x50) = _xStack000000000000010a;
        iVar10 = *(int8 *)(in_stack_00000080 + 0xa18);
        in_stack_00000070[0x25] = xVar7;
        xVar8 = *in_stack_00000070;
        xVar6 = func_0x00011cf04910(*(xunknown2 *)(iVar10 + 0x7e0),*(xunknown2 *)(iVar10 + 0x7e2),0x10000,0,
                                    in_stack_00000108);
        xVar8 = func_0x00011cf04910((uint8)*(uint2 *)(iVar10 + 0x7e4) << 6,(uint8)*(uint2 *)(iVar10 + 0x7e6) << 6,
                                    xVar6,0,xVar8);
        in_stack_00000070[0x26] = xVar8;
        return;
      }
      unaff_x24 = piVar4 + 3;
      unaff_x23 = puVar3 + 2;
      uVar1 = *(uint4 *)(piVar4 + 2);
      uVar9 = (uint8)uVar1;
      if (uVar1 == 0) {
        *(xunknown2 *)(puVar3 + 3) = 0;
        *(xunknown2 *)((int8)puVar3 + 0xe) = 0;
        *unaff_x23 = 0;
      }
      else {
        uVar5 = 0xffffffff;
        if (unaff_w28 != 0) {
          uVar5 = 0;
          if (unaff_x22 != 0) {
            uVar5 = (uint4)((unaff_x21 + uVar9 * 0x10000) / unaff_x22);
          }
        }
        *unaff_x23 = uVar5;
        xVar2 = 0;
        if (uVar9 != 0) {
          xVar2 = (xunknown2)(((uint8)(uVar1 >> 1) + *unaff_x24) / uVar9);
        }
        *(xunknown2 *)(puVar3 + 3) = xVar2;
        xVar2 = 0;
        if (uVar9 != 0) {
          xVar2 = (xunknown2)(((uint8)(uVar1 >> 1) + piVar4[4]) / uVar9);
        }
        *(xunknown2 *)((int8)puVar3 + 0xe) = xVar2;
      }
      puVar3 = unaff_x23;
      piVar4 = unaff_x24;
    } while ((*unaff_x26 == '\0') || ((*(uint2 *)(*(int8 *)(unaff_x27 + 0xa28) + 2) >> 5 & 1) == 0));
  } while( true );
}
