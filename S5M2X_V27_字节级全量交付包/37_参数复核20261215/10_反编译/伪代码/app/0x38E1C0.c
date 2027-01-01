
xunknown1 F_38E1C0(void)

{
  char cVar1;
  uint1 uVar2;
  int4 iVar3;
  xunknown1 xVar4;
  int4 *piVar5;
  int8 *piVar6;
  xunknown1 xVar7;
  char cVar8;
  uint1 uVar9;
  xunknown2 xVar10;
  int2 iVar11;
  int2 iVar12;
  uint2 uVar13;
  xunknown4 xVar14;
  int4 iVar15;
  uint4 uVar16;
  uint4 uVar17;
  int4 iVar18;
  uint4 uVar19;
  int4 iVar20;
  uint4 uVar21;
  char *pcVar22;
  int2 *piVar23;
  xunknown4 *pxVar24;
  xunknown1 *pxVar25;
  uint8 uVar26;
  uint1 uVar27;
  bool bVar28;
  int8 unaff_x19;
  int8 unaff_x20;
  uint4 unaff_w21;
  int8 iVar29;
  char *pcVar30;
  int4 unaff_w23;
  uint2 uVar31;
  int8 iVar32;
  uint2 uVar33;
  uint4 *puVar34;
  int8 unaff_x28;
  uint4 uStack0000000000000060;
  xunknown8 xStack0000000000000088;
  xunknown8 xStack0000000000000090;
  xunknown4 xStack0000000000000098;
  xunknown4 xStack000000000000009c;
  uint4 uStack00000000000000a0;
  int4 iStack00000000000000a4;
  int4 iStack00000000000000a8;
  xunknown2 xStack00000000000000ac;
  xunknown2 xStack00000000000000ae;
  xunknown2 xStack00000000000000b0;
  xunknown4 xStack00000000000000b4;
  xunknown4 xStack00000000000000b8;
  xunknown2 xStack00000000000000bc;
  xunknown2 xStack00000000000000be;
  xunknown2 xStack00000000000000c0;
  xunknown2 xStack00000000000000c2;
  uint4 uStack00000000000000c4;
  xunknown1 xStack00000000000000c8;
  
  iVar32 = *(int8 *)(unaff_x19 + 0x468);
  if ((*(int4 *)(iVar32 + 0x6f0) == 1) && ((*(uint1 *)(iVar32 + 0x706) & 1) != 0)) {
    puVar34 = *(uint4 **)(unaff_x20 + 0x470);
    *piRam000000011cdc7478 = 0;
    *puVar34 = 0;
    func_0x00011cd9a150();
    *(uint1 *)(iVar32 + 0x706) = *(uint1 *)(iVar32 + 0x706) & 0xfe;
    pcVar22 = pcRam000000011cdc74a0;
    piVar5 = piRam000000011cdc7490;
    uVar16 = *puVar34;
    if (uVar16 == 5) {
      if (((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xdde) & 2) == 0 || unaff_w21 == 0) &&
         ((cVar8 = *pcRam000000011cdc74a8, cVar8 == '\0' || (*pcRam000000011cdc74a8 = cVar8 + -1, cVar8 == '\x01'))))
      {
        if (*(char *)(*(int8 *)(unaff_x19 + 0x468) + 0x5c2) == '\0') {
          *piRam000000011cdc7490 = 2;
        }
        else {
          iVar18 = func_0x00011cd4e4c0(5,*(int8 *)(unaff_x19 + 0x468) + 0x70c);
          *piRam000000011cdc7490 = iVar18;
        }
        if ((*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xd68) == '\x05') &&
           (cVar8 = func_0x00011cdc0000(), cVar8 != '\0')) {
          iVar32 = *(int8 *)(unaff_x19 + 0x468);
          *(uint1 *)(iVar32 + 0x706) = *(uint1 *)(iVar32 + 0x706) | 2;
          cVar8 = func_0x00011cdc0110();
          if (cVar8 != '\0') {
            *(uint1 *)(iVar32 + 0x706) = *(uint1 *)(iVar32 + 0x706) | 0x20;
          }
        }
        func_0x00011cdaab90();
        if (*piRam000000011cdc7490 == 2) {
code_r0x00011cdc4cc0:
          if (unaff_w21 != 0) {
            *(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xdde) = *(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xdde) | 4;
          }
          xVar7 = 0;
          **(xunknown4 **)(unaff_x20 + 0x470) = 0;
          *piRam000000011cdc7478 = 0;
          goto code_r0x00011cdc41ec;
        }
      }
      goto code_r0x00011cdc41e8;
    }
    if (uVar16 < 6) {
      if (uVar16 == 2) {
        if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) == '\x01') {
          iVar32 = *(int8 *)(unaff_x19 + 0x468);
          if ((*(char *)(iVar32 + 0xa8) == '\0') && (*(int4 *)(iVar32 + 0x5cc) == 0)) {
            *(int4 *)(iVar32 + 0x540) = *(int4 *)(iVar32 + 0x538) - *(int4 *)(iVar32 + 0x540);
          }
          pcVar22 = *(char **)(unaff_x19 + 0x468);
          pcVar22[0x560] = '\a';
          *(int2 *)(pcVar22 + 0x84) = (int2)*pcVar22 * *(int2 *)(pcVar22 + 0x14);
          xVar7 = 1;
          *(xunknown4 *)(pcVar22 + 0x2c) = *(xunknown4 *)(pcVar22 + 0x38);
          **(xunknown4 **)(unaff_x20 + 0x470) = 3;
        }
        else {
          if ((((((*(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6fb) >> 1 & 1) != 0) ||
                (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xb7c) != '\x01')) ||
               (cVar8 = func_0x00011d1ccd70(), cVar8 != '\0')) ||
              ((cVar8 = func_0x00011d1ad610(), cVar8 != '\0' || (*piRam000000011cdc7490 != 2)))) ||
             (cVar8 = func_0x00011cda9a30(), cVar8 == '\0')) goto code_r0x00011cdc41e8;
          iVar32 = *(int8 *)(unaff_x19 + 0x468);
          if (*(int4 *)(iVar32 + 0x5cc) == 3) {
            if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0x2f32) != '\x01') goto code_r0x00011cdc41e8;
          }
          else if (*(char *)(iVar32 + 0xa8) == '\0' && *(int4 *)(iVar32 + 0x5cc) == 0) {
            *(int4 *)(iVar32 + 0x540) = *(int4 *)(iVar32 + 0x538) - *(int4 *)(iVar32 + 0x540);
          }
          if ((*(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6fb) >> 3 & 1) != 0) {
            *(xunknown2 *)(*(int8 *)(unaff_x19 + 0x468) + 0x53c) = 0;
            *(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xddc) = *(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xddc) | 0x40
            ;
          }
          if ((*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) != '\b') ||
             (*(char *)(*(int8 *)(unaff_x19 + 0x468) + 0x784) != '\0')) {
            iVar32 = *(int8 *)(unaff_x19 + 0x468);
            *(xunknown1 *)(iVar32 + 0x560) = 2;
            *(xunknown4 *)(iVar32 + 0x57c) = *(xunknown4 *)(iVar32 + 0x30);
          }
          xVar7 = 1;
          **(xunknown4 **)(unaff_x20 + 0x470) = 3;
        }
      }
      else if (uVar16 < 3) {
        if (uVar16 == 0) {
          xVar10 = *(xunknown2 *)(iRam000000011cdc7498 + 0x5474);
          iVar32 = *(int8 *)(unaff_x19 + 0x468);
          *(xunknown2 *)(iVar32 + 0xaa) = xVar10;
          *(xunknown2 *)(iVar32 + 0xac) = xVar10;
          if ((*piRam000000011cdc7478 != 2) || ((*(uint1 *)(iVar32 + 0x706) & 1) != 0)) {
            if (*(int4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6f0) == 2) {
              func_0x00011cdc0200(0);
            }
            else {
              func_0x00011cd9cc80();
              func_0x00011cd9cb70();
            }
            iVar32 = *(int8 *)(unaff_x19 + 0x468);
            if (*(int4 *)(iVar32 + 0x5cc) == 0) {
              func_0x00011cd50fb0();
              func_0x00011cda3150();
              *(xunknown4 *)(iVar32 + 0x5d0) = 0;
            }
            else {
              *(int4 *)(iVar32 + 0x5d0) = *(int4 *)(iVar32 + 0x5cc);
            }
            func_0x00011cda3480();
            func_0x00011cd8b720();
            iVar32 = *(int8 *)(unaff_x19 + 0x468);
            *(xunknown4 *)(iVar32 + 0x28) = *(xunknown4 *)(iVar32 + 0x38);
            *(uint1 *)(iVar32 + 0x6fb) = *(uint1 *)(iVar32 + 0x6fb) & 0xdf;
            *pcRam000000011cdc74a0 = '\0';
            *pcRam000000011cdc74a8 = '\0';
            *(uint1 *)(iVar32 + 0x706) = *(uint1 *)(iVar32 + 0x706) & 0xfe;
          }
          iVar18 = func_0x00011cdc2e70();
          *piRam000000011cdc7478 = iVar18;
          if (iVar18 == 2) {
code_r0x00011cdc4e54:
            func_0x00011cd9a150();
            xVar7 = 1;
          }
          else if (iVar18 == 0) {
            pcVar22 = *(char **)(unaff_x19 + 0x468);
            if (*(int4 *)(pcVar22 + 0x6f0) == 2) {
              iVar18 = func_0x00011d3709c0();
              if ((iVar18 != 3) && (iVar18 = func_0x00011d3709c0(), iVar18 != 4)) goto code_r0x00011cdc41d8;
              func_0x00011cd9c160();
              if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) == '\b') {
                *(int2 *)(iRam000000011cdc74b0 + 0xe) =
                     (int2)*(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x2c) -
                     (int2)*(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x38);
                xVar7 = 3;
              }
              else {
                *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x57c) =
                     *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x2c);
                xVar7 = 1;
              }
              *(xunknown1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x560) = xVar7;
              xVar7 = 1;
              *piRam000000011cdc74b8 = -1;
              *puRam000000011cdc74c0 = 0;
              **(xunknown4 **)(unaff_x20 + 0x470) = 9;
            }
            else {
              if (unaff_w23 != 0) goto code_r0x00011cdc4e54;
              cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
              if (cVar8 == '\b') {
                pcVar22[0x560] = '\x03';
                *(uint4 *)(pcVar22 + 0x75c) =
                     *(int4 *)(pcVar22 + 0x2c) - (int4)*pcVar22 * (uint4)*(uint2 *)(pcVar22 + 0x758);
                xVar14 = func_0x00011cd8b6d0();
                *(xunknown4 *)(pcVar22 + 0x75c) = xVar14;
                *(int2 *)(iRam000000011cdc74b0 + 0xe) = (int2)xVar14 - (int2)*(xunknown4 *)(pcVar22 + 0x38);
                pxVar24 = *(xunknown4 **)(unaff_x20 + 0x470);
                if (*(uint2 *)((int8)piRam000000011cdc74c8 + 0x1c) < 0x3d) {
code_r0x00011cdc59f0:
                  *pxVar24 = 2;
                }
                else {
                  *pxVar24 = 0xb;
                  *piRam000000011cdc74d0 = 0;
                }
              }
              else if (cVar8 == '\x01') {
                if (((pcVar22[0xa9] != '\0') || (iVar18 = func_0x00011d3709c0(), iVar18 == 3)) ||
                   (iVar18 = func_0x00011d3709c0(), iVar18 == 4)) {
code_r0x00011cdc59d8:
                  iVar32 = *(int8 *)(unaff_x19 + 0x468);
                  *(xunknown1 *)(iVar32 + 0x560) = 1;
                  *(xunknown4 *)(iVar32 + 0x57c) = *(xunknown4 *)(iVar32 + 0x2c);
                  pxVar24 = *(xunknown4 **)(unaff_x20 + 0x470);
                  goto code_r0x00011cdc59f0;
                }
                pcVar22[0x560] = '\a';
                *(int2 *)(pcVar22 + 0x84) =
                     -((int2)*pcVar22 * *(int2 *)(iRam000000011cdc7498 + 0x54ec) * *(int2 *)(pcVar22 + 0x14));
                **(xunknown4 **)(unaff_x20 + 0x470) = 2;
              }
              else if (cVar8 == '\x02' || cVar8 == '\a') {
                pcVar22[0x560] = '\x02';
                pxVar24 = *(xunknown4 **)(unaff_x20 + 0x470);
                *(int4 *)(pcVar22 + 0x57c) = *(int4 *)(pcVar22 + 0x2c);
                *pxVar24 = 3;
              }
              else {
                if (((*(int4 *)(pcVar22 + 0x38) != *(int4 *)(pcVar22 + 0x2c)) &&
                    (((uint1)pcVar22[0x704] >> 6 & 1) == 0)) ||
                   ((cVar8 = func_0x00011d1ccd70(), cVar8 != '\0' || (cVar8 = func_0x00011d1ad610(), cVar8 != '\0'))))
                goto code_r0x00011cdc59d8;
                iVar32 = *(int8 *)(unaff_x19 + 0x468);
                *(xunknown1 *)(iVar32 + 0x560) = 2;
                *(xunknown4 *)(iVar32 + 0x57c) = *(xunknown4 *)(iVar32 + 0x30);
                **(xunknown4 **)(unaff_x20 + 0x470) = 3;
              }
              iVar32 = iRam000000011cdc74d8;
              iVar29 = *(int8 *)(unaff_x19 + 0x468);
              *(xunknown4 *)(iVar29 + 0x540) = *(xunknown4 *)(iVar29 + 0x538);
              xVar10 = *(xunknown2 *)(iVar29 + 10);
              *(char *)(iVar32 + 0xfb6) = (char)xVar10;
              *(char *)(iVar32 + 0xfb7) = (char)((uint2)xVar10 >> 8);
              iVar11 = func_0x00011cd89bd0();
              if (iVar11 == 0) goto code_r0x00011cdc41e8;
              uVar16 = *(uint4 *)(iVar29 + 0xc);
              uVar19 = func_0x00011cd89bd0();
              xVar10 = 0;
              if ((uVar19 & 0xffff) != 0) {
                xVar10 = (xunknown2)(uVar16 / (uVar19 & 0xffff));
              }
              *(char *)(iVar32 + 0xf98) = (char)xVar10;
              *(char *)(iVar32 + 0xf99) = (char)((uint2)xVar10 >> 8);
              xVar7 = 1;
            }
          }
          else {
            cVar8 = func_0x00011cdaf5b0();
            iVar32 = *(int8 *)(unaff_x28 + 0x480);
            *(uint1 *)(iVar32 + 0xddc) = *(uint1 *)(iVar32 + 0xddc) & 0xfe | cVar8 == '\x02' & *(uint1 *)(iVar32 + 1);
            iVar32 = *(int8 *)(unaff_x19 + 0x468);
            *(uint1 *)(iVar32 + 0x6f9) = *(uint1 *)(iVar32 + 0x6f9) | 8;
            *(uint1 *)(iVar32 + 0x6f8) = *(uint1 *)(iVar32 + 0x6f8) | 8;
            if ((**(uint1 **)(iVar32 + 0x7a0) >> 4 & 1) == 0) {
              func_0x00011cdc3d40();
            }
            func_0x00011cd9a150();
            cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
            if ((cVar8 == '\x02' || cVar8 == '\a') ||
               ((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xde0) >> 1 & 1) == 0)) goto code_r0x00011cdc4c48;
            iVar32 = *(int8 *)(unaff_x19 + 0x468);
            *(xunknown1 *)(iVar32 + 0x560) = 1;
            xVar7 = 1;
            *(xunknown4 *)(iVar32 + 0x57c) = *(xunknown4 *)(iVar32 + 0x20);
            **(xunknown4 **)(unaff_x20 + 0x470) = 6;
          }
        }
        else {
          if ((((uVar16 != 1) || ((*(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6fb) >> 1 & 1) != 0)) ||
              (iVar32 = *(int8 *)(unaff_x28 + 0x480), *(char *)(iVar32 + 0xb7c) != '\x01')) ||
             (cVar8 = func_0x00011d1ccd70(), cVar8 != '\0')) goto code_r0x00011cdc41e8;
          if (*(char *)(iVar32 + 0xaa0) == '\b') {
            iVar32 = *(int8 *)(unaff_x19 + 0x468);
            *(xunknown1 *)(iVar32 + 0x560) = 3;
            cVar8 = func_0x00011d1cec70();
            if ((((cVar8 == '\x01') && (*(char *)(iVar32 + 0x564) == '\x03')) && (*(int2 *)(iVar32 + 0x572) < 0)) ||
               (((cVar8 = func_0x00011d1cecc0(), cVar8 == '\x01' &&
                 (*(char *)(*(int8 *)(unaff_x19 + 0x468) + 0x564) == '\x03')) &&
                (0 < *(int2 *)(*(int8 *)(unaff_x19 + 0x468) + 0x572))))) {
              pcVar22 = *(char **)(unaff_x19 + 0x468);
              iVar11 = (int2)((uint4)*(uint2 *)(pcVar22 + 0x758) * (int4)*pcVar22);
              *(uint4 *)(pcVar22 + 0x2c) =
                   *(int4 *)(pcVar22 + 0x38) + (uint4)*(uint2 *)(pcVar22 + 0x758) * (int4)*pcVar22;
            }
            else {
              iVar11 = (int2)*(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x2c) -
                       (int2)*(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x38);
            }
            *(int2 *)(iRam000000011cdc74b0 + 0xe) = iVar11;
            xVar7 = 1;
            **(xunknown4 **)(unaff_x20 + 0x470) = 2;
          }
          else {
            iVar32 = *(int8 *)(unaff_x19 + 0x468);
            *(xunknown1 *)(iVar32 + 0x560) = 1;
            xVar7 = 1;
            *(xunknown4 *)(iVar32 + 0x57c) = *(xunknown4 *)(iVar32 + 0x2c);
          }
        }
      }
      else if (uVar16 == 3) {
        cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
        if (cVar8 == '\x01') {
          cVar1 = *(char *)(*(int8 *)(unaff_x19 + 0x468) + 0x86);
          if (cVar1 != '\0') {
            *(char *)(*(int8 *)(unaff_x19 + 0x468) + 0x86) = cVar1 + -1;
            xVar7 = 1;
            goto code_r0x00011cdc41ec;
          }
        }
        iVar32 = *(int8 *)(unaff_x19 + 0x468);
        uVar9 = *(uint1 *)(iVar32 + 5);
        if (uVar9 == 3) {
          if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0x2f32) != '\x01') goto code_r0x00011cdc4d80;
          if (cVar8 != '\x01' || *(char *)(iVar32 + 0x86) == '\0') {
            *(int2 *)(iVar32 + 6) = *(int2 *)(iVar32 + 6) + 1;
            cVar8 = func_0x00011cd899a0();
            if ((cVar8 != '\0') && ((*(uint1 *)(iVar32 + 0x6f8) & 1) == 0)) {
              func_0x00011cda1aa0(1,0);
            }
            if (((**(uint1 **)(*(int8 *)(unaff_x19 + 0x468) + 0x730) >> 2 & 1) == 0) ||
               (*(uint2 *)(*(int8 *)(unaff_x19 + 0x468) + 6) < 2)) {
code_r0x00011cdc5ff0:
              cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
              if (cVar8 != '\x01') goto code_r0x00011cdc51f8;
              if (*(int2 *)(*(int8 *)(unaff_x19 + 0x468) + 6) == 1) {
                *puRam000000011cdc74e0 = 0;
                *puRam000000011cdc74e8 = 0;
              }
code_r0x00011cdc6028:
              iVar32 = *(int8 *)(unaff_x19 + 0x468);
              if (*(int4 *)(iVar32 + 0x40) != -0x800000) {
                iVar20 = *(int4 *)(iVar32 + 0x3c) - *(int4 *)(iVar32 + 0x40);
                iVar18 = -iVar20;
                if (-1 < iVar20) {
                  iVar18 = iVar20;
                }
                if ((int4)(uint4)*(uint2 *)(iVar32 + 10) < iVar18) {
                  *(int2 *)(iVar32 + 10) = (int2)iVar18;
                }
              }
              cVar8 = (char)*(xunknown2 *)(iRam000000011cdc7498 + 0x54ee);
              iVar32 = *(int8 *)(unaff_x19 + 0x468);
              *(char *)(iVar32 + 0x86) = cVar8;
              if (1 < *(uint2 *)(iVar32 + 0x71a)) {
                *(char *)(iVar32 + 0x86) = cVar8 + (char)*(uint2 *)(iVar32 + 0x71a) + -1;
              }
code_r0x00011cdc6088:
              cVar8 = func_0x00011cda5ba0();
              if (cVar8 == '\0') {
                uVar9 = *(uint1 *)(iRam000000011cdc7498 + 0x54b8);
              }
              else {
code_r0x00011cdc6170:
                uVar9 = *(uint1 *)(iRam000000011cdc7498 + 0x54b9);
              }
              uVar16 = (uint4)uVar9;
              func_0x00011d272ca0(*piRam000000011cdc74c8 + 0x20);
              cVar8 = func_0x00011cda37c0();
              if (cVar8 == '\0') {
                uVar16 = uVar16 + 1;
                if (1 < *(uint2 *)(*(int8 *)(unaff_x19 + 0x468) + 0x71a)) goto code_r0x00011cdc60d8;
              }
              else if ((1 < *(uint2 *)(*(int8 *)(unaff_x19 + 0x468) + 0x71a)) && (uVar16 != 0)) {
code_r0x00011cdc60d8:
                uVar16 = uVar16 - 1 & 0xffff;
              }
              iVar32 = *(int8 *)(unaff_x19 + 0x468);
              if (*(int4 *)(iVar32 + 0x5cc) == 6) {
code_r0x00011cdc62e0:
                uVar19 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b7);
              }
              else {
                if ((**(uint1 **)(iVar32 + 0x7a8) >> 3 & 1) == 0) {
                  if ((*(uint1 *)(iVar32 + 0x6fb) >> 4 & 1) != 0) goto code_r0x00011cdc62e0;
                  if ((*(uint1 *)(iVar32 + 0x6fa) >> 1 & 1) == 0) goto code_r0x00011cdc6110;
                }
                else {
                  if ((*(uint1 *)(iVar32 + 0x6fa) >> 1 & 1) == 0) {
                    if (*(uint1 *)(iVar32 + 0xaf) < 2) {
                      uVar19 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b5);
                    }
                    else {
code_r0x00011cdc6110:
                      uVar19 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b4);
                    }
                    goto code_r0x00011cdc611c;
                  }
                  if ((*(uint1 *)(iVar32 + 0x6fb) >> 4 & 1) != 0) goto code_r0x00011cdc62e0;
                }
                uVar19 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54bb);
              }
