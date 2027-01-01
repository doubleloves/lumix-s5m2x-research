
xunknown8 F_38F0D0(void)

{
  uint1 uVar1;
  int4 iVar2;
  xunknown1 xVar3;
  char cVar4;
  xunknown2 xVar5;
  int4 iVar6;
  uint4 uVar7;
  int4 iVar8;
  xunknown1 *pxVar9;
  int8 unaff_x19;
  int8 unaff_x20;
  int4 unaff_w21;
  int8 iVar10;
  xunknown8 xVar11;
  int8 iVar12;
  int8 unaff_x28;
  
  cVar4 = func_0x00011d1cccf0();
  if ((cVar4 == '\0') || (*piRam000000011cdc7478 == 1)) {
    if ((*(uint1 *)(*(int8 *)(*(int8 *)(unaff_x19 + 0x468) + 0x7b8) + 1) & 0x40) != 0 && unaff_w21 != 0) {
      xVar11 = 1;
      **(xunknown4 **)(unaff_x20 + 0x470) = 0;
      *piRam000000011cdc7478 = 0;
    }
    else {
      if (((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xde0) >> 3 & 1) != 0) && (*piRam000000011cdc7568 == 1)) {
        *pxRam000000011cdc7570 = *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x94);
      }
      iVar12 = *(int8 *)(unaff_x19 + 0x468);
      *(int4 *)(iVar12 + 0x544) = *(int4 *)(iVar12 + 0x538) - *(int4 *)(iVar12 + 0x544);
      func_0x00011cda2160();
      xVar5 = func_0x00011d1e6630();
      iVar10 = iRam000000011cdc74d8;
      *(char *)(iRam000000011cdc74d8 + 0xff0) = (char)xVar5;
      *(char *)(iVar10 + 0xff1) = (char)((uint2)xVar5 >> 8);
      func_0x00011cd77090();
      uVar7 = func_0x00011cda7060(0,*(xunknown1 *)(iVar12 + 0x8a),0,xRam000000011cdc7530);
      iVar10 = *(int8 *)(unaff_x28 + 0x480);
      *(uint1 *)(iVar10 + 0x2ea8) =
           *(uint1 *)(iVar10 + 0x2ea8) & 0x80 | *(uint1 *)(iVar10 + 0x2ea8) & 0x3f | (uint1)((uVar7 & 1) << 6);
      uVar1 = *(uint1 *)(*(int8 *)(iVar12 + 0x7e8) + 1);
      *(uint1 *)(*(int8 *)(iVar12 + 0x7e8) + 1) = uVar1 & 0x80 | uVar1 & 0x3f | (uint1)((uVar7 & 1) << 6);
      if ((unaff_w21 == 0) || (*(char *)(iVar12 + 0x5c0) == '\x01')) {
        *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6fd) = *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6fd) | 0x80;
      }
      else {
        if (((*(char *)(iVar10 + 0xd68) != '\x05') && (*(int2 *)(iRam000000011cdc74c8 + 8) != 9)) &&
           (*(char *)(iRam000000011cdc74c8 + 0xd8) == '\0')) {
          *(uint1 *)(iVar12 + 0x6fd) = *(uint1 *)(iVar12 + 0x6fd) | 0x40;
        }
        pxVar9 = *(xunknown1 **)(unaff_x19 + 0x468);
        pxVar9[0x57b] = *pxVar9;
        *(xunknown4 *)(pxVar9 + 0xa4) = *(xunknown4 *)(pxVar9 + 0x94);
        *(xunknown4 *)(pxVar9 + 0x580) = *(xunknown4 *)(pxVar9 + 0x94);
        *(xunknown4 *)(pxVar9 + 0x59c) = *(xunknown4 *)(pxVar9 + 0x598);
        func_0x00011cd5be90();
        func_0x00011cd5bc80();
        iVar10 = iRam000000011cdc7538;
        xVar3 = func_0x00011cd5d180(*(xunknown1 *)(iRam000000011cdc7538 + 3),0);
        *(xunknown1 *)(iVar10 + 3) = xVar3;
      }
      if (*(char *)(iRam000000011cdc7510 + 0x115) == '\x01') {
        *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6f9) = *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6f9) | 0x20;
      }
      if ((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xddc) & 1) == 0) {
        iVar10 = *(int8 *)(*(int8 *)(unaff_x19 + 0x468) + 0x7c8);
        *(uint1 *)(iVar10 + 1) = *(uint1 *)(iVar10 + 1) | 0x80;
      }
      iVar10 = *(int8 *)(unaff_x28 + 0x480);
      if ((*(char *)(iVar10 + 0xaa0) == '\x02') &&
         ((*(char *)(iVar10 + 0x1810) == '4' || *(char *)(iVar10 + 0x1810) == 'I') && unaff_w21 != 0)) {
        *(uint1 *)(iVar10 + 0xdde) = *(uint1 *)(iVar10 + 0xdde) | 2;
      }
      else {
        iVar10 = *(int8 *)(unaff_x19 + 0x468);
        if (((((**(uint1 **)(iVar10 + 0x7b8) >> 5 & 1) == 0) &&
             ((iVar12 = *(int8 *)(unaff_x28 + 0x480), (*(uint1 *)(iVar12 + 0x2ea8) >> 6 & 1) != 0 &&
              ((uint1)(*(char *)(iVar12 + 0xd68) - 5U) < 2)))) && (*(char *)(iVar12 + 0xd54) == '\0')) &&
           ((*(int4 *)(iVar10 + 0x6f0) != 2 && (iVar8 = func_0x00011d3709c0(), iVar8 != 1)))) {
          *pxRam000000011cdc74a8 = 2;
          *(uint1 *)(iVar10 + 0x6fb) = *(uint1 *)(iVar10 + 0x6fb) | 1;
          *(uint1 *)(iVar12 + 0xdde) = *(uint1 *)(iVar12 + 0xdde) & 0xfd;
        }
        else {
          *pxRam000000011cdc74a8 = 0;
          if (*(char *)(*(int8 *)(unaff_x19 + 0x468) + 0x5c2) == '\0') {
            *piRam000000011cdc7490 = 2;
          }
          else {
            iVar8 = func_0x00011cd4e4c0(5,*(int8 *)(unaff_x19 + 0x468) + 0x70c);
            *piRam000000011cdc7490 = iVar8;
          }
          if ((*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xd68) == '\x05') &&
             (cVar4 = func_0x00011cdc0000(), cVar4 != '\0')) {
            iVar10 = *(int8 *)(unaff_x19 + 0x468);
            *(uint1 *)(iVar10 + 0x706) = *(uint1 *)(iVar10 + 0x706) | 2;
            cVar4 = func_0x00011cdc0110();
            if (cVar4 != '\0') {
              *(uint1 *)(iVar10 + 0x706) = *(uint1 *)(iVar10 + 0x706) | 0x20;
            }
          }
          func_0x00011cdaab90();
          if (*piRam000000011cdc7490 == 2) {
            if (unaff_w21 != 0) {
              *(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xdde) = *(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xdde) | 4;
            }
            xVar11 = 0;
            **(xunknown4 **)(unaff_x20 + 0x470) = 0;
            *piRam000000011cdc7478 = 0;
            goto code_r0x00011cdc41ec;
          }
          *(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xdde) = *(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xdde) & 0xfd;
        }
      }
      xVar11 = 1;
      **(xunknown4 **)(unaff_x20 + 0x470) = 5;
    }
  }
  else {
    xVar11 = 1;
  }
