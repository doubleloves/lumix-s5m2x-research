
xunknown8 F_A6CA90(int2 param_1,int4 param_2,uint4 param_3)

{
  uint1 uVar1;
  uint1 uVar2;
  uint4 uVar3;
  uint1 uVar4;
  uint4 uVar5;
  uint4 uVar6;
  uint4 uVar7;
  uint4 uVar8;
  xunknown4 *pxVar9;
  int4 iVar10;
  code *pcVar11;
  int8 iVar12;
  int8 iVar13;
  xunknown8 xVar14;
  xunknown8 xVar15;
  char *pcVar16;
  uint8 uVar17;
  uint2 *puVar18;
  uint1 uVar19;
  uint4 *puVar20;
  uint4 uVar21;
  uint4 uVar22;
  uint4 uVar23;
  char acStack_6 [2];
  char cStack_4;
  char cStack_3;
  char cStack_2;
  char cStack_1;
  
  uVar17 = (uint8)param_1;
  pcVar16 = *(char **)(iRam000000011d4a4a68 + uVar17 * 0x2d0 + 0x28);
  if (param_2 == 0) {
    uVar23 = param_3 & 0x40;
    if ((param_3 >> 6 & 1) == 0) {
code_r0x00011d4a3268:
      if (((((param_3 & 0x80) != 0) && (uVar23 = uVar23 | 0x80, (*puRam000000011d4a4a70 & 1) != 0)) &&
          ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) != 0)) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d4a4aa0,0x16c1,xRam000000011d4a4a90,xRam000000011d4a4a88,0x16c1,xRam000000011d4a4a80,0
                  );
      }
code_r0x00011d4a32d0:
      if ((param_3 >> 8 & 1) != 0) {
        if ((*puRam000000011d4a4a70 & 1) != 0) goto code_r0x00011d4a2f88;
        uVar23 = uVar23 | 0x100;
      }
    }
    else if ((*puRam000000011d4a4a70 & 1) == 0) {
      if ((param_3 & 0x80) != 0) {
code_r0x00011d4a3e00:
        uVar23 = 0xc0;
        goto code_r0x00011d4a32d0;
      }
      uVar23 = 0x40;
      if ((param_3 >> 8 & 1) != 0) {
        uVar23 = 0x140;
      }
    }
    else {
      if ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) != 0) {
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 == (code *)0x0) {
          uVar23 = 0x40;
        }
        else {
          (*pcVar11)(xRam000000011d4a4a98,0x16bb,xRam000000011d4a4a90,xRam000000011d4a4a88,0x16bb,xRam000000011d4a4a80
                     ,0);
          uVar23 = 0x40;
        }
        goto code_r0x00011d4a3268;
      }
      if ((param_3 & 0x80) != 0) goto code_r0x00011d4a3e00;
      uVar23 = 0x40;
      if ((param_3 >> 8 & 1) == 0) goto code_r0x00011d4a2fd8;
code_r0x00011d4a2f88:
      if (((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) != 0) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d4a4aa8,0x16c7,xRam000000011d4a4a90,xRam000000011d4a4a88,0x16c7,xRam000000011d4a4a80,0
                  );
      }
      uVar23 = uVar23 | 0x100;
    }
code_r0x00011d4a2fd8:
    if ((param_3 >> 9 & 1) != 0) {
      if ((((*puRam000000011d4a4a70 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) != 0)) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d4a4ab0,0x16cd,xRam000000011d4a4a90,xRam000000011d4a4a88,0x16cd,xRam000000011d4a4a80,0
                  );
      }
      uVar23 = uVar23 | 0x200;
    }
    uVar19 = 0;
    if ((param_3 >> 0xb & 1) == 0) {
code_r0x00011d4a3328:
      if (((((param_3 & 0x1000) != 0) && (uVar19 = uVar19 | 2, (*puRam000000011d4a4a70 >> 3 & 1) != 0)) &&
          ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0)) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d4a4ac0,xRam000000011d4a4a88,0x16d9,xRam000000011d4a4a80,0);
      }
code_r0x00011d4a3388:
      if ((param_3 & 1) != 0) {
        if ((*puRam000000011d4a4a70 >> 3 & 1) != 0) goto code_r0x00011d4a3088;
        uVar23 = uVar23 | 1;
      }
    }
    else if ((*puRam000000011d4a4a70 >> 3 & 1) == 0) {
      if ((param_3 & 0x1000) != 0) {
        uVar19 = 3;
        goto code_r0x00011d4a3388;
      }
      uVar19 = 1;
      if ((param_3 & 1) != 0) {
        uVar23 = uVar23 | 1;
      }
    }
    else {
      if ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0) {
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 == (code *)0x0) {
          uVar19 = 1;
        }
        else {
          (*pcVar11)(xRam000000011d4a4ab8,xRam000000011d4a4a88,0x16d3,xRam000000011d4a4a80,0);
          uVar19 = 1;
        }
        goto code_r0x00011d4a3328;
      }
      uVar19 = 3;
      if ((param_3 & 0x1000) != 0) goto code_r0x00011d4a3388;
      uVar19 = 1;
      if ((param_3 & 1) == 0) goto code_r0x00011d4a30cc;
code_r0x00011d4a3088:
      if (((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d4a4ac8,xRam000000011d4a4a88,0x16df,xRam000000011d4a4a80,0);
      }
      uVar23 = uVar23 | 1;
    }