code_r0x00011cdc611c:
              uStack0000000000000060 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b6);
              uVar33 = *(uint2 *)(iRam000000011cdc7498 + 0x54b0);
              uVar31 = *(uint2 *)(iRam000000011cdc7498 + 0x54b2);
              if (*(char *)((int8)piRam000000011cdc74c8 + 0xc) == '\x02') {
                if (uVar33 != 0) {
                  uVar33 = uVar33 - 1;
                }
                if (uVar31 != 0) {
                  uVar31 = uVar31 - 1;
                }
              }
            }
            else {
              if ((*pcRam000000011cdc74f0 == '\0') &&
                 ((*pcRam000000011cdc7508 == '\0' && ((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0x8d0) & 1) != 0))))
              {
                cVar8 = func_0x00011cdaf680();
                if (((cVar8 == '\0') &&
                    (((char)piRam000000011cdc74c8[0x1b] == '\0' &&
                     ((*(char *)(iRam000000011cdc7510 + 0x10b) != '\x02' ||
                      (*(uint2 *)(iRam000000011cdc7510 + 0x1b4) < 0xb4)))))) &&
                   ((*(char *)(iRam000000011cdc7510 + 0x10a) != '\x01' ||
                    (*(int4 *)(*(int8 *)(unaff_x28 + 0x480) + 0x175c) != 1)))) {
                  pcVar22 = *(char **)(unaff_x19 + 0x468);
                  iVar18 = *(int4 *)(pcVar22 + 0x38);
                  iVar20 = *(int4 *)(pcVar22 + 0x3c);
                  uVar19 = iVar18 - iVar20;
                  uVar16 = -uVar19;
                  if (-1 < (int4)uVar19) {
                    uVar16 = uVar19;
                  }
                  iVar15 = *(int4 *)((int8)piRam000000011cdc74c8 + 0x6c);
                  iVar3 = 0;
                  if (iVar15 != 0) {
                    iVar3 = (int4)(((*(int4 *)(piRam000000011cdc7518 + (uint8)(uint1)pcVar22[0x8e] * 0x1e6 + 0x1b6) +
                                    *(int4 *)((int8)piRam000000011cdc74c8 + 0x74)) - iVar15) * uVar16) / iVar15;
                  }
                  if (*(uint2 *)(pcVar22 + 10) >> 1 < uVar16) {
                    if ((**(uint1 **)(pcVar22 + 0x740) & 1) == 0) {
code_r0x00011cdc5f0c:
                      pcVar22 = *(char **)(unaff_x19 + 0x468);
                      *(int4 *)(pcVar22 + 0x72c) = iVar18;
                      xStack0000000000000090._4_4_ = 2;
                      xStack0000000000000098 = func_0x00011cd76ac0(*piRam000000011cdc74c8);
                      xStack000000000000009c = 8;
                      if (*pcVar22 == '\x01') {
                        iStack00000000000000a4 = iVar20 + iVar3;
                        iStack00000000000000a8 = *(int4 *)(pcVar22 + 0x38) + iVar3;
                      }
                      else {
                        iStack00000000000000a8 = iVar20 - iVar3;
                        iStack00000000000000a4 = *(int4 *)(pcVar22 + 0x38) - iVar3;
                      }
                      uStack00000000000000a0 = (uint4)(*pcVar22 == '\x01');
                      xStack00000000000000ac = func_0x00011cda53c0(iStack00000000000000a8 - iStack00000000000000a4);
                      piVar6 = piRam000000011cdc74c8;
                      xStack00000000000000ae = 0;
                      iVar32 = *(int8 *)(unaff_x19 + 0x468);
                      xStack00000000000000b0 = 0;
                      if (*(uint2 *)(iVar32 + 0x71a) != 0) {
                        xStack00000000000000b0 =
                             (xunknown2)
                             (((uint4)*(uint2 *)((int8)piRam000000011cdc74c8 + 0x1c) << 5) /
                             (uint4)*(uint2 *)(iVar32 + 0x71a));
                      }
                      iVar29 = *(int8 *)(unaff_x28 + 0x480);
                      xStack00000000000000b4 = func_0x00011cd76a70(*(xunknown4 *)(iVar29 + 0xcc4),2);
                      xStack00000000000000b8 = func_0x00011cd76a70(*(xunknown4 *)(iVar29 + 0xcc4),1);
                      xStack00000000000000bc = 0;
                      xStack00000000000000be = *(xunknown2 *)(iVar29 + 0x144a);
                      xStack00000000000000c0 = *(xunknown2 *)(iVar32 + 0x70e);
                      xStack00000000000000c2 = *(xunknown2 *)(iVar32 + 0x70c);
                      uStack00000000000000c4 = *(uint1 *)(iVar32 + 0x705) >> 2 & 1;
                      func_0x00011cda5510(piVar6,&xStack00000000000000c8);
                      *pcRam000000011cdc74f0 = '\x01';
                      func_0x00011cd768b0(&xStack0000000000000090);
                    }
                    else if (*pcVar22 == '\x01') {
                      if (*(int4 *)(pcVar22 + 0x28) < iVar18 + iVar3) goto code_r0x00011cdc5f0c;
                    }
                    else if ((*pcVar22 == -1) && (iVar18 - iVar3 < *(int4 *)(pcVar22 + 0x28)))
                    goto code_r0x00011cdc5f0c;
                  }
                }
                goto code_r0x00011cdc5ff0;
              }
              cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
              if (cVar8 == '\x01') goto code_r0x00011cdc6028;
