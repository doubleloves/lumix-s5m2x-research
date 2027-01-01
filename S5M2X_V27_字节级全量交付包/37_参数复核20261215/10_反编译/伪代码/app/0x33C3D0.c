
xunknown8 F_33C3D0(void)

{
  char *pcVar1;
  int4 *piVar2;
  bool bVar3;
  uint1 uVar4;
  char cVar5;
  uint1 uVar6;
  uint4 uVar7;
  xunknown8 xVar8;
  int8 iVar9;
  int8 unaff_x19;
  int8 unaff_x20;
  int8 unaff_x21;
  int8 unaff_x22;
  xunknown8 xVar10;
  int8 unaff_x23;
  int4 unaff_w24;
  int8 iVar11;
  uint4 unaff_w25;
  
  cVar5 = func_0x00011d1ccd70();
  if (cVar5 == '\0') {
    cVar5 = func_0x00011cdaabd0();
    if (cVar5 == '\0') {
      if (*(char *)(unaff_x22 + 0x6fc) < '\0') goto code_r0x00011cd73254;
      if (((*piRam000000011cd74670 != 0) && ((*(uint1 *)(unaff_x22 + 0x6fd) >> 4 & 1) != 0)) &&
         (*pcRam000000011cd74650 == '\x02')) goto code_r0x00011cd72d7c;
      iVar11 = *(int8 *)(unaff_x20 + 0x5f0);
      *(uint1 *)(iVar11 + 0x6fc) =
           *(uint1 *)(iVar11 + 0x6fc) & 0xc0 | 0x80 |
           *(uint1 *)(iVar11 + 0x6fc) & 0x1f | ((uint1)(*(uint1 *)(iVar11 + 0x8a) - 0x19) < 0x18) << 5;
      pcRam000000011cd74650[2] = *(char *)(iRam000000011cd74610 + (uint8)*(uint1 *)(iVar11 + 0x8a) * 0x3cc + 0x10);
      if (*(int4 *)(*(int8 *)(unaff_x19 + 0x5e0) + 0xd44) != 1) {
        func_0x00011cda2160();
      }
      func_0x00011cd5bc80();
      uVar6 = func_0x00011cd89ab0();
      uVar4 = *(uint1 *)(*(int8 *)(unaff_x19 + 0x5e0) + 0xddc);
      *(uint1 *)(*(int8 *)(unaff_x19 + 0x5e0) + 0xddc) = uVar4 & 0xe0 | uVar4 & 0xf | (uVar6 & 1) << 4;
      *(uint1 *)(*(int8 *)(unaff_x20 + 0x5f0) + 0x6f8) = *(uint1 *)(*(int8 *)(unaff_x20 + 0x5f0) + 0x6f8) & 0xbf;
      func_0x00011cdac8e0(4);
      if ((*(char *)(iRam000000011cd745e8 + 0x106) != '\0') &&
         (func_0x00011cdc9fd0(), pcVar1 = pcRam000000011cd746b0, *pcRam000000011cd746b0 != '\0')) {
        func_0x00011cdc9d70();
        *pcVar1 = '\0';
      }
      func_0x00011cd8d800();
      func_0x00011cda1aa0(0,1);
      func_0x00011cd8b540();
      func_0x00011cd9c430();
      func_0x00011cd9c630();
      iVar11 = iRam000000011cd745e8;
      func_0x00011cd89c10(0,*(uint1 *)(iRam000000011cd745e8 + 10) - 1);
      func_0x00011cd8a980(0,*(uint1 *)(iVar11 + 10) - 1);
      xVar10 = 0;
    }
    else {
      if (*(char *)(unaff_x22 + 0x6fc) < '\0') {
code_r0x00011cd73254:
        if (unaff_w24 != 2) {
          uVar7 = func_0x00011cd6ffe8();
          unaff_w25 = uVar7 & 0xff;
          xVar10 = 0;
          goto code_r0x00011cd71b8c;
        }
      }
      else {
        if (*piRam000000011cd74670 == 0) {
          func_0x00011cdac8e0(4);
          func_0x00011cd5bc80();
          *(uint1 *)(unaff_x22 + 0x6fc) = *(uint1 *)(unaff_x22 + 0x6fc) | 0x80;
          xVar10 = 0;
          goto code_r0x00011cd71b8c;
        }
code_r0x00011cd72d7c:
        unaff_w25 = 0;
      }
      xVar10 = 0;
    }
  }
  else {
    xVar10 = 1;
  }
code_r0x00011cd71b8c:
  if (*pcRam000000011cd74680 != '\0') {
    *pxRam000000011cd746b8 = 1;
  }
  *pcRam000000011cd74680 = '\0';
  iVar11 = *(int8 *)(unaff_x20 + 0x5f0);
  if ((*(int4 *)(iVar11 + 0x6f0) == 1) && (uVar4 = func_0x00011cdaa6a0(), (unaff_w25 == 0 & (uVar4 ^ 1)) != 0)) {
    func_0x00011cdc0130(1);
    cVar5 = func_0x00011d272180(*(xunknown8 *)(unaff_x23 + 0x678));
    if (cVar5 == '\0') {
      unaff_w25 = 0;
    }
    else {
      *(uint1 *)(iVar11 + 0x706) = *(uint1 *)(iVar11 + 0x706) & 0xdd;
      unaff_w25 = 0;
    }
  }
  cVar5 = func_0x00011d272180(*(xunknown8 *)(unaff_x23 + 0x678));
  if ((cVar5 == '\0') || (iVar11 = *(int8 *)(unaff_x20 + 0x5f0), *(int4 *)(iVar11 + 0x6f0) != 1)) {
    *pxRam000000011cd747d0 = 0;
  }
  else {
    iVar9 = *(int8 *)(unaff_x19 + 0x5e0);
    if (*(char *)(iVar9 + 0xaa0) == '\b') {
      func_0x00011cd597c0();
    }
    else {
      *(xunknown1 *)(iVar11 + 0x8a) = *(xunknown1 *)(iVar11 + 0x8e);
      if (*(uint2 *)(iRam000000011cd74688 + 0x56) < 8) {
        if (*(uint2 *)(iRam000000011cd74688 + 0x56) == 0) {
          if (*puRam000000011cd747b8 < 0xb) {
            *puRam000000011cd747b8 = *puRam000000011cd747b8 + 1;
          }
          else {
            *(uint1 *)(iVar9 + 0xddc) = *(uint1 *)(iVar9 + 0xddc) & 0xfe;
          }
        }
        else {
          *puRam000000011cd747b8 = 0;
        }
      }
      else {
        *(uint1 *)(iVar9 + 0xddc) = *(uint1 *)(iVar9 + 0xddc) | 1;
        *puRam000000011cd747b8 = 0;
      }
      if ((*(uint1 *)(*(int8 *)(unaff_x19 + 0x5e0) + 0xddc) & 1) == 0) {
        *(uint1 *)(*(int8 *)(unaff_x20 + 0x5f0) + 0x6fa) = *(uint1 *)(*(int8 *)(unaff_x20 + 0x5f0) + 0x6fa) | 0x40;
      }
      iVar11 = *(int8 *)(unaff_x19 + 0x5e0);
      xVar8 = func_0x00011d26c930(*(xunknown4 *)(iVar11 + 0xcc0),0xffffffff);
      func_0x00011d26cb30(xVar8,1);
      func_0x00011cd597c0();
      bVar3 = true;
      if ((*(uint1 *)(iVar11 + 0xddc) & 1) == 0) {
        bVar3 = *(int2 *)(iRam000000011cd745e8 + 8) == 0x2001;
      }
      iVar11 = *(int8 *)(unaff_x20 + 0x5f0);
      *(uint1 *)(iVar11 + 0x6f8) = *(uint1 *)(iVar11 + 0x6f8) & 0xfc | *(uint1 *)(iVar11 + 0x6f8) & 1 | bVar3 << 1;
      func_0x00011cda3320();
      piVar2 = piRam000000011cd747c0;
      uVar7 = *(int4 *)(iVar11 + 0x6ec) - *piRam000000011cd747c0;
      *puRam000000011cd747c8 = uVar7;
      if (200 < uVar7) {
        func_0x00011cda88c0(0);
        *piVar2 = *(int4 *)(iVar11 + 0x6ec);
      }
    }
  }
  if (**(uint1 **)(unaff_x21 + 0x5d0) != unaff_w25) {
    func_0x00011cd6a040(unaff_w25);
    **(xunknown1 **)(unaff_x21 + 0x5d0) = (char)unaff_w25;
  }
  if (unaff_w25 != 4) {
    if (unaff_w25 < 5) {
      if (unaff_w25 != 1) {
        if (unaff_w25 == 0) {
          *pxRam000000011cd747d8 = 0;
          goto code_r0x00011cd70f88;
        }
        if ((unaff_w25 != 2) && (unaff_w25 != 3)) goto code_r0x00011cd712d0;
      }
      *pxRam000000011cd747d8 = (char)unaff_w25;
      goto code_r0x00011cd70f88;
    }
    if (unaff_w25 == 6) {
      *pxRam000000011cd747d8 = 6;
      unaff_w25 = 6;
      goto code_r0x00011cd70f88;
    }
    if (unaff_w25 < 6) {
      *pxRam000000011cd747d8 = 5;
      unaff_w25 = 5;
      goto code_r0x00011cd70f88;
    }
    if (1 < unaff_w25 - 0x10) {
code_r0x00011cd712d0:
      *pxRam000000011cd747d8 = 0xff;
      goto code_r0x00011cd70f88;
    }
  }
  *pxRam000000011cd747d8 = 4;
code_r0x00011cd70f88:
  func_0x00011cd7beb0(unaff_w25);
  return xVar10;
}