code_r0x00011d4a30cc:
    if ((param_3 >> 1 & 1) != 0) {
      if ((((*puRam000000011d4a4a70 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0)) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d4a4ad0,xRam000000011d4a4a88,0x16e5,xRam000000011d4a4a80,0);
      }
      uVar23 = uVar23 | 2;
    }
    uVar22 = uVar23;
    if ((param_3 >> 2 & 1) == 0) {
code_r0x00011d4a3404:
      if ((param_3 & 8) != 0) {
        if ((((*puRam000000011d4a4a70 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0)) &&
           (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
          (*pcVar11)(xRam000000011d4a4b00,xRam000000011d4a4a88,0x171d,xRam000000011d4a4a80,0);
        }
code_r0x00011d4a3460:
        uVar22 = uVar22 | 8;
      }
      if ((param_3 >> 4 & 1) != 0) {
        if ((*puRam000000011d4a4a70 >> 3 & 1) != 0) {
code_r0x00011d4a347c:
          if (((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0) &&
             (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
            (*pcVar11)(xRam000000011d4a4b08,xRam000000011d4a4a88,0x1723,xRam000000011d4a4a80,0);
          }
        }
        uVar22 = uVar22 | 0x10;
      }
    }
    else {
      if ((((*puRam000000011d4a4a70 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0)) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d4a4ad8,xRam000000011d4a4a88,0x16eb,xRam000000011d4a4a80,0);
      }
      pxVar9 = pxRam000000011d4a4ae8;
      uVar22 = uVar23 | 4;
      if (pcVar16[0x198] == '\0') goto code_r0x00011d4a3404;
      if (*(int8 *)(pcVar16 + 0x1a0) != 0) {
        func_0x00011ca36d34(*pxRam000000011d4a4ae8);
        puVar18 = puRam000000011d4a4af0;
        iVar10 = func_0x00011dae3630(0,acStack_6,puRam000000011d4a4af0);
        func_0x00011ca372f4(*pxVar9);
        if (iVar10 != 0) {
          if ((*puRam000000011d4a4a70 & 1) == 0) {
            return 2;
          }
          if ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar11 = (code *)func_0x00011ca368dc();
          if (pcVar11 == (code *)0x0) {
            return 2;
          }
          xVar14 = 0x16f8;
          goto code_r0x00011d4a2cd0;
        }
        func_0x00011ca36d34(*pxVar9);
        iVar12 = 0;
        do {
          *(uint4 *)(*(int8 *)(pcVar16 + 0x1a0) + iVar12) =
               *(int4 *)(*(int8 *)(pcVar16 + 0x1a0) + iVar12) + (uint4)*puVar18;
          iVar12 = iVar12 + 4;
          puVar18 = puVar18 + 1;
        } while (iVar12 != 0x800);
        if (acStack_6[0] == '\x01') {
          **(xunknown1 **)(pcVar16 + 0x1d0) = 1;
        }
        func_0x00011ca372f4(*pxRam000000011d4a4ae8);
        goto code_r0x00011d4a3404;
      }
      if ((*puRam000000011d4a4a70 >> 3 & 1) != 0) {
        if ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0) {
          pcVar11 = (code *)func_0x00011ca368dc();
          if (pcVar11 != (code *)0x0) {
            (*pcVar11)(xRam000000011d4a4ae0,xRam000000011d4a4a88,0x16f2,xRam000000011d4a4a80,0);
          }
          goto code_r0x00011d4a3404;
        }
        if ((param_3 & 8) != 0) goto code_r0x00011d4a3460;
        if ((param_3 >> 4 & 1) == 0) goto code_r0x00011d4a34c4;
        goto code_r0x00011d4a347c;
      }
      if ((param_3 & 8) != 0) goto code_r0x00011d4a3460;
      if ((param_3 >> 4 & 1) != 0) {
        uVar22 = uVar23 | 0x14;
      }
    }
code_r0x00011d4a34c4:
    if ((param_3 >> 5 & 1) != 0) {
      if ((((*puRam000000011d4a4a70 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0)) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d4a4b10,xRam000000011d4a4a88,0x1729,xRam000000011d4a4a80,0);
      }
      uVar22 = uVar22 | 0x20;
    }
    uVar23 = param_3 & 0x400;
    if ((param_3 >> 10 & 1) == 0) {
code_r0x00011d4a35f8:
      if ((param_3 & 0x2000) == 0) {
joined_r0x00011d4a3b28:
        if ((param_3 & 0x4000) == 0) goto code_r0x00011d4a36f0;
        if ((*puRam000000011d4a4a70 >> 3 & 1) != 0) goto code_r0x00011d4a3560;
      }
      else {
        uVar1 = uVar19 | 4;
        if (((*puRam000000011d4a4a70 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) == 0)) {
code_r0x00011d4a3610:
          if (*(int8 *)(pcVar16 + 0x140) != 0) {
code_r0x00011d4a3618:
            iVar12 = iRam000000011d4a4b30;
            uVar19 = uVar19 | 4;
            iVar10 = func_0x00011dae3fc0(0,iRam000000011d4a4b30);
            if (iVar10 != 0) {
              if ((*puRam000000011d4a4a70 & 1) == 0) {
                return 2;
              }
              if ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0) {
                return 2;
              }
              pcVar11 = (code *)func_0x00011ca368dc();
              if (pcVar11 == (code *)0x0) {
                return 2;
              }
              xVar14 = 0x173e;
              goto code_r0x00011d4a2cd0;
            }
            func_0x00011ca36d34(*pxRam000000011d4a4b38);
            iVar13 = 0;
            do {
              *(int4 *)(*(int8 *)(pcVar16 + 0x140) + iVar13) =
                   *(int4 *)(*(int8 *)(pcVar16 + 0x140) + iVar13) + *(int4 *)(iVar13 + iVar12);
              if ((*(xunknown1 **)(pcVar16 + 0x170) != (xunknown1 *)0x0) && (*(int4 *)(iVar13 + iVar12) == -1)) {
                **(xunknown1 **)(pcVar16 + 0x170) = 1;
              }
              iVar13 = iVar13 + 4;
            } while (iVar13 != 0x4000);
            func_0x00011ca372f4(*pxRam000000011d4a4b38);
            goto joined_r0x00011d4a3b28;
          }
        }
        else {
          pcVar11 = (code *)func_0x00011ca368dc();
          if (pcVar11 != (code *)0x0) {
            (*pcVar11)(xRam000000011d4a4b20,xRam000000011d4a4a88,0x1735,xRam000000011d4a4a80,0);
          }
          if (*(int8 *)(pcVar16 + 0x140) != 0) goto code_r0x00011d4a3618;
          if (((*puRam000000011d4a4a70 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0)) {
            pcVar11 = (code *)func_0x00011ca368dc();
            uVar19 = uVar1;
            if (pcVar11 != (code *)0x0) {
              (*pcVar11)(xRam000000011d4a4b28,xRam000000011d4a4a88,0x173a,xRam000000011d4a4a80,0);
            }
            goto joined_r0x00011d4a3b28;
          }
        }
        uVar19 = uVar19 | 4;
        if ((param_3 & 0x4000) == 0) goto code_r0x00011d4a36f0;
      }
    }
    else {
      if ((*puRam000000011d4a4a70 >> 3 & 1) == 0) {
code_r0x00011d4a3a5c:
        uVar23 = 1;
        goto code_r0x00011d4a35f8;
      }
      if ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0) {
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 != (code *)0x0) {
          uVar23 = 1;
          (*pcVar11)(xRam000000011d4a4b18,xRam000000011d4a4a88,0x172f,xRam000000011d4a4a80,0);
          goto code_r0x00011d4a35f8;
        }
        goto code_r0x00011d4a3a5c;
      }
      if ((param_3 & 0x2000) != 0) {
        uVar23 = 1;
        goto code_r0x00011d4a3610;
      }
      uVar23 = 1;
      if ((param_3 >> 0xe & 1) == 0) goto code_r0x00011d4a36f0;
code_r0x00011d4a3560:
      if (((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d4a4b40,xRam000000011d4a4a88,0x174e,xRam000000011d4a4a80,0);
      }
    }
    uVar19 = uVar19 | 8;
    iVar10 = func_0x00011dadca90(0,&cStack_4);
    puVar20 = puRam000000011d4a4b50;
    if (iVar10 != 0) {
      if ((*puRam000000011d4a4a70 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar11 = (code *)func_0x00011ca368dc();
      if (pcVar11 == (code *)0x0) {
        return 2;
      }
      xVar14 = 0x1752;
      goto code_r0x00011d4a2cd0;
    }
    if (pcVar16[0x199] == '\0') goto code_r0x00011d4a36f0;
    if (*(int8 *)(pcVar16 + 0x1b0) == 0) {
      if ((*puRam000000011d4a4a70 >> 3 & 1) == 0) {
        if (*(int8 *)(pcVar16 + 0x1b8) != 0) goto code_r0x00011d4a4088;
        goto code_r0x00011d4a430c;
      }
      if ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0) {
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 != (code *)0x0) {
          (*pcVar11)(xRam000000011d4a4b48,xRam000000011d4a4a88,0x1758,xRam000000011d4a4a80,0);
        }
        goto code_r0x00011d4a4418;
      }
      if (*(int8 *)(pcVar16 + 0x1b8) != 0) goto code_r0x00011d4a4088;
code_r0x00011d4a45a4:
      if (*(int8 *)(pcVar16 + 0x1c0) == 0) goto code_r0x00011d4a45ac;
code_r0x00011d4a4314:
      puVar20 = puRam000000011d4a4b78;
      iVar10 = func_0x00011dae3d00(0,1,puRam000000011d4a4b78);
      if (iVar10 != 0) {
        if ((*puRam000000011d4a4a70 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 == (code *)0x0) {
          return 2;
        }
        xVar14 = 0x177e;
        goto code_r0x00011d4a2cd0;
      }
      func_0x00011ca36d34(*pxRam000000011d4a4b58);
      iVar12 = 0;
      do {
        *(uint8 *)(*(int8 *)(pcVar16 + 0x1c0) + iVar12) =
             *(int8 *)(*(int8 *)(pcVar16 + 0x1c0) + iVar12) + (uint8)*puVar20;
        iVar12 = iVar12 + 8;
        puVar20 = puVar20 + 1;
      } while (iVar12 != 0x800);
      if (cStack_2 == '\x01') {
        **(xunknown1 **)(pcVar16 + 0x1f0) = 1;
      }
      func_0x00011ca372f4(*pxRam000000011d4a4b58);
code_r0x00011d4a45f8:
      if (*(int8 *)(pcVar16 + 0x1c8) != 0) goto code_r0x00011d4a4494;
      if ((((*puRam000000011d4a4a70 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) == 0)) ||
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 == (code *)0x0)) goto code_r0x00011d4a36f0;
      xVar15 = 0;
      xVar14 = 0x178b;
code_r0x00011d4a463c:
      (*pcVar11)(xRam000000011d4a4b80,xRam000000011d4a4a88,xVar14,xRam000000011d4a4a80,xVar15);
      goto code_r0x00011d4a36f0;
    }
    iVar10 = func_0x00011dae3d00(0,3,puRam000000011d4a4b50);
    if (iVar10 != 0) {
      if ((*puRam000000011d4a4a70 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar11 = (code *)func_0x00011ca368dc();
      if (pcVar11 == (code *)0x0) {
        return 2;
      }
      xVar14 = 0x175c;
      goto code_r0x00011d4a2cd0;
    }
    func_0x00011ca36d34(*pxRam000000011d4a4b58);
    iVar12 = 0;
    do {
      *(uint8 *)(*(int8 *)(pcVar16 + 0x1b0) + iVar12) =
           *(int8 *)(*(int8 *)(pcVar16 + 0x1b0) + iVar12) + (uint8)*puVar20;
      iVar12 = iVar12 + 8;
      puVar20 = puVar20 + 1;
    } while (iVar12 != 0x8000);
    if (cStack_4 == '\x01') {
      **(xunknown1 **)(pcVar16 + 0x1e0) = 1;
    }
    func_0x00011ca372f4(*pxRam000000011d4a4b58);
code_r0x00011d4a4418:
    if (*(int8 *)(pcVar16 + 0x1b8) == 0) {
      if ((*puRam000000011d4a4a70 >> 3 & 1) != 0) {
        if ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) == 0) goto code_r0x00011d4a45a4;
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 != (code *)0x0) {
          (*pcVar11)(xRam000000011d4a4b60,xRam000000011d4a4a88,0x1769,xRam000000011d4a4a80,0);
        }
      }
    }
    else {
code_r0x00011d4a4088:
      puVar20 = puRam000000011d4a4b68;
      iVar10 = func_0x00011dae3d00(0,0,puRam000000011d4a4b68);
      if (iVar10 != 0) {
        if ((*puRam000000011d4a4a70 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 == (code *)0x0) {
          return 2;
        }
        xVar14 = 0x176d;
        goto code_r0x00011d4a2cd0;
      }
      func_0x00011ca36d34(*pxRam000000011d4a4b58);
      iVar12 = 0;
      do {
        *(uint8 *)(*(int8 *)(pcVar16 + 0x1b8) + iVar12) =
             *(int8 *)(*(int8 *)(pcVar16 + 0x1b8) + iVar12) + (uint8)*puVar20;
        iVar12 = iVar12 + 8;
        puVar20 = puVar20 + 1;
      } while (iVar12 != 0x800);
      if (cStack_3 == '\x01') {
        **(xunknown1 **)(pcVar16 + 0x1e8) = 1;
      }
      func_0x00011ca372f4(*pxRam000000011d4a4b58);
    }
code_r0x00011d4a430c:
    if (*(int8 *)(pcVar16 + 0x1c0) != 0) goto code_r0x00011d4a4314;
    if ((*puRam000000011d4a4a70 >> 3 & 1) != 0) {
code_r0x00011d4a45ac:
      if ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) == 0) goto code_r0x00011d4a448c;
      pcVar11 = (code *)func_0x00011ca368dc();
      if (pcVar11 != (code *)0x0) {
        (*pcVar11)(xRam000000011d4a4b70,xRam000000011d4a4a88,0x177a,xRam000000011d4a4a80,0);
      }
      goto code_r0x00011d4a45f8;
    }