code_r0x00011cdc51f8:
              if (cVar8 != '\b') {
                if (cVar8 != '\x06') goto code_r0x00011cdc6088;
                goto code_r0x00011cdc6170;
              }
              iVar32 = *(int8 *)(unaff_x19 + 0x468);
              uVar16 = (*(uint2 *)(iVar32 + 0x71a) < 2) + 3;
              if ((*(int4 *)(iVar32 + 0x5cc) == 6) || ((*(uint1 *)(iVar32 + 0x6fb) >> 4 & 1) != 0)) {
                uVar19 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b7);
              }
              else {
                uVar19 = 0xb;
              }
              uStack0000000000000060 = (uint4)*(uint1 *)(iRam000000011cdc7498 + 0x54b6);
              cVar8 = func_0x00011cda9b50();
              if ((cVar8 == '\0') && (*(char *)(*(int8 *)(unaff_x19 + 0x468) + 0x784) != '\0')) {
                uVar33 = 4;
              }
              else {
                uVar33 = *(uint2 *)(iRam000000011cdc7498 + 0x54b0);
                if ((*(char *)((int8)piRam000000011cdc74c8 + 0xc) == '\x02') && (uVar33 != 0)) {
                  uVar33 = uVar33 - 1;
                }
              }
              uVar31 = *(uint2 *)(iRam000000011cdc7498 + 0x54b2);
            }
            func_0x00011cda3180();
            func_0x00011cd9d2b0();
            if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) == '\x01') {
              *(xunknown2 *)(*(int8 *)(unaff_x19 + 0x468) + 0x1c) =
                   *(xunknown2 *)(*(int8 *)(unaff_x19 + 0x468) + 0x88);
            }
            else {
              xVar10 = func_0x00011cd89bd0();
              *(xunknown2 *)(*(int8 *)(unaff_x19 + 0x468) + 0x1c) = xVar10;
            }
            iVar32 = *(int8 *)(unaff_x19 + 0x468);
            iVar20 = *(int4 *)(iVar32 + 0x3c) - *(int4 *)(iVar32 + 0x40);
            iVar18 = -iVar20;
            if (-1 < iVar20) {
              iVar18 = iVar20;
            }
            xVar10 = 0;
            if (iVar18 != 0) {
              xVar10 = (xunknown2)((int4)((*(uint2 *)(iVar32 + 0x1c) & 0xff) << 8) / iVar18);
            }
            *(xunknown2 *)(iVar32 + 0x1c) = xVar10;
            func_0x00011cd9e110(0);
            func_0x00011cd9f940(0);
            uVar17 = func_0x00011cda02f0(0);
            if (*(int4 *)(iRam000000011cdc7528 + (int8)(int4)(uint4)*puRam000000011cdc7520 * 0x30c8) == 2) {
              func_0x00011cda3870(2,iRam000000011cdc7528 + (uint8)*puRam000000011cdc7520 * 0x30c8);
              cVar8 = func_0x00011cda5360(iRam000000011cdc7528 + (uint8)*puRam000000011cdc7520 * 0x30c8);
              *puRam000000011cdc74f8 = 1;
              if ((**(uint1 **)(iVar32 + 0x740) & 1) == 0) {
                *pcRam000000011cdc74f0 = '\0';
              }
            }
            else {
              cVar8 = '\0';
            }
            xVar7 = (xunknown1)uVar31;
            if (uVar17 == 0) {
              pcVar22 = *(char **)(unaff_x19 + 0x468);
              if (((uint1)pcVar22[0xa8] < 2) &&
                 ((pcVar22[0xaf] == '\0' ||
                  ((((*(uint2 *)(piRam000000011cdc74c8 + 1) & 0xbfff) != 1 && (*pcVar22 == -1)) &&
                   (iVar18 = func_0x00011d3709c0(), iVar18 != 4)))))) {
                pcVar22 = pcRam000000011cdc7500;
                pcVar30 = *(char **)(unaff_x19 + 0x468);
                if ((1 < (uint1)pcVar30[4]) ||
                   (iVar32 = *(int8 *)(unaff_x28 + 0x480), *(char *)(iVar32 + 0x144e) != '\0'))
                goto code_r0x00011cdc5310;
                uVar9 = 0;
                if (*puRam000000011cdc74f8 == 0) goto code_r0x00011cdc7050;
                if ((*pcRam000000011cdc7500 != '\0') ||
                   ((int4)*(char *)(iRam000000011cdc7530 + 0x14) + (int4)*pcVar30 != 0)) goto code_r0x00011cdc5508;
                **(uint1 **)(pcVar30 + 0x7d8) = **(uint1 **)(pcVar30 + 0x7d8) | 0x80;
                *pcVar22 = '\x01';
                if (*pcVar30 == '\x01') {
                  if ((uint1)pcVar30[4] < 2) {
                    uVar17 = 3;
                    goto code_r0x00011cdc6444;
                  }
                  if (*(int4 *)(iVar32 + 0xd64) != 3) goto code_r0x00011cdc6a14;
                  uVar17 = 3;
                  goto code_r0x00011cdc551c;
                }
                if ((*(int4 *)(iVar32 + 0xd64) == 3) && (*(int4 *)(pcVar30 + 0x5cc) == 0)) {
                  uVar9 = 0;
                  uVar17 = 3;
                  goto code_r0x00011cdc5340;
                }
code_r0x00011cdc6a14:
                cVar8 = *(char *)(iVar32 + 0xaa0);
code_r0x00011cdc5374:
                iVar32 = *(int8 *)(unaff_x19 + 0x468);
                *(uint1 *)(iVar32 + 0x6fa) = *(uint1 *)(iVar32 + 0x6fa) & 0xfe;
                if (uVar31 < *(uint1 *)(iVar32 + 8)) {
                  *(xunknown1 *)(iVar32 + 8) = xVar7;
                }
                iVar32 = *(int8 *)(unaff_x19 + 0x468);
                uVar9 = *(char *)(iVar32 + 0xa8) + 1;
                *(uint1 *)(iVar32 + 0xa8) = uVar9;
                if ((*(uint1 *)(*(int8 *)(iVar32 + 0x7b8) + 1) >> 6 & 1) == 0) {
                  uVar17 = ((uint2)uVar9 <= *(uint2 *)(iRam000000011cdc7498 + 0x5494)) + 2;
                }
                else {
                  uVar17 = 3;
                }
                pcVar22 = *(char **)(unaff_x19 + 0x468);
                if (*pcVar22 == '\x01') {
                  if (((uint1)pcVar22[0x6fa] >> 2 & 1) != 0) {
                    pcVar22[0x6f9] = pcVar22[0x6f9] | 0x40;
                  }
                }
                else if ((*pcVar22 == -1) && (((uint1)pcVar22[0x6fa] >> 3 & 1) != 0)) {
                  pcVar22[0x6f9] = pcVar22[0x6f9] | 0x80;
                }
code_r0x00011cdc53f8:
                if (uVar17 != 1) {
                  if ((int4)uVar17 < 2) {
                    if (uVar17 == 0) goto code_r0x00011cdc4d80;
                  }
                  else {
                    if (uVar17 == 2) goto code_r0x00011cdc5530;
                    if (uVar17 == 3) goto code_r0x00011cdc5414;
                  }
                  goto code_r0x00011cdc41e8;
                }
                goto code_r0x00011cdc5600;
              }
code_r0x00011cdc5310:
              uVar9 = 0;
code_r0x00011cdc5314:
              if (*puRam000000011cdc74f8 != 0) {
                iVar32 = *(int8 *)(unaff_x28 + 0x480);
                if ((*(int4 *)(iVar32 + 0xd64) != 3) ||
                   (uVar17 = 0, *(int4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x5cc) != 0)) {
code_r0x00011cdc7050:
                  cVar8 = *(char *)(iVar32 + 0xaa0);
                  goto code_r0x00011cdc6670;
                }
code_r0x00011cdc5340:
                if ((((*(uint1 *)(*(int8 *)(*(int8 *)(unaff_x19 + 0x468) + 0x7b8) + 1) >> 1 & 1) != 0) &&
                    (func_0x00011cea99b0((int8)&xStack0000000000000088 + 6,(int8)&xStack0000000000000088 + 7),
                    cVar8 != '\0')) &&
                   ((xStack0000000000000088._6_1_ == '\0' ||
                    (*(int2 *)(pcRam000000011cdc7468 + 0x718) < *(int2 *)(iRam000000011cdc7498 + 0x5486))))) {
                  *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x705) =
                       *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x705) | 8;
                  uVar17 = 2;
                }
                goto code_r0x00011cdc5350;
              }
              cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