code_r0x00011cdc41ec:
  iVar10 = *(int8 *)(unaff_x19 + 0x468);
  if ((*(uint1 *)(iVar10 + 0x6f9) >> 3 & 1) == 0) {
    return xVar11;
  }
  if ((((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xddc) & 1) == 0) && ((*(uint1 *)(iVar10 + 0x6f9) & 1) == 0)) &&
     (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) != '\x01')) {
    iVar6 = func_0x00011d1cb3f0();
    iVar2 = *(int4 *)(iVar10 + 0x57c) - *(int4 *)(iVar10 + 0x38);
    iVar8 = -iVar2;
    if (-1 < iVar2) {
      iVar8 = iVar2;
    }
    iVar2 = 0;
    if (*(uint2 *)(iRam000000011cdc74c8 + 0x1c) != 0) {
      iVar2 = iVar6 / (int4)(uint4)*(uint2 *)(iRam000000011cdc74c8 + 0x1c);
    }
    if (iVar8 < (int4)(iVar2 * (uint4)*(uint2 *)(iRam000000011cdc7498 + 0x547e))) goto code_r0x00011cdc428c;
  }
  *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6fb) = *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6fb) | 4;
  if (**(int4 **)(unaff_x20 + 0x470) != 0) {
    return xVar11;
  }
code_r0x00011cdc428c:
  func_0x00011cda88c0(0);
  iVar10 = *(int8 *)(unaff_x19 + 0x468);
  *(uint1 *)(iVar10 + 0x6f9) = *(uint1 *)(iVar10 + 0x6f9) & 0xf7;
  if ((*(uint1 *)(iVar10 + 0x6fb) >> 2 & 1) == 0) {
    return xVar11;
  }
  func_0x00011cda3320();
  *(uint1 *)(iVar10 + 0x6fb) = *(uint1 *)(iVar10 + 0x6fb) & 0xfb;
  return xVar11;
}