code_r0x00011d4a448c:
    if (*(int8 *)(pcVar16 + 0x1c8) == 0) goto code_r0x00011d4a36f0;
code_r0x00011d4a4494:
    puVar20 = puRam000000011d4a4b88;
    iVar10 = func_0x00011dae3d00(0,2,puRam000000011d4a4b88);
    if (iVar10 != 0) {
      if ((*puRam000000011d4a4a70 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar11 = (code *)func_0x00011ca368dc();
      if (pcVar11 == (code *)0x0) {
        return 2;
      }
      xVar14 = 0x178f;
      goto code_r0x00011d4a2cd0;
    }
    func_0x00011ca36d34(*pxRam000000011d4a4b58);
    iVar12 = 0;
    do {
      *(uint8 *)(*(int8 *)(pcVar16 + 0x1c8) + iVar12) =
           *(int8 *)(*(int8 *)(pcVar16 + 0x1c8) + iVar12) + (uint8)*puVar20;
      iVar12 = iVar12 + 8;
      puVar20 = puVar20 + 1;
    } while (iVar12 != 0x800);
  }
  else {
    uVar21 = 0;
    if ((param_3 >> 0x16 & 1) != 0) {
      if ((((*puRam000000011d4a4a70 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0)) ||
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 == (code *)0x0)) {
        uVar21 = 0x40;
      }
      else {
        (*pcVar11)(xRam000000011d4a4a98,0x17eb,xRam000000011d4a4a90,xRam000000011d4a4a88,0x17eb,xRam000000011d4a4a80,1
                  );
        uVar21 = 0x40;
      }
    }
    if ((param_3 >> 0x17 & 1) != 0) {
      if ((((*puRam000000011d4a4a70 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0)) ||
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 == (code *)0x0)) {
        uVar21 = uVar21 | 0x80;
      }
      else {
        (*pcVar11)(xRam000000011d4a4aa0,0x17f1,xRam000000011d4a4a90,xRam000000011d4a4a88,0x17f1,xRam000000011d4a4a80,1
                  );
        uVar21 = uVar21 | 0x80;
      }
    }
    if ((param_3 >> 0x18 & 1) != 0) {
      if ((((*puRam000000011d4a4a70 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0)) ||
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 == (code *)0x0)) {
        uVar21 = uVar21 | 0x100;
      }
      else {
        (*pcVar11)(xRam000000011d4a4aa8,0x17f7,xRam000000011d4a4a90,xRam000000011d4a4a88,0x17f7,xRam000000011d4a4a80,1
                  );
        uVar21 = uVar21 | 0x100;
      }
    }
    if ((param_3 >> 0x19 & 1) != 0) {
      if ((((*puRam000000011d4a4a70 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0)) ||
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 == (code *)0x0)) {
        uVar21 = uVar21 | 0x200;
      }
      else {
        (*pcVar11)(xRam000000011d4a4ab0,0x17fd,xRam000000011d4a4a90,xRam000000011d4a4a88,0x17fd,xRam000000011d4a4a80,1
                  );
        uVar21 = uVar21 | 0x200;
      }
    }
    uVar19 = 0;
    uVar23 = param_3 & 0x4000000;
    if ((param_3 >> 0x1a & 1) == 0) {
joined_r0x00011d4a2d48:
      if ((param_3 & 0x8000000) != 0) {
        if ((((*puRam000000011d4a4a70 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0)) &&
           (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
          (*pcVar11)(xRam000000011d4a4ab8,xRam000000011d4a4a88,0x1809,xRam000000011d4a4a80,1);
        }
        uVar19 = 1;
      }
code_r0x00011d4a2da4:
      if ((param_3 >> 0x1c & 1) != 0) {
        if ((*puRam000000011d4a4a70 >> 3 & 1) != 0) goto code_r0x00011d4a2bc0;
        uVar19 = uVar19 | 2;
      }
    }
    else if ((*puRam000000011d4a4a70 >> 3 & 1) == 0) {
      if ((param_3 & 0x8000000) != 0) {
code_r0x00011d4a3f80:
        uVar23 = 1;
        uVar19 = 1;
        goto code_r0x00011d4a2da4;
      }
      if ((param_3 >> 0x1c & 1) == 0) {
code_r0x00011d4a4054:
        uVar23 = 1;
      }
      else {
        uVar23 = 1;
        uVar19 = 2;
      }
    }
    else {
      if ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0) {
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 == (code *)0x0) {
          uVar23 = 1;
        }
        else {
          (*pcVar11)(xRam000000011d4a4b18,xRam000000011d4a4a88,0x1803,xRam000000011d4a4a80,1);
          uVar23 = 1;
        }
        goto joined_r0x00011d4a2d48;
      }
      if ((param_3 & 0x8000000) != 0) goto code_r0x00011d4a3f80;
      if ((param_3 >> 0x1c & 1) == 0) goto code_r0x00011d4a4054;
      uVar23 = 1;
code_r0x00011d4a2bc0:
      if (((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) == 0) ||
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 == (code *)0x0)) {
        uVar19 = uVar19 | 2;
      }
      else {
        (*pcVar11)(xRam000000011d4a4ac0,xRam000000011d4a4a88,0x180f,xRam000000011d4a4a80,1);
        uVar19 = uVar19 | 2;
      }
    }
    if ((param_3 >> 0x10 & 1) != 0) {
      if ((((*puRam000000011d4a4a70 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) == 0)) ||
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 == (code *)0x0)) {
        uVar21 = uVar21 | 1;
      }
      else {
        (*pcVar11)(xRam000000011d4a4ac8,xRam000000011d4a4a88,0x1815,xRam000000011d4a4a80,1);
        uVar21 = uVar21 | 1;
      }
    }
    if ((param_3 >> 0x11 & 1) != 0) {
      if ((((*puRam000000011d4a4a70 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) == 0)) ||
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 == (code *)0x0)) {
        uVar21 = uVar21 | 2;
      }
      else {
        (*pcVar11)(xRam000000011d4a4ad0,xRam000000011d4a4a88,0x181b,xRam000000011d4a4a80,1);
        uVar21 = uVar21 | 2;
      }
    }
    uVar22 = uVar21;
    if ((param_3 >> 0x12 & 1) == 0) {
joined_r0x00011d4a2e2c:
      if ((param_3 & 0x80000) != 0) {
        if ((((*puRam000000011d4a4a70 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) == 0)) ||
           (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 == (code *)0x0)) {
code_r0x00011d4a2e54:
          uVar22 = uVar22 | 8;
        }
        else {
          (*pcVar11)(xRam000000011d4a4b00,xRam000000011d4a4a88,0x184f,xRam000000011d4a4a80,1);
          uVar22 = uVar22 | 8;
        }
      }
      if ((param_3 >> 0x14 & 1) != 0) {
        if ((*puRam000000011d4a4a70 >> 3 & 1) != 0) {
code_r0x00011d4a2e70:
          if (((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0) &&
             (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
            (*pcVar11)(xRam000000011d4a4b08,xRam000000011d4a4a88,0x1855,xRam000000011d4a4a80,1);
            uVar22 = uVar22 | 0x10;
            goto joined_r0x00011d4a2e84;
          }
        }
        uVar22 = uVar22 | 0x10;
      }
    }
    else {
      if ((((*puRam000000011d4a4a70 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0)) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d4a4ad8,xRam000000011d4a4a88,0x1821,xRam000000011d4a4a80,1);
      }
      puVar18 = puRam000000011d4a4af0;
      uVar22 = uVar21 | 4;
      if (pcVar16[0x198] == '\0') goto joined_r0x00011d4a2e2c;
      if (*(int8 *)(pcVar16 + 0x1a0) != 0) {
        iVar10 = func_0x00011dae3630(1,acStack_6,puRam000000011d4a4af0);
        if (iVar10 != 0) {
          if ((*puRam000000011d4a4a70 & 1) == 0) {
            return 2;
          }
          if ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0) {
            return 2;
          }
          pcVar11 = (code *)func_0x00011ca368dc();
          if (pcVar11 == (code *)0x0) {
            return 2;
          }
          xVar14 = 0x182c;
          goto code_r0x00011d4a2cd0;
        }
        func_0x00011ca36d34(*pxRam000000011d4a4ae8);
        iVar12 = 0;
        do {
          *(uint4 *)(*(int8 *)(pcVar16 + 0x1a0) + iVar12) =
               *(int4 *)(*(int8 *)(pcVar16 + 0x1a0) + iVar12) + (uint4)*puVar18;
          iVar12 = iVar12 + 4;
          puVar18 = puVar18 + 1;
        } while (iVar12 != 0x800);
        if (acStack_6[0] == '\x01') {
          **(xunknown1 **)(pcVar16 + 0x1d0) = 1;
        }
        func_0x00011ca372f4(*pxRam000000011d4a4ae8);
        goto joined_r0x00011d4a2e2c;
      }
      if ((*puRam000000011d4a4a70 >> 3 & 1) != 0) {
        if ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0) {
          pcVar11 = (code *)func_0x00011ca368dc();
          if (pcVar11 != (code *)0x0) {
            (*pcVar11)(xRam000000011d4a4ae0,xRam000000011d4a4a88,0x1828,xRam000000011d4a4a80,1);
          }
          goto joined_r0x00011d4a2e2c;
        }
        if ((param_3 & 0x80000) != 0) goto code_r0x00011d4a2e54;
        if ((param_3 >> 0x14 & 1) == 0) goto joined_r0x00011d4a2e84;
        goto code_r0x00011d4a2e70;
      }
      if ((param_3 & 0x80000) != 0) goto code_r0x00011d4a2e54;
      if ((param_3 >> 0x14 & 1) != 0) {
        uVar22 = uVar21 | 0x14;
      }
    }