code_r0x00011cdc6670:
              if ((*(uint2 *)(*(int8 *)(unaff_x28 + 0x480) + 0xde0) & 0x202) != 0 || cVar8 == '\a')
              goto code_r0x00011cdc6688;
              if ((((cVar8 != '\b') || (cVar8 = func_0x00011cda9b50(), cVar8 != '\0')) ||
                  (*(char *)(*(int8 *)(unaff_x19 + 0x468) + 0x784) == '\0')) &&
                 (cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0), cVar8 != '\x02')) {
                if (cVar8 == '\b') {
                  cVar8 = func_0x00011cda9b20();
                  if ((cVar8 == '\0') ||
                     (((**(char **)(unaff_x19 + 0x468) != -1 || (uVar13 = func_0x00011d1cc620(), 1 < uVar13)) &&
                      ((**(char **)(unaff_x19 + 0x468) != '\x01' || (uVar13 = func_0x00011d1cc620(), uVar13 < 0x1d))))
                     )) {
                    uVar17 = uVar16 + uStack0000000000000060;
                  }
                  else {
                    uVar17 = uVar16 + uStack0000000000000060;
                    if (1 < uVar16) {
                      uVar17 = uVar16 - 1;
                    }
                  }
                  uVar17 = uVar17 & 0xffff;
                  uVar2 = *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 4);
                  if (1 < uVar2) {
                    if (uVar2 == 3) goto code_r0x00011cdc68b0;
                    goto code_r0x00011cdc6688;
                  }
code_r0x00011cdc6aa0:
                  iVar32 = *(int8 *)(unaff_x19 + 0x468);
                  if (((*(uint1 *)(iVar32 + 0x6fa) & (uVar2 ^ 0xff) & 1) == 0) || (*(uint1 *)(iVar32 + 8) != uVar31))
                  {
code_r0x00011cdc6ab0:
                    cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
                    if ((uVar16 <= uVar17) || (cVar8 == '\x01')) goto code_r0x00011cdc70e8;
code_r0x00011cdc6ac8:
                    if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xb7e) == '\0') {
                      pcVar22 = *(char **)(unaff_x19 + 0x468);
                      if (pcVar22[4] == '\x01') {
                        if (cVar8 == '\b') {
                          *piRam000000011cdc7548 = *(int4 *)(pcVar22 + 0x80) + *(int4 *)(pcVar22 + 0x38);
                        }
                        else {
                          *piRam000000011cdc7548 =
                               *(int4 *)(pcVar22 + 0x38) + (int4)*pcVar22 * (uint4)*(uint2 *)(pcVar22 + 10);
                        }
                      }
code_r0x00011cdc6b08:
                      iVar32 = *(int8 *)(unaff_x19 + 0x468);
                      *(xunknown1 *)(iVar32 + 4) = 2;
                      **(uint1 **)(iVar32 + 2000) = **(uint1 **)(iVar32 + 2000) | 0x20;
                      func_0x00011cd8b880(3);
                      func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cdc74c8 + 10) - 1);
                      *(xunknown1 *)(iVar32 + 0x560) = 2;
                    }
                    goto code_r0x00011cdc6688;
                  }
                  if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) != '\b') {
                    uVar13 = *(uint2 *)(iVar32 + 10);
                    iVar20 = *(int4 *)(iVar32 + 0x3c) - *(int4 *)(iVar32 + 0x38);
                    iVar18 = -iVar20;
                    if (-1 < iVar20) {
                      iVar18 = iVar20;
                    }
                    uVar21 = func_0x00011cd89bd0();
                    if ((int4)(((uint4)*(uint2 *)(iRam000000011cdc7498 + 0x54d0) * (uVar21 & 0xffff)) / 10 +
                              (uint4)uVar13) < iVar18) {
                      *piRam000000011cdc7548 = *(int4 *)(pcRam000000011cdc7468 + 0x38);
                    }
                    goto code_r0x00011cdc6ab0;
                  }
                  if ((uint4)*(uint2 *)(iVar32 + 6) <= *puRam000000011cdc74e8 + 2) {
                    *piRam000000011cdc7548 = *(int4 *)(iVar32 + 0x38);
                  }
                  cVar8 = '\b';
                  if (uVar17 < uVar16) goto code_r0x00011cdc6ac8;
code_r0x00011cdc70e8:
                  if ((*(char *)(*(int8 *)(unaff_x19 + 0x468) + 4) == '\x01') &&
                     ((uVar9 != 0 || 2 < *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0xaf) || (uVar17 < uVar16 + 1)))) {
                    cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
                    if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xb7e) == '\0') {
                      pcVar22 = *(char **)(unaff_x19 + 0x468);
                      *puRam000000011cdc74e8 = *(uint2 *)(pcVar22 + 6);
                      if (cVar8 == '\b') {
                        iVar18 = *(int4 *)(pcVar22 + 0x80);
                      }
                      else {
                        iVar18 = (int4)*pcVar22 * (uint4)*(uint2 *)(pcVar22 + 10);
                      }
                      iVar32 = *(int8 *)(unaff_x19 + 0x468);
                      *piRam000000011cdc7548 = *(int4 *)(pcVar22 + 0x38) + iVar18;
                      **(uint1 **)(iVar32 + 2000) = **(uint1 **)(iVar32 + 2000) | 0x80;
                      *(xunknown1 *)(iVar32 + 4) = 0;
                      *(xunknown1 *)(iVar32 + 8) = xVar7;
                      func_0x00011cd8b880(0);
                      func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cdc74c8 + 10) - 1);
                      *(xunknown1 *)(iVar32 + 0x560) = 2;
                    }
                    goto code_r0x00011cdc6688;
                  }
                  iVar32 = *(int8 *)(unaff_x19 + 0x468);
                  cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
                  if (((int4)(((uint4)*(uint2 *)(iVar32 + 6) - (uint4)*puRam000000011cdc74e0) -
                             (uint4)*puRam000000011cdc74e8) < (int4)uVar19 || uVar17 <= uStack0000000000000060) ||
                     (*(uint4 *)(iVar32 + 0x10) <= *(uint4 *)(iVar32 + 0xc))) goto code_r0x00011cdc6688;
                  if (cVar8 != '\b') {
                    if (uVar9 != 0) goto code_r0x00011cdc6698;
code_r0x00011cdc7150:
                    if ((char)piRam000000011cdc74c8[0x1b] == '\0') {
                      pcVar22 = *(char **)(unaff_x19 + 0x468);
                      if (((uint1)pcVar22[0x6fa] >> 1 & 1) == 0) {
code_r0x00011cdc71b4:
                        if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xb7e) == '\0') {
                          *puRam000000011cdc74e8 = *(uint2 *)(iVar32 + 6);
                          *puRam000000011cdc74e0 = 0;
                          iVar32 = *(int8 *)(unaff_x19 + 0x468);
                          uVar9 = *(uint1 *)(iVar32 + 8);
                          uVar13 = (uint2)uVar9;
                          if ((*(uint1 *)(iVar32 + 0xaf) < 3) && ((int2)piRam000000011cdc74c8[1] != 9)) {
                            if ((cVar8 == '\b') && (uVar31 <= uVar13)) {
code_r0x00011cdc7298:
                              *(uint1 *)(iVar32 + 8) = uVar9 + 1;
                            }
                            else {
                              if (((**(uint1 **)(*(int8 *)(unaff_x19 + 0x468) + 0x7a8) >> 4 & 1) == 0) ||
                                 (((uint2)(uVar13 + 1) == uVar31 && (cVar8 = func_0x00011cda7750(0), cVar8 == '\0'))))
                              {
                                iVar32 = *(int8 *)(unaff_x19 + 0x468);
                                uVar9 = *(uint1 *)(iVar32 + 8);
                                goto code_r0x00011cdc7298;
                              }
                              *(char *)(*(int8 *)(unaff_x19 + 0x468) + 8) =
                                   *(char *)(*(int8 *)(unaff_x19 + 0x468) + 8) + '\x02';
                            }
                            if (uVar33 < *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 8)) {
                              *(char *)(*(int8 *)(unaff_x19 + 0x468) + 8) = (char)uVar33;
                            }
                          }
                          else if (uVar13 < uVar31) {
                            *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 8) = uVar9 + 1;
                          }
                          iVar32 = *(int8 *)(unaff_x19 + 0x468);
                          if (uVar31 < *(uint1 *)(iVar32 + 8)) {
                            *(uint1 *)(iVar32 + 0x6fa) = *(uint1 *)(iVar32 + 0x6fa) | 1;
                            *(xunknown1 *)(iVar32 + 4) = 1;
                            **(uint1 **)(iVar32 + 2000) = **(uint1 **)(iVar32 + 2000) | 0x10;
                          }
                          func_0x00011cd8b880(0);
                          goto code_r0x00011cdc6950;
                        }
                      }
                      else {
                        cVar1 = *pcVar22;
                        iVar20 = *(int4 *)(pcVar22 + 0x2c) + (uint4)*(uint2 *)(pcVar22 + 10) * (int4)cVar1 * uVar19;
                        iVar18 = *(int4 *)(pcVar22 + 0x20);
                        if (*(int4 *)(pcVar22 + 0x20) < iVar20) {
                          iVar18 = iVar20;
                        }
                        iVar20 = *(int4 *)(pcVar22 + 0x24);
                        if (iVar18 < *(int4 *)(pcVar22 + 0x24)) {
                          iVar20 = iVar18;
                        }
                        if (cVar1 == 1) {
                          if (iVar20 <= *(int4 *)(pcVar22 + 0x38)) goto code_r0x00011cdc71b4;
                        }
                        else if ((cVar1 == -1) && (*(int4 *)(pcVar22 + 0x38) <= iVar20)) goto code_r0x00011cdc71b4;
                      }
                    }
                    goto code_r0x00011cdc6688;
                  }
                  if ((*(uint1 *)(iVar32 + 8) < uVar33) && (uVar9 == 0)) goto code_r0x00011cdc7150;
                }
                else {
                  iVar32 = *(int8 *)(unaff_x19 + 0x468);
                  iVar20 = *(int4 *)(iVar32 + 0x30) - *(int4 *)(iVar32 + 0x3c);
                  iVar18 = -iVar20;
                  if (-1 < iVar20) {
                    iVar18 = iVar20;
                  }
                  uVar17 = 0;
                  if (*(uint2 *)(iVar32 + 10) != 0) {
                    uVar17 = iVar18 / (int4)(uint4)*(uint2 *)(iVar32 + 10);
                  }
                  uVar17 = uVar17 & 0xffff;
                  uVar2 = *(uint1 *)(iVar32 + 4);
                  if (uVar2 < 2) goto code_r0x00011cdc6aa0;
                  if (uVar2 != 3) goto code_r0x00011cdc6698;
code_r0x00011cdc68b0:
                  uVar33 = *puRam000000011cdc74e0;
                  *puRam000000011cdc74e0 = uVar33 + 1;
                  if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xb7e) != '\0') goto code_r0x00011cdc6688;
                  if (uVar17 < uVar16) goto code_r0x00011cdc6b08;
                  if (uVar17 <= *(uint1 *)(iRam000000011cdc7498 + 0x54ba) || (uint2)(uVar33 + 1) < 2)
                  goto code_r0x00011cdc6688;
                  iVar32 = *(int8 *)(unaff_x19 + 0x468);
                  **(uint1 **)(iVar32 + 2000) = **(uint1 **)(iVar32 + 2000) | 0x40;
                  *(xunknown1 *)(iVar32 + 4) = 0;
                  if (uVar31 < *(uint1 *)(iVar32 + 8)) {
                    *(xunknown1 *)(iVar32 + 8) = xVar7;
                  }
                  if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) == '\b') {
                    *puRam000000011cdc74e8 = *(uint2 *)(*(int8 *)(unaff_x19 + 0x468) + 6);
                  }
                  func_0x00011cd8b880(0);
code_r0x00011cdc6950:
                  func_0x00011cd8a980(0,*(uint1 *)((int8)piRam000000011cdc74c8 + 10) - 1);
                  *(xunknown1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x560) = 2;
code_r0x00011cdc6688:
                  if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) != '\b') goto code_r0x00011cdc6698;
                }
                pcVar22 = *(char **)(unaff_x19 + 0x468);
                if (pcVar22[0x784] == '\0') {
                  pcVar22[0x560] = '\x03';
                  *(int2 *)(iRam000000011cdc74b0 + 0xe) = (int2)*pcVar22 * *(int2 *)(pcVar22 + 10);
                  pcVar22[5] = '\x05';
                }
              }
