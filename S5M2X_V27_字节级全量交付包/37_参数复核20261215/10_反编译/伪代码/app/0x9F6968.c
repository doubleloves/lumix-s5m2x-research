
uint4 F_9F6968(int8 param_1)

{
  int2 iVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  int4 iVar5;
  code *pcVar6;
  int8 iVar7;
  int8 iVar8;
  xunknown8 xVar9;
  code *in_x5;
  xunknown4 unaff_w19;
  int8 unaff_x20;
  int8 unaff_x21;
  int8 unaff_x22;
  int8 unaff_x23;
  uint8 uVar10;
  int8 unaff_x24;
  int8 unaff_x25;
  uint4 unaff_w26;
  int4 unaff_w27;
  int8 unaff_x28;
  xunknown1 xStack0000000000000088;
  xunknown8 in_stack_00000090;
  int4 in_stack_00000098;
  
  (*in_x5)(xRam000000011d42cb08,*(xunknown8 *)(param_1 + 0xad8));
  iVar1 = *(int2 *)(*(int8 *)(unaff_x24 + 0x998) + unaff_x23 * 0x2d0 + 0x52);
  if ((iVar1 == -1) || (*(int4 *)(*(int8 *)(unaff_x24 + 0x998) + (int8)iVar1 * 0x2d0) != 3)) {
    iVar8 = *(int8 *)(unaff_x24 + 0x998);
    iVar7 = iVar8 + unaff_x23 * 0x2d0;
    iVar1 = *(int2 *)(iVar7 + 0x5c);
    if (iVar1 == -1) {
      if ((*(int2 *)(iVar7 + 0x5e) == -1) || (*(int4 *)(iVar8 + (int8)*(int2 *)(iVar7 + 0x5e) * 0x2d0) != 7))
      goto code_r0x00011d42ba34;
    }
    else if ((*(int4 *)(iVar8 + (int8)iVar1 * 0x2d0) != 7) &&
            (((*(int2 *)(iVar7 + 0x5e) == -1 || (*(int4 *)(iVar8 + (int8)*(int2 *)(iVar7 + 0x5e) * 0x2d0) != 7)) &&
             (*(int4 *)(*(int8 *)(unaff_x24 + 0x998) + (int8)iVar1 * 0x2d0) != 6)))) {
code_r0x00011d42ba34:
      if (*(int4 *)(unaff_x28 + 0x94) != 1) goto code_r0x00011d42ba80;
    }
    func_0x00011ca37254(*(xunknown4 *)(iRam000000011d42cb10 + unaff_x21 * 4),&xStack0000000000000088);
    iVar7 = iRam000000011d42caf8;
    if (in_stack_00000090._4_4_ != 0xf) {
      if ((((**(uint4 **)(unaff_x25 + 0x9a0) >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42c9a8 >> 3 & 1) != 0)) &&
         (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
        (*pcVar6)(xRam000000011d42cb18,xRam000000011d42cad8,0x765,xRam000000011d42c9b0,
                  (int8)*(int2 *)(*(int8 *)(unaff_x24 + 0x998) + unaff_x23 * 0x2d0 + 4));
      }
      goto code_r0x00011d42ba80;
    }
    if (unaff_w27 == 0) {
      *(uint4 *)(iRam000000011d42caf8 + 0x20b0) = *(uint4 *)(iRam000000011d42caf8 + 0x20b0) | 0xc0;
      iVar5 = func_0x00011dacd630(0,1);
      *(uint4 *)(iVar7 + 0x20b0) = *(uint4 *)(iVar7 + 0x20b0) & 0xffffff00 | *(uint4 *)(iVar7 + 0x20b0) & 0x3f | 0x80;
      if (iVar5 != 0) goto code_r0x00011d42c128;
      *(uint4 *)(iVar7 + 0x20b0) = *(uint4 *)(iVar7 + 0x20b0) | 0xc0;
      iVar5 = func_0x00011dacd5d0();
      *(uint4 *)(iVar7 + 0x20b0) = *(uint4 *)(iVar7 + 0x20b0) & 0xffffff00 | *(uint4 *)(iVar7 + 0x20b0) & 0x3f | 0x80;
code_r0x00011d42c488:
      if (iVar5 == 0) {
        if ((((**(uint4 **)(unaff_x25 + 0x9a0) >> 2 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42c9a8 >> 3 & 1) != 0))
           && (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
          (*pcVar6)(xRam000000011d42cb20,xRam000000011d42cad8,0x774,xRam000000011d42c9b0,
                    (int8)*(int2 *)(*(int8 *)(unaff_x24 + 0x998) + unaff_x23 * 0x2d0 + 4));
        }
        goto code_r0x00011d42ba80;
      }
      if ((((**(uint4 **)(unaff_x25 + 0x9a0) & 1) != 0) && ((*(uint2 *)*pxRam000000011d42c9a8 >> 2 & 1) != 0)) &&
         (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
        xVar9 = 0x772;
        goto code_r0x00011d42c168;
      }
code_r0x00011d42bfc4:
      unaff_w26 = unaff_w26 | 2;
    }
    else {
      if (unaff_w27 != 1) {
        iVar5 = func_0x00011dacd630(unaff_w27,1);
        if (iVar5 != 0) goto code_r0x00011d42c128;
        iVar5 = func_0x00011dacd5d0(unaff_w27);
        goto code_r0x00011d42c488;
      }
      *(uint4 *)(iRam000000011d42caf8 + 0x20b0) = *(uint4 *)(iRam000000011d42caf8 + 0x20b0) | 0xc000;
      iVar5 = func_0x00011dacd630(1,1);
      *(uint4 *)(iVar7 + 0x20b0) =
           *(uint4 *)(iVar7 + 0x20b0) & 0xffff0000 | *(uint4 *)(iVar7 + 0x20b0) & 0x3fff | 0x8000;
      if (iVar5 == 0) {
        *(uint4 *)(iVar7 + 0x20b0) = *(uint4 *)(iVar7 + 0x20b0) | 0xc000;
        iVar5 = func_0x00011dacd5d0(1);
        *(uint4 *)(iVar7 + 0x20b0) =
             *(uint4 *)(iVar7 + 0x20b0) & 0xffff0000 | *(uint4 *)(iVar7 + 0x20b0) & 0x3fff | 0x8000;
        goto code_r0x00011d42c488;
      }
code_r0x00011d42c128:
      if ((((**(uint4 **)(unaff_x25 + 0x9a0) & 1) == 0) || ((*(uint2 *)*pxRam000000011d42c9a8 >> 2 & 1) == 0)) ||
         (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 == (code *)0x0)) goto code_r0x00011d42bfc4;
      xVar9 = 0x76c;
code_r0x00011d42c168:
      unaff_w26 = unaff_w26 | 2;
      (*pcVar6)(xRam000000011d42ca78,xVar9,xRam000000011d42c9c0,xRam000000011d42cad8,xVar9,xRam000000011d42c9b0,iVar5)
      ;
    }
  }
  else {
code_r0x00011d42ba80:
    *(xunknown4 *)(*(int8 *)(unaff_x24 + 0x998) + unaff_x23 * 0x2d0 + 0x16c) = 0;
    func_0x00011d40ba20(unaff_w19,2);
  }
  uVar2 = func_0x00011d4279c0(unaff_w19,1);
  uVar3 = func_0x00011d4230a0(unaff_w19);
  iVar7 = iRam000000011d42cb40;
  iVar8 = *(int8 *)(unaff_x24 + 0x998) + unaff_x23 * 0x2d0;
  uVar4 = *(uint4 *)(iVar8 + 8);
  if (uVar4 < 2) {
    if (*(int4 *)(iVar8 + 0x7c) == 3) {
      uVar10 = (uint8)uVar4;
      func_0x00011ca366d4(*(xunknown4 *)(iRam000000011d42cb40 + uVar10 * 4),&xStack0000000000000088);
      if (in_stack_00000098 == 0x10) {
        func_0x00011ca37044(*(xunknown4 *)(iVar7 + uVar10 * 4),unaff_w19);
        func_0x00011ca37044(*(xunknown4 *)(iRam000000011d42cb50 + uVar10 * 4),unaff_w19);
        func_0x00011ca37044(*(xunknown4 *)(iRam000000011d42cb58 + uVar10 * 4),unaff_w19);
        if ((((**(uint4 **)(unaff_x25 + 0x9a0) >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42c9a8 >> 3 & 1) != 0))
           && (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
          (*pcVar6)(xRam000000011d42cb60,xRam000000011d42cb28,0x1961,xRam000000011d42c9b0,(int8)*(int2 *)(iVar8 + 4));
        }
      }
      else if ((((**(uint4 **)(unaff_x25 + 0x9a0) >> 3 & 1) != 0) &&
               ((*(uint2 *)*pxRam000000011d42c9a8 >> 3 & 1) != 0)) &&
              (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
        (*pcVar6)(xRam000000011d42cb48,xRam000000011d42cb28,0x195a,xRam000000011d42c9b0,(int8)*(int2 *)(iVar8 + 4));
        uVar4 = 0;
        goto code_r0x00011d42b2bc;
      }
      uVar4 = 0;
    }
    else {
      if ((((**(uint4 **)(unaff_x25 + 0x9a0) & 1) != 0) && ((*(uint2 *)*pxRam000000011d42c9a8 >> 2 & 1) != 0)) &&
         (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
        (*pcVar6)(xRam000000011d42cb38,0x1953,xRam000000011d42c9c0,xRam000000011d42cb28,0x1953,xRam000000011d42c9b0,
                  (int8)*(int2 *)(iVar8 + 4),*(xunknown4 *)(iVar8 + 0x7c));
      }
      uVar4 = 4;
    }
  }
  else {
    if ((((**(uint4 **)(unaff_x25 + 0x9a0) & 1) != 0) && ((*(uint2 *)*pxRam000000011d42c9a8 >> 2 & 1) != 0)) &&
       (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
      (*pcVar6)(xRam000000011d42cb30,0x1946,xRam000000011d42c9c0,xRam000000011d42cb28,0x1946,xRam000000011d42c9b0,
                uVar4);
    }
    uVar4 = 2;
  }
code_r0x00011d42b2bc:
  uVar4 = uVar3 | uVar4 | uVar2 | unaff_w26;
  iVar5 = func_0x00011ca3772c(*(xunknown4 *)(*(int8 *)(unaff_x22 + 0xac8) + unaff_x20 * 4));
  if (iVar5 != 0) {
    if ((((**(uint4 **)(unaff_x25 + 0x9a0) & 1) != 0) && ((*(uint2 *)*pxRam000000011d42c9a8 >> 2 & 1) != 0)) &&
       (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
      (*pcVar6)(xRam000000011d42cb68,0x1ec,xRam000000011d42c9c0,xRam000000011d42c9b8,0x1ec,xRam000000011d42c9b0,
                unaff_w19,1);
    }
    uVar4 = uVar4 | 1;
  }
  return uVar4;
}