joined_r0x00011d4a2e84:
    if ((param_3 >> 0x15 & 1) != 0) {
      if ((((*puRam000000011d4a4a70 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) == 0)) ||
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 == (code *)0x0)) {
        uVar22 = uVar22 | 0x20;
      }
      else {
        (*pcVar11)(xRam000000011d4a4b10,xRam000000011d4a4a88,0x185b,xRam000000011d4a4a80,1);
        uVar22 = uVar22 | 0x20;
      }
    }
    if ((param_3 >> 0x1d & 1) == 0) {
code_r0x00011d4a39d4:
      if ((param_3 & 0x40000000) == 0) goto code_r0x00011d4a36f0;
      if ((((*puRam000000011d4a4a70 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0)) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d4a4b40,xRam000000011d4a4a88,0x1879,xRam000000011d4a4a80,1);
      }
    }
    else {
      uVar19 = uVar19 | 4;
      if ((*puRam000000011d4a4a70 >> 3 & 1) == 0) {
code_r0x00011d4a3ebc:
        if (*(int8 *)(pcVar16 + 0x140) == 0) {
          if (((*puRam000000011d4a4a70 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) == 0))
          goto joined_r0x00011d4a3ed4;
          pcVar11 = (code *)func_0x00011ca368dc();
          if (pcVar11 != (code *)0x0) {
            (*pcVar11)(xRam000000011d4a4b28,xRam000000011d4a4a88,0x1865,xRam000000011d4a4a80,1);
          }
        }
        else {
code_r0x00011d4a2ee4:
          iVar12 = iRam000000011d4a4b30;
          iVar10 = func_0x00011dae3fc0(1,iRam000000011d4a4b30);
          if (iVar10 != 0) {
            if ((*puRam000000011d4a4a70 & 1) == 0) {
              return 2;
            }
            if ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0) {
              return 2;
            }
            pcVar11 = (code *)func_0x00011ca368dc();
            if (pcVar11 == (code *)0x0) {
              return 2;
            }
            xVar14 = 0x1869;
            goto code_r0x00011d4a2cd0;
          }
          func_0x00011ca36d34(*pxRam000000011d4a4b38);
          iVar13 = 0;
          do {
            *(int4 *)(*(int8 *)(pcVar16 + 0x140) + iVar13) =
                 *(int4 *)(*(int8 *)(pcVar16 + 0x140) + iVar13) + *(int4 *)(iVar13 + iVar12);
            if ((*(xunknown1 **)(pcVar16 + 0x170) != (xunknown1 *)0x0) && (*(int4 *)(iVar13 + iVar12) == -1)) {
              **(xunknown1 **)(pcVar16 + 0x170) = 1;
            }
            iVar13 = iVar13 + 4;
          } while (iVar13 != 0x4000);
          func_0x00011ca372f4(*pxRam000000011d4a4b38);
        }
        goto code_r0x00011d4a39d4;
      }
      if ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0) {
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 != (code *)0x0) {
          (*pcVar11)(xRam000000011d4a4b20,xRam000000011d4a4a88,0x1861,xRam000000011d4a4a80,1);
        }
        goto code_r0x00011d4a3ebc;
      }
      if (*(int8 *)(pcVar16 + 0x140) != 0) goto code_r0x00011d4a2ee4;