code_r0x00011cdc6698:
              cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
              goto code_r0x00011cdc4d80;
            }
            if ((((uVar17 & 0xfffffffd) == 1) && (**(char **)(unaff_x19 + 0x468) == '\x01')) &&
               ((uint1)(*(char **)(unaff_x19 + 0x468))[4] < 2)) {
code_r0x00011cdc6444:
              if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0x144e) != '\0') goto code_r0x00011cdc6278;
              uVar2 = *puRam000000011cdc74f8;
              uVar9 = 0;
              if (uVar2 != 0) {
                if ((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0x8d0) >> 3 & 1) == 0) {
                  iVar18 = func_0x00011d3709c0();
                  if (iVar18 == 4) goto code_r0x00011cdc6278;
                  uVar13 = *(uint2 *)(piRam000000011cdc74c8 + 1);
                  cVar1 = *(char *)(iRam000000011cdc7510 + 0xb0);
                  piVar23 = piRam000000011cdc7540;
                  for (uVar21 = 0; uVar21 < *(uint1 *)((int8)piRam000000011cdc74c8 + 10); uVar21 = uVar21 + 1) {
                    if ((*piVar23 != -1) && (*(int4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x3c) < *(int4 *)(piVar23 + 2)))
                    {
                      if (uVar13 == 6) {
code_r0x00011cdc6ea4:
                        if (uVar21 < 3) {
                          uVar9 = uVar2;
                        }
                      }
                      else if (uVar13 < 7) {
                        if (uVar13 == 0) goto code_r0x00011cdc6ea4;
                        if ((uVar13 == 1) && (*(int2 *)(iRam000000011cdc7538 + 4) != -1)) {
                          if (*(int2 *)(iRam000000011cdc7538 + 4) == 0) {
                            uVar27 = (*(uint1 *)(iRam000000011cdc7538 + 0x122) ^ 1) & uVar21 < 9;
                            if (uVar27 != 0) {
                              uVar9 = uVar27;
                            }
                          }
                          else {
                            bVar28 = 1 < *(uint1 *)((int8)piRam000000011cdc74c8 + 0xb);
                            if (cVar1 != '\x13') {
                              bVar28 = cVar1 != '\x14' || 5 < *(uint1 *)((int8)piRam000000011cdc74c8 + 0xb);
                            }
                            if (*(uint1 *)(iRam000000011cdc7538 + 0x122) == 0) {
                              uVar27 = 0;
                              uVar26 = 0;
                              do {
                                if (((uVar21 == (uint4)uVar26) &&
                                    ((*(uint8 *)(iRam000000011cdc7538 + 8) >> (uVar26 & 0x3f) & 1) != 0)) &&
                                   (*(uint1 *)(iRam000000011cdc7460 +
                                               (uint8)*(uint1 *)(iRam000000011cdc7538 + 2) * 0x31 + uVar26) <= bVar28)
                                   ) {
                                  uVar27 = uVar2;
                                }
                                uVar26 = uVar26 + 1;
                              } while (uVar26 != 0x31);
                              if (uVar27 != 0) {
                                uVar9 = uVar27;
                              }
                            }
                          }
                        }
                      }
                      else if ((uVar13 == 0x4000) || (uVar13 == 0x4006)) {
                        if (cVar1 == '\x06' && uVar21 < 8) {
                          uVar9 = 1;
                        }
                        else if (uVar21 < 2) {
                          uVar9 = uVar2;
                        }
                      }
                    }
                    piVar23 = piVar23 + 0x1e6;
                  }
                  if (uVar9 == 0) goto code_r0x00011cdc6278;
                  goto code_r0x00011cdc5314;
                }
                goto code_r0x00011cdc5508;
              }
            }
            else {
code_r0x00011cdc6278:
              uVar9 = 0;
              if (*puRam000000011cdc74f8 != 0) {
code_r0x00011cdc5508:
                uVar9 = 0;
                if (*(int4 *)(*(int8 *)(unaff_x28 + 0x480) + 0xd64) == 3) {
code_r0x00011cdc551c:
                  uVar9 = 0;
                  if (*(int4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x5cc) == 0) goto code_r0x00011cdc5340;
                }
              }
            }
code_r0x00011cdc5350:
            cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
            if (uVar17 == 2 && cVar8 == '\b') {
              iVar32 = *(int8 *)(unaff_x19 + 0x468);
              if (((uint2)*(uint1 *)(iVar32 + 0xa8) < *(uint2 *)(iRam000000011cdc7498 + 0x5494)) &&
                 (*(int4 *)(iVar32 + 0x780) - 1U < 2)) {
                *(char *)(iVar32 + 0xa8) = (char)*(uint2 *)(iRam000000011cdc7498 + 0x5494) + -1;
                cVar8 = '\b';
                goto code_r0x00011cdc5374;
              }
code_r0x00011cdc5530:
              iVar32 = *(int8 *)(unaff_x19 + 0x468);
              if ((((*(int4 *)(iVar32 + 0x5cc) == 0) && (*pcRam000000011cdc7508 == '\0')) &&
                  (iVar29 = *(int8 *)(unaff_x28 + 0x480), -1 < *(char *)(iVar29 + 0xde1))) &&
                 (((cVar8 = func_0x00011cda7750(0), cVar8 == '\0' && (1 < *(int4 *)(iVar29 + 0xd64) - 5U)) &&
                  (cVar8 = func_0x00011d272110(xRam000000011cdc7558), cVar8 == '\0')))) {
                if ((((*(uint1 *)(iVar29 + 0xddc) >> 4 & 1) == 0) &&
                    (((**(uint1 **)(iVar32 + 0x7b0) >> 5 & 1) != 0 || ((*(uint1 *)(iVar32 + 0x6f9) >> 4 & 1) == 0))))
                   || (iVar32 = *(int8 *)(unaff_x19 + 0x468), (**(uint1 **)(iVar32 + 0x7a0) >> 5 & 1) != 0)) {
                  if ((*(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x705) >> 3 & 1) == 0) {
                    if (1 < *(uint4 *)(*(int8 *)(unaff_x28 + 0x480) + 0xd64)) goto code_r0x00011cdc6c7c;
                    goto code_r0x00011cdc6c88;
                  }
code_r0x00011cdc6210:
                  iVar32 = *(int8 *)(unaff_x19 + 0x468);
                  *(xunknown4 *)(iVar32 + 0x5cc) = 7;
                  if ((**(uint1 **)(iVar32 + 0x7a0) >> 4 & 1) == 0) goto code_r0x00011cdc6ca0;
code_r0x00011cdc6228:
                  xVar7 = 1;
                  **(xunknown4 **)(unaff_x20 + 0x470) = 0;
                  *piRam000000011cdc7478 = 0;
                  func_0x00011cd4e4c0(3,xRam000000011cdc7488);
                }
                else {
                  if (*(uint4 *)(*(int8 *)(unaff_x28 + 0x480) + 0xd64) < 2) {
                    if ((*(uint1 *)(iVar32 + 0x6f8) >> 4 & 1) == 0) {
                      func_0x00011cd8d800();
                      func_0x00011cda1aa0(1,0);
                      if ((*(uint1 *)(iVar32 + 0x6f8) >> 4 & 1) != 0) {
                        *(uint1 *)(*(int8 *)(iVar32 + 2000) + 1) = *(uint1 *)(*(int8 *)(iVar32 + 2000) + 1) | 2;
                        goto code_r0x00011cdc6cfc;
                      }
                    }
                    else {
code_r0x00011cdc6cfc:
                      if ((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xddc) >> 4 & 1) != 0) {
                        *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x5cc) = 2;
                        goto code_r0x00011cdc6d14;
                      }
                    }
                    if (1 < (*(uint2 *)(piRam000000011cdc74c8 + 1) & 0xffff0fff) - 7) {
                      *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x5cc) = 3;
                      func_0x00011cda88c0();
                    }
code_r0x00011cdc6c88:
                    if (*(int4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x5cc) == 0) goto code_r0x00011cdc5558;
                    if ((**(uint1 **)(*(int8 *)(unaff_x19 + 0x468) + 0x7a0) >> 4 & 1) == 0) goto code_r0x00011cdc6ca0;
code_r0x00011cdc6ca4:
                    iVar18 = *(int4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x5cc);
                    if (iVar18 == 7) goto code_r0x00011cdc6228;
                  }
                  else {
                    if ((*(uint1 *)(iVar32 + 0x705) >> 3 & 1) != 0) goto code_r0x00011cdc6210;
code_r0x00011cdc6c7c:
                    cVar8 = func_0x00011d370a00();
                    if (cVar8 != '\0') goto code_r0x00011cdc6c88;
                    iVar18 = -0x800000;
                    iVar11 = 0;
                    uVar19 = 0;
                    uVar16 = 0;
                    for (piVar23 = piRam000000011cdc7560;
                        piRam000000011cdc7560 + (uint8)*(uint1 *)((int8)piRam000000011cdc74c8 + 10) * 0x1e6 != piVar23
                        ; piVar23 = piVar23 + 0x1e6) {
                      if (*piVar23 == 1) {
                        uVar16 = uVar16 + 1 & 0xffff;
                      }
                      if (piVar23[100] == 1) {
                        uVar19 = uVar19 + 1 & 0xffff;
                      }
                      if (piVar23[200] == 1) {
                        iVar11 = iVar11 + 1;
                        if (iVar18 < *(int4 *)(piVar23 + 0xe8)) {
                          iVar18 = *(int4 *)(piVar23 + 0xe8);
                        }
                      }
                    }
                    iVar32 = *(int8 *)(unaff_x19 + 0x468);
                    if (uVar16 + uVar19 == 0 && iVar11 != 0) {
                      *(xunknown4 *)(iVar32 + 0x5cc) = 6;
                      *(int4 *)(iVar32 + 0x5d4) = iVar18;
                    }
                    else {
                      *(xunknown4 *)(iVar32 + 0x5cc) = 5;
                    }
code_r0x00011cdc6d14:
                    if ((**(uint1 **)(*(int8 *)(unaff_x19 + 0x468) + 0x7a0) >> 4 & 1) == 0) {
code_r0x00011cdc6ca0:
                      func_0x00011cdc3d40();
                      goto code_r0x00011cdc6ca4;
                    }
                    iVar18 = *(int4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x5cc);
                  }
                  if (iVar18 - 5U < 2) {
                    xVar7 = 1;
                    **(xunknown4 **)(unaff_x20 + 0x470) = 7;
                    *(xunknown1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x560) = 6;
                    iVar18 = func_0x00011cd4e4c0(2,xRam000000011cdc7488);
                    *piRam000000011cdc7490 = iVar18;
                  }
                  else {
                    xVar7 = 1;
                    **(xunknown4 **)(unaff_x20 + 0x470) = 0;
                    *piRam000000011cdc7478 = 0;
                    func_0x00011cd4e4c0(1,xRam000000011cdc7488);
                  }
                }
              }
              else {
code_r0x00011cdc5558:
                iVar32 = *(int8 *)(unaff_x19 + 0x468);
                **(uint1 **)(iVar32 + 0x7c8) = **(uint1 **)(iVar32 + 0x7c8) | 4;
                iVar29 = *(int8 *)(unaff_x28 + 0x480);
                *(xunknown4 *)(iVar32 + 0x544) = *(xunknown4 *)(iVar32 + 0x538);
                *(xunknown4 *)(iVar32 + 0x94) = *(xunknown4 *)(iVar32 + 0x554);
                *(uint1 *)(iVar29 + 0xddc) = *(uint1 *)(iVar29 + 0xddc) | 1;
                *(uint1 *)(iVar32 + 0x6f9) = *(uint1 *)(iVar32 + 0x6f9) | 8;
                if ((**(uint1 **)(iVar32 + 0x7a0) >> 4 & 1) == 0) {
                  func_0x00011cdc3d40();
                }
                iVar32 = *(int8 *)(unaff_x19 + 0x468);
                if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) == '\b') {
                  *(xunknown1 *)(iVar32 + 0x560) = 6;
                }
                else if (*(int4 *)(iVar32 + 0x554) == -0x800000) {
                  *(xunknown1 *)(iVar32 + 0x560) = 5;
                  *(xunknown4 *)(iVar32 + 0x594) = *(xunknown4 *)(iVar32 + 0x550);
                }
                else {
                  *(xunknown1 *)(iVar32 + 0x560) = 1;
                  *(xunknown4 *)(iVar32 + 0x57c) = *(xunknown4 *)(iVar32 + 0x94);
                }
                *(xunknown1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xa78) = 1;