joined_r0x00011d4a3ed4:
      if ((param_3 & 0x40000000) == 0) goto code_r0x00011d4a36f0;
    }
    uVar19 = uVar19 | 8;
    iVar10 = func_0x00011dadca90(1,&cStack_4);
    puVar20 = puRam000000011d4a4b50;
    if (iVar10 != 0) {
      if ((*puRam000000011d4a4a70 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar11 = (code *)func_0x00011ca368dc();
      if (pcVar11 == (code *)0x0) {
        return 2;
      }
      xVar14 = 0x187d;
      goto code_r0x00011d4a2cd0;
    }
    if (pcVar16[0x199] == '\0') goto code_r0x00011d4a36f0;
    if (*(int8 *)(pcVar16 + 0x1b0) == 0) {
      if ((*puRam000000011d4a4a70 >> 3 & 1) == 0) goto code_r0x00011d4a4280;
      if ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0) {
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 != (code *)0x0) {
          (*pcVar11)(xRam000000011d4a4b48,xRam000000011d4a4a88,0x1883,xRam000000011d4a4a80,1);
        }
        goto code_r0x00011d4a4280;
      }
      if (*(int8 *)(pcVar16 + 0x1b8) == 0) goto code_r0x00011d4a47f4;
code_r0x00011d4a41b4:
      puVar20 = puRam000000011d4a4b68;
      iVar10 = func_0x00011dae3d00(1,0,puRam000000011d4a4b68);
      if (iVar10 != 0) {
        if ((*puRam000000011d4a4a70 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 == (code *)0x0) {
          return 2;
        }
        xVar14 = 0x1898;
        goto code_r0x00011d4a2cd0;
      }
      func_0x00011ca36d34(*pxRam000000011d4a4b58);
      iVar12 = 0;
      do {
        *(uint8 *)(*(int8 *)(pcVar16 + 0x1b8) + iVar12) =
             *(int8 *)(*(int8 *)(pcVar16 + 0x1b8) + iVar12) + (uint8)*puVar20;
        iVar12 = iVar12 + 8;
        puVar20 = puVar20 + 1;
      } while (iVar12 != 0x800);
      if (cStack_3 == '\x01') {
        **(xunknown1 **)(pcVar16 + 0x1e8) = 1;
      }
      func_0x00011ca372f4(*pxRam000000011d4a4b58);
code_r0x00011d4a4294:
      if (*(int8 *)(pcVar16 + 0x1c0) != 0) goto code_r0x00011d4a429c;
      if (((*puRam000000011d4a4a70 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0)) {
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 != (code *)0x0) {
          (*pcVar11)(xRam000000011d4a4b70,xRam000000011d4a4a88,0x18a5,xRam000000011d4a4a80,1);
        }
        goto code_r0x00011d4a4958;
      }
code_r0x00011d4a46a0:
      if (*(int8 *)(pcVar16 + 0x1c8) == 0) goto code_r0x00011d4a36f0;
    }
    else {
      iVar10 = func_0x00011dae3d00(1,3,puRam000000011d4a4b50);
      if (iVar10 != 0) {
        if ((*puRam000000011d4a4a70 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 == (code *)0x0) {
          return 2;
        }
        xVar14 = 0x1887;
        goto code_r0x00011d4a2cd0;
      }
      func_0x00011ca36d34(*pxRam000000011d4a4b58);
      iVar12 = 0;
      do {
        *(uint8 *)(*(int8 *)(pcVar16 + 0x1b0) + iVar12) =
             *(int8 *)(*(int8 *)(pcVar16 + 0x1b0) + iVar12) + (uint8)*puVar20;
        iVar12 = iVar12 + 8;
        puVar20 = puVar20 + 1;
      } while (iVar12 != 0x8000);
      if (cStack_4 == '\x01') {
        **(xunknown1 **)(pcVar16 + 0x1e0) = 1;
      }
      func_0x00011ca372f4(*pxRam000000011d4a4b58);
code_r0x00011d4a4280:
      if (*(int8 *)(pcVar16 + 0x1b8) != 0) goto code_r0x00011d4a41b4;
      if ((*puRam000000011d4a4a70 >> 3 & 1) == 0) goto code_r0x00011d4a4294;
      if ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) != 0) {
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 != (code *)0x0) {
          (*pcVar11)(xRam000000011d4a4b60,xRam000000011d4a4a88,0x1894,xRam000000011d4a4a80,1);
        }
        goto code_r0x00011d4a4294;
      }
code_r0x00011d4a47f4:
      if (*(int8 *)(pcVar16 + 0x1c0) == 0) goto code_r0x00011d4a46a0;
code_r0x00011d4a429c:
      puVar20 = puRam000000011d4a4b78;
      iVar10 = func_0x00011dae3d00(1,1,puRam000000011d4a4b78);
      if (iVar10 != 0) {
        if ((*puRam000000011d4a4a70 & 1) == 0) {
          return 2;
        }
        if ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0) {
          return 2;
        }
        pcVar11 = (code *)func_0x00011ca368dc();
        if (pcVar11 == (code *)0x0) {
          return 2;
        }
        xVar14 = 0x18a9;
        goto code_r0x00011d4a2cd0;
      }
      func_0x00011ca36d34(*pxRam000000011d4a4b58);
      iVar12 = 0;
      do {
        *(uint8 *)(*(int8 *)(pcVar16 + 0x1c0) + iVar12) =
             *(int8 *)(*(int8 *)(pcVar16 + 0x1c0) + iVar12) + (uint8)*puVar20;
        iVar12 = iVar12 + 8;
        puVar20 = puVar20 + 1;
      } while (iVar12 != 0x800);
      if (cStack_2 == '\x01') {
        **(xunknown1 **)(pcVar16 + 0x1f0) = 1;
      }
      func_0x00011ca372f4(*pxRam000000011d4a4b58);