code_r0x00011cdc55e4:
                xVar7 = 1;
                **(xunknown4 **)(unaff_x20 + 0x470) = 4;
              }
            }
            else {
              if (uVar17 != 1) {
                if (uVar17 == 3) goto code_r0x00011cdc5374;
                if (uVar17 == 0) goto code_r0x00011cdc6670;
                goto code_r0x00011cdc53f8;
              }
              pcVar22 = *(char **)(unaff_x19 + 0x468);
              if ((pcVar22[0x6fa] & 1U) == 0) goto code_r0x00011cdc660c;
              pcVar22[0x6fa] = pcVar22[0x6fa] & 0xfe;
              if (cVar8 == '\x01') goto code_r0x00011cdc5600;
              if (pcVar22[4] == '\x01') {
code_r0x00011cdc6a34:
                iVar32 = *(int8 *)(unaff_x19 + 0x468);
                *(uint1 *)(iVar32 + 0x6fa) = *(uint1 *)(iVar32 + 0x6fa) | 2;
                uVar9 = *(uint1 *)(iVar32 + 0x8a);
                if ((char)piRam000000011cdc7518[(uint8)uVar9 * 0x1e6 + 8] == '\x04') {
                  *(uint1 *)(iVar32 + 0x6fb) = *(uint1 *)(iVar32 + 0x6fb) | 0x10;
                }
                iVar32 = *(int8 *)(unaff_x19 + 0x468);
                *(xunknown1 *)(iVar32 + 8) = xVar7;
                *(uint1 *)(iVar32 + 0x8b) = uVar9;
                *(char *)(iVar32 + 0xa8) = *(char *)(iVar32 + 0xa8) + '\x01';
code_r0x00011cdc5414:
                pcVar30 = *(char **)(unaff_x19 + 0x468);
                **(uint1 **)(pcVar30 + 0x7c8) = **(uint1 **)(pcVar30 + 0x7c8) | 2;
                func_0x00011cd9cb70();
                func_0x00011cda6e90(0);
                piVar6 = piRam000000011cdc74c8;
                func_0x00011cd89c10(0,*(uint1 *)((int8)piRam000000011cdc74c8 + 10) - 1);
                func_0x00011cd8a980(0,*(uint1 *)((int8)piVar6 + 10) - 1);
                cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
                *(int4 *)(pcVar30 + 0x57c) = *(int4 *)(pcVar30 + 0x2c);
                pcVar22 = pcRam000000011cdc7550;
                if (cVar8 == '\b') {
                  if (*(int4 *)(pcVar30 + 0x780) - 1U < 2) {
                    pcVar30[0x560] = '\x03';
                    *(uint4 *)(pcVar30 + 0x75c) =
                         *(int4 *)(pcVar30 + 0x2c) - (int4)*pcVar30 * (uint4)*(uint2 *)(pcVar30 + 0x758);
                    xVar14 = func_0x00011cd8b6d0();
                    *(xunknown4 *)(pcVar30 + 0x75c) = xVar14;
                    *(int2 *)(iRam000000011cdc74b0 + 0xe) = (int2)xVar14 - (int2)*(xunknown4 *)(pcVar30 + 0x38);
code_r0x00011cdc5d48:
                    xVar7 = 1;
                    **(xunknown4 **)(unaff_x20 + 0x470) = 2;
                  }
                  else if (*pcRam000000011cdc7550 == '\0') {
                    pcVar30[0x560] = '\x06';
                    xVar7 = 1;
                    **(xunknown4 **)(unaff_x20 + 0x470) = 1;
                  }
                  else {
                    pcVar30[0x560] = '\x06';
                    pxVar24 = *(xunknown4 **)(unaff_x20 + 0x470);
                    xVar7 = 1;
                    *pcVar22 = '\0';
                    *pxVar24 = 1;
                  }
                }
                else if (cVar8 == '\x01') {
                  pcVar30[0x560] = '\a';
                  *(int2 *)(pcVar30 + 0x84) = -((int2)*pcVar30 * *(int2 *)(pcVar30 + 0x14));
                  **(xunknown4 **)(unaff_x20 + 0x470) = 2;
                  xVar7 = 1;
                }
                else {
                  if (cVar8 != '\x02' && cVar8 != '\a') {
                    if (((((uint1)pcVar30[0x6f8] >> 6 & 1) != 0) && (*(int4 *)(pcVar30 + 0x5cc) == 3)) &&
                       (pcVar30[0x6fb] = pcVar30[0x6fb] | 8, (**(uint1 **)(pcVar30 + 0x7a0) >> 4 & 1) == 0)) {
                      func_0x00011cdc3d40();
                    }
                    *(xunknown1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x560) = 1;
                    goto code_r0x00011cdc5d48;
                  }
                  pcVar30[0x560] = '\x02';
                  xVar7 = 1;
                  **(xunknown4 **)(unaff_x20 + 0x470) = 3;
                }
              }
              else {
                if (*pcVar22 == '\x01') {
                  if (*(int4 *)(pcVar22 + 0x90) <= *piRam000000011cdc7548) goto code_r0x00011cdc6a34;
                }
                else if ((*pcVar22 == -1) && (*piRam000000011cdc7548 <= *(int4 *)(pcVar22 + 0x90)))
                goto code_r0x00011cdc6a34;
code_r0x00011cdc660c:
                if ((cVar8 == '\b') && (iVar32 = *(int8 *)(unaff_x19 + 0x468), *(char *)(iVar32 + 0x784) != '\0')) {
                  cVar8 = func_0x00011cda9b80();
                  *(char *)(iVar32 + 0x784) = cVar8;
                  if (cVar8 == '\0') {
                    *pcRam000000011cdc7550 = '\x01';
                    *(uint1 *)(iVar32 + 0x6fa) = *(uint1 *)(iVar32 + 0x6fa) & 0xfe;
                    *(char *)(iVar32 + 0xa8) = *(char *)(iVar32 + 0xa8) + '\x01';
                    *(xunknown1 *)(iVar32 + 8) = xVar7;
                    goto code_r0x00011cdc5414;
                  }
                }
code_r0x00011cdc5600:
                iVar32 = iRam000000011cdc74d8;
                iVar29 = *(int8 *)(unaff_x19 + 0x468);
                uVar9 = *(uint1 *)(iVar29 + 0x8a);
                *(uint1 *)(iRam000000011cdc74d8 + 0xfe2) = uVar9;
                *(xunknown1 *)(iVar32 + 0xfe3) = 0;
                *(char *)(iVar32 + 0xfe4) = (char)piRam000000011cdc7518[(uint8)uVar9 * 0x1e6 + 8];
                *(xunknown1 *)(iVar32 + 0xfe5) = 0;
                xVar10 = *(xunknown2 *)(iVar29 + 0x90);
                xVar7 = (xunknown1)xVar10;
                *(xunknown1 *)(iVar32 + 0xfe0) = xVar7;
                xVar4 = (xunknown1)((uint2)xVar10 >> 8);
                *(xunknown1 *)(iVar32 + 0xfe1) = xVar4;
                *(xunknown1 *)(iVar32 + 0x1088) = xVar7;
                *(xunknown1 *)(iVar32 + 0x1089) = xVar4;
                *(xunknown4 *)(iVar29 + 0x544) = *(xunknown4 *)(iVar29 + 0x538);
                if (*(int4 *)(iVar29 + 0x6f0) == 1) {
                  xVar10 = func_0x00011d1e6760();
                  *(xunknown2 *)(iVar29 + 0x708) = xVar10;
                }
                piVar23 = piRam000000011cdc7518;
                iVar32 = iRam000000011cdc74d8;
                if ((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xde1) >> 1 & 1) != 0) {
                  xVar14 = *(xunknown4 *)(piRam000000011cdc7518 + 0x42);
                  *(char *)(iRam000000011cdc74d8 + 0x10f6) = (char)xVar14;
                  *(char *)(iVar32 + 0x10f7) = (char)((uint4)xVar14 >> 8);
                  xVar14 = *(xunknown4 *)(piVar23 + 0x228);
                  *(char *)(iVar32 + 0x10f8) = (char)xVar14;
                  *(char *)(iVar32 + 0x10f9) = (char)((uint4)xVar14 >> 8);
                  xVar14 = *(xunknown4 *)(piVar23 + 0x40e);
                  *(char *)(iVar32 + 0x10fa) = (char)xVar14;
                  *(char *)(iVar32 + 0x10fb) = (char)((uint4)xVar14 >> 8);
                  xVar14 = *(xunknown4 *)(piVar23 + 0x5f4);
                  *(char *)(iVar32 + 0x10fc) = (char)xVar14;
                  *(char *)(iVar32 + 0x10fd) = (char)((uint4)xVar14 >> 8);
                  xVar14 = *(xunknown4 *)(piVar23 + 0x7da);
                  *(char *)(iVar32 + 0x10fe) = (char)xVar14;
                  *(char *)(iVar32 + 0x10ff) = (char)((uint4)xVar14 >> 8);
                }
                piVar6 = piRam000000011cdc74c8;
                if ((char)piRam000000011cdc74c8[0x1b] == '\0') {
                  *(xunknown2 *)(*(int8 *)(unaff_x28 + 0x480) + 0x8ca) = 0;
                  *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x94) =
                       *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x90);
                  uVar33 = *(uint2 *)(piVar6 + 1);
                  if (((uVar33 & 0xbfff) == 1 || (uVar33 == 7 || uVar33 == 8)) || ((int2)uVar33 < 0)) {
                    func_0x00011cda1720();
                  }
                  iVar32 = *(int8 *)(unaff_x19 + 0x468);
                  xVar14 = func_0x00011cd9c7c0(*(xunknown4 *)(iVar32 + 0x94));
                  *(xunknown4 *)(iVar32 + 0x94) = xVar14;
                }
                else {
                  func_0x00011cdc2260();
                  uVar16 = func_0x00011cd89bd0();
                  iVar32 = *(int8 *)(unaff_x28 + 0x480);
                  uVar19 = func_0x00011cd8cac0(*(xunknown2 *)(*(int8 *)(iVar32 + 0x3070) + 0x16));
                  uVar17 = func_0x00011cd8cac0(*(xunknown2 *)(iVar32 + 0x144a));
                  xVar10 = 0;
                  if ((uVar17 & 0xffff) != 0) {
                    xVar10 = (xunknown2)(((uVar16 & 0xffff) * (uVar19 & 0xffff)) / (uVar17 & 0xffff));
                  }
                  *(xunknown2 *)(iVar32 + 0x8ca) = xVar10;
                  *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x94) =
                       *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x90);
                }
                if ((**(uint1 **)(*(int8 *)(unaff_x19 + 0x468) + 0x7a0) >> 4 & 1) == 0) {
                  func_0x00011cdc3d40();
                }
                iVar32 = *(int8 *)(unaff_x28 + 0x480);
                *(uint1 *)(iVar32 + 0xddc) = *(uint1 *)(iVar32 + 0xddc) & 0xfe;
                pcVar22 = *(char **)(unaff_x19 + 0x468);
                pcVar22[0x6f9] = pcVar22[0x6f9] | 8;
                **(uint1 **)(pcVar22 + 0x7c8) = **(uint1 **)(pcVar22 + 0x7c8) | 8;
                cVar8 = *(char *)(iVar32 + 0xaa0);
                if (cVar8 != '\b') {
                  if (cVar8 == '\x01') {
                    pcVar22[0x560] = '\x01';
                    if (*(uint2 *)(pcVar22 + 10) == 0) {
                      iVar18 = (int4)*(int2 *)(pcVar22 + 0x88);
                    }
                    else {
                      iVar18 = (uint4)*(uint2 *)(iRam000000011cdc7498 + 0x54f0) * (uint4)*(uint2 *)(pcVar22 + 10);
                    }
                    iVar20 = *(int4 *)(pcVar22 + 0x94) - iVar18 * *pcVar22;
                    iVar32 = *(int8 *)(unaff_x19 + 0x468);
                    iVar18 = *(int4 *)(iVar32 + 0x20);
                    *(int4 *)(iVar32 + 0x57c) = iVar20;
                    if ((iVar20 < iVar18) || (iVar18 = *(int4 *)(iVar32 + 0x24), iVar18 < iVar20)) {
                      *(int4 *)(iVar32 + 0x57c) = iVar18;
                    }
code_r0x00011cdc5c34:
                    xVar7 = 1;
                    **(xunknown4 **)(unaff_x20 + 0x470) = 6;
                    goto code_r0x00011cdc41ec;
                  }
                  if (cVar8 != '\a' && cVar8 != '\x02') {
                    if ((*(uint1 *)(iVar32 + 0xde0) >> 1 & 1) == 0) {
                      pcVar22[0x560] = '\x01';
                      *(xunknown1 *)(iVar32 + 0xa78) = 1;
                      xVar14 = *(xunknown4 *)(pcVar22 + 0x94);
                      **(xunknown4 **)(unaff_x20 + 0x470) = 4;
                      *(xunknown4 *)(pcVar22 + 0x57c) = xVar14;
                      if (((((pcVar22[0x6fa] & 0xcU) == 0) && (*(int4 *)(pcVar22 + 0x5cc) == 0)) &&
                          (iVar18 = func_0x00011d3709c0(), iVar18 != 4)) && (*pcVar22 == '\x01')) {
                        uVar33 = *(uint2 *)(piRam000000011cdc74c8 + 1);
                        uVar16 = (uint4)uVar33;
                        if ((uVar33 & 0xbfff) == 0) {
                          uVar9 = 1;
                          if (*piRam000000011cdc7518 != 0) {
                            uVar16 = (uint4)uVar33;
                            uVar9 = func_0x00011cdc3e48();
                            if (uVar9 == 0) goto code_r0x00011cdc6b84;
                          }
                        }
                        else {
code_r0x00011cdc6b84:
                          if ((1 < (uVar16 - 7 & 0xffff)) && (uVar16 != 1)) goto code_r0x00011cdc6374;
                          uVar9 = 1;
                          if (*piRam000000011cdc7518 != 2) {
                            uVar9 = func_0x00011cdc3e48();
                          }
                        }
                      }
                      else {
code_r0x00011cdc6374:
                        uVar9 = 0;
                      }
                      iVar32 = *(int8 *)(unaff_x19 + 0x468);
                      *(uint1 *)(iVar32 + 0x6f9) = *(uint1 *)(iVar32 + 0x6f9) & 0xfe | uVar9 & 1;
                      if ((uVar9 & 1) != 0) {
                        **(uint1 **)(iVar32 + 0x7c8) = **(uint1 **)(iVar32 + 0x7c8) | 0x20;
                      }
                      iVar32 = *(int8 *)(unaff_x28 + 0x480);
                      if ((*(char *)(iVar32 + 0xaa0) == '\x06') || (cVar8 = func_0x00011cda5ba0(), cVar8 != '\0')) {
                        *pcRam000000011cdc74a0 = '\x01';
                        xVar7 = 1;
                      }
                      else {
                        func_0x00011d272ca0(*piRam000000011cdc74c8 + 0x20);
                        cVar8 = func_0x00011cda37c0();
                        if (cVar8 == '\0') {
                          if (*(char *)(iVar32 + 0xb7c) == '\x01') {
                            *pcRam000000011cdc74a0 = '\x03';
                            xVar7 = 1;
                          }
                          else {
                            if (*(char *)(iVar32 + 0xb7e) == '\0') goto code_r0x00011cdc6bec;
                            *pcRam000000011cdc74a0 = '\x04';
                            xVar7 = 1;
                          }
                        }
                        else {
code_r0x00011cdc6bec:
                          *pcRam000000011cdc74a0 = '\x02';
                          xVar7 = 1;
                        }
                      }
                      goto code_r0x00011cdc41ec;
                    }
                    pcVar22[0x560] = '\x01';
                    *(xunknown4 *)(pcVar22 + 0x57c) = *(xunknown4 *)(pcVar22 + 0x20);
                    goto code_r0x00011cdc5c34;
                  }
                  pcVar22[0x560] = '\x01';
                  *(xunknown4 *)(pcVar22 + 0x57c) = *(xunknown4 *)(pcVar22 + 0x94);
                  goto code_r0x00011cdc55e4;
                }
                *(uint4 *)(pcVar22 + 0x760) =
                     *(int4 *)(pcVar22 + 0x94) - (int4)*pcVar22 * (uint4)*(uint2 *)(pcVar22 + 0x758);
                xVar14 = func_0x00011cd8b6d0();
                *(xunknown4 *)(pcVar22 + 0x760) = xVar14;
                pcVar22[0x560] = '\x06';
                xVar7 = 1;
                **(xunknown4 **)(unaff_x20 + 0x470) = 8;
              }
            }
            goto code_r0x00011cdc41ec;
          }
        }
        else {
          if (uVar9 < 4) {
            if (uVar9 == 0) {
              iVar29 = *(int8 *)(unaff_x28 + 0x480);
              if (*(char *)(iVar29 + 0xb7c) == '\x01') {
                if (((*(uint1 *)(iVar32 + 0x6f8) >> 2 & 1) == 0) || (cVar8 = func_0x00011d1ced10(), cVar8 != '\x01'))
                {
                  *(xunknown1 *)(*(int8 *)(unaff_x19 + 0x468) + 5) = 1;
                  cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
                }
                else {
                  *(xunknown1 *)(iVar32 + 5) = 3;
                  cVar8 = *(char *)(iVar29 + 0xaa0);
                }
              }
              *puRam000000011cdc74e0 = 0;
              *puRam000000011cdc74e8 = 0;
              *pcRam000000011cdc74f0 = '\0';
              *puRam000000011cdc74f8 = 0;
              *pcRam000000011cdc7500 = '\0';
              *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6f8) =
                   *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6f8) & 0xfe;
            }
            else if (uVar9 == 1) {
              cVar8 = func_0x00011d1ced10();
              if (cVar8 == '\0') goto code_r0x00011cdc580c;
              if (*(int4 *)(iVar32 + 0x5cc) - 2U < 2 || *(int4 *)(iVar32 + 0x5cc) - 5U < 3) {
                func_0x00011cd8d800();
                func_0x00011cda1aa0(0,0);
                piVar6 = piRam000000011cdc74c8;
                func_0x00011cd89c10(0,*(uint1 *)((int8)piRam000000011cdc74c8 + 10) - 1);
                func_0x00011cd8a980(0,*(uint1 *)((int8)piVar6 + 10) - 1);
              }
              *(xunknown1 *)(*(int8 *)(unaff_x19 + 0x468) + 5) = 3;
              cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
            }
          }
          else if (uVar9 == 5) {
            cVar8 = func_0x00011d1cccf0();
            if (cVar8 == '\0') {
              *(xunknown1 *)(iVar32 + 5) = 6;
              cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
            }
            else {
code_r0x00011cdc580c:
              cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
            }
          }
          else if ((uVar9 == 6) && (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0x2f32) == '\x01')) {
            *(xunknown1 *)(iVar32 + 5) = 3;
          }
code_r0x00011cdc4d80:
          if (cVar8 != '\x01') goto code_r0x00011cdc41e8;
        }
        pcVar22 = *(char **)(unaff_x19 + 0x468);
        if (pcVar22[0x86] == '\0') goto code_r0x00011cdc41e8;
        pcVar22[0x560] = '\a';
        *(int2 *)(pcVar22 + 0x84) = (int2)*pcVar22 * *(int2 *)(pcVar22 + 0x14);
        xVar7 = 1;
      }
      else {
        if (uVar16 != 4) goto code_r0x00011cdc41e8;
        iVar32 = *(int8 *)(unaff_x19 + 0x468);
        cVar8 = *pcRam000000011cdc74a0;
        *(xunknown4 *)(iVar32 + 0x5cc) = 0;
        if (cVar8 == '\0') {
code_r0x00011cdc4500:
          *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6f9) = *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6f9) & 0xfe;
        }
        else {
          *pcVar22 = cVar8 + -1;
          if (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0x2f32) == '\x01') {
            *(int2 *)(iVar32 + 6) = *(int2 *)(iVar32 + 6) + 1;
            func_0x00011cda3180();
            func_0x00011cd9d2b0();
            func_0x00011cd9e110(0);
            func_0x00011cd9f940(0);
            iVar18 = func_0x00011cda02f0(0);
            *(xunknown1 *)(iVar32 + 0x8a) = *(xunknown1 *)(iRam000000011cdc74d8 + 0xfe2);
            if ((*(uint1 *)(iVar32 + 0x6f9) & 1) == 0) {
              cVar8 = *pcVar22;
            }
            else {
              if ((iVar18 == 0) || (iVar18 == 3)) {
                iVar32 = *(int8 *)(unaff_x19 + 0x468);
                if (*(int4 *)(iVar32 + 0x18) == 0) {
                  **(xunknown4 **)(unaff_x20 + 0x470) = 0;
                  *piRam000000011cdc7478 = 0;
                  *(uint1 *)(iVar32 + 0x6f9) = *(uint1 *)(iVar32 + 0x6f9) & 0xf7;
                  *(uint1 *)(iVar32 + 0x6fb) = *(uint1 *)(iVar32 + 0x6fb) & 0xfb;
                  *(xunknown4 *)(iVar32 + 0x5cc) = 1;
                }
                *pcRam000000011cdc74a0 = '\0';
                goto code_r0x00011cdc4500;
              }
              cVar8 = *pcRam000000011cdc74a0;
            }
            if (cVar8 == '\0') goto code_r0x00011cdc4500;
          }
          else if (cVar8 == '\x01') goto code_r0x00011cdc4500;
        }
        if ((((unaff_w21 & 0xff) != 0) &&
            (iVar32 = *(int8 *)(unaff_x19 + 0x468), *(uint2 *)(iVar32 + 0x534) <= *(uint2 *)(iVar32 + 0xaa))) &&
           (*(uint2 *)(iVar32 + 0x53c) <= *(uint2 *)(iVar32 + 0xac))) {
          if (((*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0x9f5) != '\0') &&
              (cVar8 = func_0x00011d35fee0(), cVar8 != '\0')) && (cVar8 = func_0x00011d35ff90(), cVar8 != '\0'))
          goto code_r0x00011cdc41e8;
          cVar8 = *(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0);
          if (cVar8 != '\x01') {
            if (cVar8 == '\x02' || cVar8 == '\a') {
              cVar8 = func_0x00011d1cccf0();
              if ((cVar8 == '\0') || (*piRam000000011cdc7478 == 1)) goto code_r0x00011cdc4540;
            }
            else {
              iVar32 = *(int8 *)(unaff_x19 + 0x468);
              if (((*(uint1 *)(iVar32 + 0x6fb) >> 1 & 1) == 0) &&
                 ((*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xb7c) == '\x01' && (*(int4 *)(iVar32 + 0x5cc) != 1)))) {
                if ((*(int4 *)(iVar32 + 0x6f0) == 1) && (cVar8 = func_0x00011d1ccd70(), cVar8 == '\0'))
                goto code_r0x00011cdc4540;
                if (*(int4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6f0) == 2) {
                  iVar11 = func_0x00011cdc04c0();
                  iVar12 = func_0x00011d1e6760();
                  if ((iVar11 != iVar12) || (cVar8 = func_0x00011d1ccd70(), cVar8 == '\0')) goto code_r0x00011cdc4540;
                }
              }
            }
            goto code_r0x00011cdc41e8;
          }
        }