code_r0x00011d4a4958:
      if (*(int8 *)(pcVar16 + 0x1c8) == 0) {
        if ((((*puRam000000011d4a4a70 >> 3 & 1) == 0) || ((*(uint2 *)*pxRam000000011d4a4a78 >> 3 & 1) == 0)) ||
           (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 == (code *)0x0)) goto code_r0x00011d4a36f0;
        xVar15 = 1;
        xVar14 = 0x18b6;
        goto code_r0x00011d4a463c;
      }
    }
    puVar20 = puRam000000011d4a4b88;
    iVar10 = func_0x00011dae3d00(1,2,puRam000000011d4a4b88);
    if (iVar10 != 0) {
      if ((*puRam000000011d4a4a70 & 1) == 0) {
        return 2;
      }
      if ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) == 0) {
        return 2;
      }
      pcVar11 = (code *)func_0x00011ca368dc();
      if (pcVar11 == (code *)0x0) {
        return 2;
      }
      xVar14 = 0x18ba;
code_r0x00011d4a2cd0:
      (*pcVar11)(xRam000000011d4a4af8,xVar14,xRam000000011d4a4a90,xRam000000011d4a4a88,xVar14,xRam000000011d4a4a80,
                 iVar10);
      return 2;
    }
    func_0x00011ca36d34(*pxRam000000011d4a4b58);
    iVar12 = 0;
    do {
      *(uint8 *)(*(int8 *)(pcVar16 + 0x1c8) + iVar12) =
           *(int8 *)(*(int8 *)(pcVar16 + 0x1c8) + iVar12) + (uint8)*puVar20;
      iVar12 = iVar12 + 8;
      puVar20 = puVar20 + 1;
    } while (iVar12 != 0x800);
  }
  if (cStack_1 == '\x01') {
    **(xunknown1 **)(pcVar16 + 0x1f8) = 1;
  }
  func_0x00011ca372f4(*pxRam000000011d4a4b58);