code_r0x00011cdc4540:
        if ((*(uint1 *)(*(int8 *)(*(int8 *)(unaff_x19 + 0x468) + 0x7b8) + 1) & 0x40) != 0 && unaff_w21 != 0)
        goto code_r0x00011cdc4db8;
        if (((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xde0) >> 3 & 1) != 0) && (*piRam000000011cdc7568 == 1)) {
          *pxRam000000011cdc7570 = *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x94);
        }
        iVar29 = *(int8 *)(unaff_x19 + 0x468);
        *(int4 *)(iVar29 + 0x544) = *(int4 *)(iVar29 + 0x538) - *(int4 *)(iVar29 + 0x544);
        func_0x00011cda2160();
        xVar10 = func_0x00011d1e6630();
        iVar32 = iRam000000011cdc74d8;
        *(char *)(iRam000000011cdc74d8 + 0xff0) = (char)xVar10;
        *(char *)(iVar32 + 0xff1) = (char)((uint2)xVar10 >> 8);
        func_0x00011cd77090();
        uVar16 = func_0x00011cda7060(0,*(xunknown1 *)(iVar29 + 0x8a),0,iRam000000011cdc7530);
        iVar32 = *(int8 *)(unaff_x28 + 0x480);
        *(uint1 *)(iVar32 + 0x2ea8) =
             *(uint1 *)(iVar32 + 0x2ea8) & 0x80 | *(uint1 *)(iVar32 + 0x2ea8) & 0x3f | (uint1)((uVar16 & 1) << 6);
        uVar9 = *(uint1 *)(*(int8 *)(iVar29 + 0x7e8) + 1);
        *(uint1 *)(*(int8 *)(iVar29 + 0x7e8) + 1) = uVar9 & 0x80 | uVar9 & 0x3f | (uint1)((uVar16 & 1) << 6);
        if ((unaff_w21 == 0) || (*(char *)(iVar29 + 0x5c0) == '\x01')) {
          *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6fd) = *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6fd) | 0x80;
        }
        else {
          if (((*(char *)(iVar32 + 0xd68) != '\x05') && ((int2)piRam000000011cdc74c8[1] != 9)) &&
             ((char)piRam000000011cdc74c8[0x1b] == '\0')) {
            *(uint1 *)(iVar29 + 0x6fd) = *(uint1 *)(iVar29 + 0x6fd) | 0x40;
          }
          pxVar25 = *(xunknown1 **)(unaff_x19 + 0x468);
          pxVar25[0x57b] = *pxVar25;
          *(xunknown4 *)(pxVar25 + 0xa4) = *(xunknown4 *)(pxVar25 + 0x94);
          *(xunknown4 *)(pxVar25 + 0x580) = *(xunknown4 *)(pxVar25 + 0x94);
          *(xunknown4 *)(pxVar25 + 0x59c) = *(xunknown4 *)(pxVar25 + 0x598);
          func_0x00011cd5be90();
          func_0x00011cd5bc80();
          iVar32 = iRam000000011cdc7538;
          xVar7 = func_0x00011cd5d180(*(xunknown1 *)(iRam000000011cdc7538 + 3),0);
          *(xunknown1 *)(iVar32 + 3) = xVar7;
        }
        if (*(char *)(iRam000000011cdc7510 + 0x115) == '\x01') {
          *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6f9) = *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6f9) | 0x20;
        }
        if ((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xddc) & 1) == 0) {
          iVar32 = *(int8 *)(*(int8 *)(unaff_x19 + 0x468) + 0x7c8);
          *(uint1 *)(iVar32 + 1) = *(uint1 *)(iVar32 + 1) | 0x80;
        }
        iVar32 = *(int8 *)(unaff_x28 + 0x480);
        if ((*(char *)(iVar32 + 0xaa0) != '\x02') ||
           (!((*(char *)(iVar32 + 0x1810) == '4' || *(char *)(iVar32 + 0x1810) == 'I') && unaff_w21 != 0))) {
          iVar32 = *(int8 *)(unaff_x19 + 0x468);
          if ((((**(uint1 **)(iVar32 + 0x7b8) >> 5 & 1) == 0) &&
              (iVar29 = *(int8 *)(unaff_x28 + 0x480), (*(uint1 *)(iVar29 + 0x2ea8) >> 6 & 1) != 0)) &&
             (((uint1)(*(char *)(iVar29 + 0xd68) - 5U) < 2 &&
              (((*(char *)(iVar29 + 0xd54) == '\0' && (*(int4 *)(iVar32 + 0x6f0) != 2)) &&
               (iVar18 = func_0x00011d3709c0(), iVar18 != 1)))))) {
            *pcRam000000011cdc74a8 = '\x02';
            *(uint1 *)(iVar32 + 0x6fb) = *(uint1 *)(iVar32 + 0x6fb) | 1;
            *(uint1 *)(iVar29 + 0xdde) = *(uint1 *)(iVar29 + 0xdde) & 0xfd;
          }
          else {
            *pcRam000000011cdc74a8 = '\0';
            if (*(char *)(*(int8 *)(unaff_x19 + 0x468) + 0x5c2) == '\0') {
              *piRam000000011cdc7490 = 2;
            }
            else {
              iVar18 = func_0x00011cd4e4c0(5,*(int8 *)(unaff_x19 + 0x468) + 0x70c);
              *piRam000000011cdc7490 = iVar18;
            }
            if ((*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xd68) == '\x05') &&
               (cVar8 = func_0x00011cdc0000(), cVar8 != '\0')) {
              iVar32 = *(int8 *)(unaff_x19 + 0x468);
              *(uint1 *)(iVar32 + 0x706) = *(uint1 *)(iVar32 + 0x706) | 2;
              cVar8 = func_0x00011cdc0110();
              if (cVar8 != '\0') {
                *(uint1 *)(iVar32 + 0x706) = *(uint1 *)(iVar32 + 0x706) | 0x20;
              }
            }
            func_0x00011cdaab90();
            if (*piRam000000011cdc7490 == 2) goto code_r0x00011cdc4cc0;
            *(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xdde) = *(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xdde) & 0xfd
            ;
          }
        }
        else {
          *(uint1 *)(iVar32 + 0xdde) = *(uint1 *)(iVar32 + 0xdde) | 2;
        }
        xVar7 = 1;
        **(xunknown4 **)(unaff_x20 + 0x470) = 5;
      }
    }
    else {
      if (uVar16 == 8) {
        if (((*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) != '\b') ||
            (iVar32 = *(int8 *)(unaff_x19 + 0x468), (*(uint1 *)(iVar32 + 0x6fb) >> 1 & 1) != 0)) ||
           ((*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xb7c) != '\x01' ||
            (cVar8 = func_0x00011d1ccd70(), cVar8 != '\0')))) goto code_r0x00011cdc41e8;
        *(xunknown1 *)(iVar32 + 0x560) = 3;
        *(int2 *)(iRam000000011cdc74b0 + 0xe) =
             (int2)*(xunknown4 *)(iVar32 + 0x760) - (int2)*(xunknown4 *)(iVar32 + 0x38);
        **(xunknown4 **)(unaff_x20 + 0x470) = 6;
        xVar7 = 1;
        goto code_r0x00011cdc41ec;
      }
      if (uVar16 < 9) {
        if (uVar16 == 6) {
          iVar32 = *(int8 *)(unaff_x28 + 0x480);
          if (*(char *)(iVar32 + 0xaa0) == '\b') {
            iVar29 = *(int8 *)(unaff_x19 + 0x468);
            if ((((*(uint1 *)(iVar29 + 0x6fb) >> 1 & 1) != 0) || (*(char *)(iVar32 + 0xb7c) != '\x01')) ||
               (cVar8 = func_0x00011d1ccd70(), cVar8 != '\0')) goto code_r0x00011cdc41e8;
            *(xunknown1 *)(iVar29 + 0x560) = 3;
            *(int2 *)(iRam000000011cdc74b0 + 0xe) =
                 (int2)*(xunknown4 *)(iVar29 + 0x94) - (int2)*(xunknown4 *)(iVar29 + 0x38);
            **(xunknown4 **)(unaff_x20 + 0x470) = 4;
            xVar7 = 1;
          }
          else {
            if ((*(char *)(iVar32 + 0xaa0) != '\x01') &&
               ((((*(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6fb) >> 1 & 1) != 0 ||
                 (*(char *)(iVar32 + 0xb7c) != '\x01')) || (cVar8 = func_0x00011d1ccd70(), cVar8 != '\0'))))
            goto code_r0x00011cdc41e8;
            if (((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xddc) & 1) == 0) ||
               (iVar32 = *(int8 *)(unaff_x19 + 0x468), *(int4 *)(iVar32 + 0x554) != -0x800000)) {
              *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x57c) =
                   *(xunknown4 *)(*(int8 *)(unaff_x19 + 0x468) + 0x94);
              xVar7 = 1;
            }
            else {
              *(xunknown4 *)(iVar32 + 0x594) = *(xunknown4 *)(iVar32 + 0x550);
              xVar7 = 5;
            }
            *(xunknown1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x560) = xVar7;
            *(xunknown1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xa78) = 1;
code_r0x00011cdc4c48:
            xVar7 = 1;
            **(xunknown4 **)(unaff_x20 + 0x470) = 4;
          }
        }
        else {
          if (uVar16 != 7) goto code_r0x00011cdc41e8;
          if (*piRam000000011cdc7490 != 2) {
            iVar18 = func_0x00011cd4e4c0(2,xRam000000011cdc7488);
            xVar7 = 1;
            *piVar5 = iVar18;
            goto code_r0x00011cdc41ec;
          }
code_r0x00011cdc4db8:
          xVar7 = 1;
          **(xunknown4 **)(unaff_x20 + 0x470) = 0;
          *piRam000000011cdc7478 = 0;
        }
        goto code_r0x00011cdc41ec;
      }
      if (uVar16 == 10) goto code_r0x00011cdc41d8;
      if (9 < uVar16) {
        if (uVar16 != 0xb) goto code_r0x00011cdc41e8;
        iVar11 = *piRam000000011cdc74d0;
        if (iVar11 != 0) {
          **(xunknown4 **)(unaff_x20 + 0x470) = 2;
        }
        *piRam000000011cdc74d0 = iVar11 + 1;
        xVar7 = 1;
        goto code_r0x00011cdc41ec;
      }
      if ((((*(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6fb) >> 1 & 1) == 0) &&
          (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xb7c) == '\x01')) &&
         (cVar8 = func_0x00011d1cccf0(), cVar8 == '\0')) {
        iVar18 = *piRam000000011cdc74b8;
        if (iVar18 == -1) {
          iVar18 = func_0x00011d26c930(*(xunknown4 *)(*(int8 *)(unaff_x28 + 0x480) + 0xcc0),0xffffffff);
          *piRam000000011cdc74b8 = iVar18;
          goto code_r0x00011cdc4af0;
        }
      }
      else {
code_r0x00011cdc4af0:
        iVar18 = *piRam000000011cdc74b8;
        if (iVar18 == -1) goto code_r0x00011cdc41e8;
      }
      if ((*(int4 *)(*piRam000000011cdc7578 + 0x6c) == iVar18) || (3 < *puRam000000011cdc74c0)) {
        xVar7 = 1;
        *piRam000000011cdc74b8 = -1;
        *puRam000000011cdc74c0 = 0;
        **(xunknown4 **)(unaff_x20 + 0x470) = 10;
      }
      else {
        *puRam000000011cdc74c0 = *puRam000000011cdc74c0 + 1;
        xVar7 = 1;
      }
    }
  }
  else {
code_r0x00011cdc41d8:
    xVar14 = F_38DD80();
    **(xunknown4 **)(unaff_x20 + 0x470) = xVar14;
code_r0x00011cdc41e8:
    xVar7 = 1;
  }
code_r0x00011cdc41ec:
  iVar32 = *(int8 *)(unaff_x19 + 0x468);
  if ((*(uint1 *)(iVar32 + 0x6f9) >> 3 & 1) == 0) {
    return xVar7;
  }
  if ((((*(uint1 *)(*(int8 *)(unaff_x28 + 0x480) + 0xddc) & 1) == 0) && ((*(uint1 *)(iVar32 + 0x6f9) & 1) == 0)) &&
     (*(char *)(*(int8 *)(unaff_x28 + 0x480) + 0xaa0) != '\x01')) {
    iVar15 = func_0x00011d1cb3f0();
    iVar20 = *(int4 *)(iVar32 + 0x57c) - *(int4 *)(iVar32 + 0x38);
    iVar18 = -iVar20;
    if (-1 < iVar20) {
      iVar18 = iVar20;
    }
    iVar20 = 0;
    if (*(uint2 *)((int8)piRam000000011cdc74c8 + 0x1c) != 0) {
      iVar20 = iVar15 / (int4)(uint4)*(uint2 *)((int8)piRam000000011cdc74c8 + 0x1c);
    }
    if (iVar18 < (int4)(iVar20 * (uint4)*(uint2 *)(iRam000000011cdc7498 + 0x547e))) goto code_r0x00011cdc428c;
  }
  *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6fb) = *(uint1 *)(*(int8 *)(unaff_x19 + 0x468) + 0x6fb) | 4;
  if (**(int4 **)(unaff_x20 + 0x470) != 0) {
    return xVar7;
  }
code_r0x00011cdc428c:
  func_0x00011cda88c0(0);
  iVar32 = *(int8 *)(unaff_x19 + 0x468);
  *(uint1 *)(iVar32 + 0x6f9) = *(uint1 *)(iVar32 + 0x6f9) & 0xf7;
  if ((*(uint1 *)(iVar32 + 0x6fb) >> 2 & 1) == 0) {
    return xVar7;
  }
  func_0x00011cda3320();
  *(uint1 *)(iVar32 + 0x6fb) = *(uint1 *)(iVar32 + 0x6fb) & 0xfb;
  return xVar7;
}