code_r0x00011d4a36f0:
  if ((param_3 & 0x40004) != 0) {
    iVar10 = func_0x00011d49d320(uVar17 & 0xffffffff,0);
    if (iVar10 != 0) {
      if ((((*puRam000000011d4a4a70 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) != 0)) &&
         (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)) {
        (*pcVar11)(xRam000000011d4a4b90,0x1920,xRam000000011d4a4a90,xRam000000011d4a4a88,0x1920,xRam000000011d4a4a80,
                   (int8)*(int2 *)(iRam000000011d4a4a68 + uVar17 * 0x2d0 + 4));
      }
      return 4;
    }
    iVar10 = func_0x00011d417a80(uVar17 & 0xffffffff);
    if (((iVar10 != 0) && ((*puRam000000011d4a4a70 & 1) != 0)) &&
       (((*(uint2 *)*pxRam000000011d4a4a78 >> 2 & 1) != 0 &&
        (pcVar11 = (code *)func_0x00011ca368dc(), pcVar11 != (code *)0x0)))) {
      (*pcVar11)(xRam000000011d4a4b98,0x1928,xRam000000011d4a4a90,xRam000000011d4a4a88,0x1928,xRam000000011d4a4a80,
                 param_2);
    }
  }
  uVar21 = pcVar16[4] != '\0' | 2;
  if (pcVar16[5] == '\0') {
    uVar21 = (uint4)(pcVar16[4] != '\0');
  }
  uVar5 = (uint4)(pcVar16[6] != '\0') << 2;
  uVar3 = uVar5 | 8;
  if (pcVar16[7] == '\0') {
    uVar3 = uVar5;
  }
  uVar6 = (uint4)(pcVar16[8] != '\0') << 4;
  uVar5 = uVar6 | 0x20;
  if (pcVar16[9] == '\0') {
    uVar5 = uVar6;
  }
  uVar7 = (uint4)(pcVar16[10] != '\0') << 6;
  uVar6 = uVar7 | 0x80;
  if (pcVar16[0xb] == '\0') {
    uVar6 = uVar7;
  }
  uVar8 = (uint4)(pcVar16[0xc] != '\0') << 8;
  uVar7 = uVar8 | 0x200;
  if (pcVar16[0xd] == '\0') {
    uVar7 = uVar8;
  }
  uVar22 = (uVar5 | uVar6 | uVar21 | uVar3 | uVar7) & uVar22;
  if (uVar22 != 0) {
    func_0x00011d40b260(uVar17 & 0xffffffff,0x19,uVar22);
  }
  uVar1 = *pcVar16 != '\0' | 2;
  if (pcVar16[1] == '\0') {
    uVar1 = *pcVar16 != '\0';
  }
  uVar4 = (pcVar16[2] != '\0') << 2;
  uVar2 = uVar4 | 8;
  if (pcVar16[3] == '\0') {
    uVar2 = uVar4;
  }
  uVar19 = (uVar1 | uVar2) & uVar19;
  if (uVar19 != 0) {
    func_0x00011d40b260(uVar17 & 0xffffffff,0x1b,uVar19);
  }
  if ((pcVar16[0xe] != '\0') && (uVar23 != 0)) {
    func_0x00011d40b260(uVar17 & 0xffffffff,0x1a,1);
  }
  return 0;
}
