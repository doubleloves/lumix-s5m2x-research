
xunknown4 F_DDECF0(void)

{
  int2 iVar1;
  char *pcVar2;
  char cVar3;
  int4 iVar4;
  int4 iVar5;
  xunknown8 xVar6;
  code *pcVar7;
  xunknown8 *pxVar8;
  int8 unaff_x19;
  xunknown4 *unaff_x20;
  xunknown4 unaff_w21;
  int8 unaff_x22;
  xunknown4 unaff_w23;
  int4 unaff_w24;
  int8 unaff_x25;
  int8 unaff_x26;
  xunknown4 unaff_w28;
  xunknown8 in_stack_00000070;
  int4 in_stack_00000088;
  xunknown8 xStack00000000000000c8;
  xunknown8 xStack00000000000000f8;
  xunknown8 in_stack_00000100;
  xunknown4 in_stack_00000108;
  
  func_0x00011ca37134(0,xRam000000011d81cd98,0x2b7,xRam000000011d81cd90,xRam000000011d81cb98);
  func_0x00011da31390(unaff_w23,unaff_w24 + -1);
  func_0x00011da31390(unaff_w23,unaff_w24);
  func_0x00011da349f0(7);
  if (unaff_x20 != (xunknown4 *)0x0) {
    func_0x00011da340a0(0xf,0xffffffff);
    pxVar8 = (xunknown8 *)0x0;
    if (*pcRam000000011d81cea8 != '\0') {
      xStack00000000000000f8._4_4_ = xStack00000000000000f8._4_4_ & 0xffffff00;
      pxVar8 = &xStack00000000000000f8;
      xStack00000000000000f8._0_4_ = *unaff_x20;
      in_stack_00000100 = 0;
      in_stack_00000108 = unaff_x20[0x265];
    }
    iVar4 = func_0x00011d844b30(0,*(xunknown2 *)(unaff_x20 + 2),(int8)&xStack00000000000000c8 + 1,unaff_x20 + 0x276,0,
                                pxVar8);
    if (xStack00000000000000c8._1_1_ == '\0') {
      func_0x00011d846360(0,0);
    }
    func_0x00011da349f0(0xf);
    if (iVar4 != 0) {
      if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
             (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) &&
            ((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          if (iVar4 == 1) {
            xVar6 = xRam000000011d81cba0;
          }
          else if (iVar4 == 2) {
            xVar6 = xRam000000011d81cb98;
          }
          else if (iVar4 == 3) {
            xVar6 = xRam000000011d81cba8;
          }
          else if (iVar4 == 4) {
            xVar6 = xRam000000011d81cbb0;
          }
          else if (iVar4 == 5) {
            xVar6 = xRam000000011d81cbb8;
          }
          else if (iVar4 == 6) {
            xVar6 = xRam000000011d81cbc0;
          }
          else if (iVar4 == 7) {
            xVar6 = xRam000000011d81cbc8;
          }
          else if (iVar4 == 8) {
            xVar6 = xRam000000011d81cbd0;
          }
          else if (iVar4 == 9) {
            xVar6 = xRam000000011d81cbd8;
          }
          else if (iVar4 == 10) {
            xVar6 = xRam000000011d81cbe0;
          }
          else if (iVar4 == 0xb) {
            xVar6 = xRam000000011d81cbe8;
          }
          else if (iVar4 == 0xc) {
            xVar6 = xRam000000011d81cbf0;
          }
          else if (iVar4 == 0xd) {
            xVar6 = xRam000000011d81cbf8;
          }
          else if (iVar4 == 0xe) {
            xVar6 = xRam000000011d81cc00;
          }
          else if (iVar4 == 0xf) {
            xVar6 = xRam000000011d81cc08;
          }
          else if (iVar4 == 0x10) {
            xVar6 = xRam000000011d81cc10;
          }
          else if (iVar4 == 0x11) {
            xVar6 = xRam000000011d81cc18;
          }
          else if (iVar4 == 0x12) {
            xVar6 = xRam000000011d81cc20;
          }
          else if (iVar4 == 0x13) {
            xVar6 = xRam000000011d81cc28;
          }
          else if (iVar4 == 0x14) {
            xVar6 = xRam000000011d81cc30;
          }
          else if (iVar4 == 0x15) {
            xVar6 = xRam000000011d81cc38;
          }
          else if (iVar4 == 0x16) {
            xVar6 = xRam000000011d81cc40;
          }
          else if (iVar4 == 0x17) {
            xVar6 = xRam000000011d81cc48;
          }
          else if (iVar4 == 0x18) {
            xVar6 = xRam000000011d81cc50;
          }
          else if (iVar4 == 0x19) {
            xVar6 = xRam000000011d81cc58;
          }
          else if (iVar4 == 0x1a) {
            xVar6 = xRam000000011d81cc60;
          }
          else if (iVar4 == 0x1b) {
            xVar6 = xRam000000011d81cc68;
          }
          else if (iVar4 == 0x1c) {
            xVar6 = xRam000000011d81cc70;
          }
          else if (iVar4 == 0x1d) {
            xVar6 = xRam000000011d81cc78;
          }
          else if (iVar4 == 0x1e) {
            xVar6 = xRam000000011d81cc80;
          }
          else if (iVar4 == 0x1f) {
            xVar6 = xRam000000011d81cc88;
          }
          else if (iVar4 == 0x20) {
            xVar6 = xRam000000011d81cc90;
          }
          else if (iVar4 == 0x21) {
            xVar6 = xRam000000011d81cc98;
          }
          else if (iVar4 == 0x22) {
            xVar6 = xRam000000011d81cca0;
          }
          else if (iVar4 == 0x23) {
            xVar6 = xRam000000011d81cca8;
          }
          else if (iVar4 == 0x24) {
            xVar6 = xRam000000011d81ccb0;
          }
          else if (iVar4 == 0x25) {
            xVar6 = xRam000000011d81ccb8;
          }
          else if (iVar4 == 0x26) {
            xVar6 = xRam000000011d81ccc0;
          }
          else if (iVar4 == 0x27) {
            xVar6 = xRam000000011d81ccc8;
          }
          else if (iVar4 == 0x28) {
            xVar6 = xRam000000011d81ccd0;
          }
          else if (iVar4 == 0x29) {
            xVar6 = xRam000000011d81ccd8;
          }
          else if (iVar4 == 0x2a) {
            xVar6 = xRam000000011d81cce0;
          }
          else if (iVar4 == 0x2b) {
            xVar6 = xRam000000011d81cce8;
          }
          else if (iVar4 == 0x2c) {
            xVar6 = xRam000000011d81ccf0;
          }
          else if (iVar4 == 0x2d) {
            xVar6 = xRam000000011d81ccf8;
          }
          else if (iVar4 == 0x2e) {
            xVar6 = xRam000000011d81cd00;
          }
          else if (iVar4 == 0x2f) {
            xVar6 = xRam000000011d81cd08;
          }
          else if (iVar4 == 0x30) {
            xVar6 = xRam000000011d81cd10;
          }
          else if (iVar4 == 0x31) {
            xVar6 = xRam000000011d81cd18;
          }
          else if (iVar4 == 0x32) {
            xVar6 = xRam000000011d81cd20;
          }
          else if (iVar4 == 0x33) {
            xVar6 = xRam000000011d81cd28;
          }
          else {
            xVar6 = xRam000000011d81cd30;
            if (iVar4 != 0x34) {
              xVar6 = xRam000000011d81caf8;
            }
          }
          (*pcVar7)(xRam000000011d81d070,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                    xRam000000011d81cd70,0x6d1,xVar6,*(xunknown2 *)(unaff_x20 + 2));
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      if (iVar4 == 1) {
        xVar6 = xRam000000011d81cba0;
      }
      else if (iVar4 == 2) {
        xVar6 = xRam000000011d81cb98;
      }
      else if (iVar4 == 3) {
        xVar6 = xRam000000011d81cba8;
      }
      else if (iVar4 == 4) {
        xVar6 = xRam000000011d81cbb0;
      }
      else if (iVar4 == 5) {
        xVar6 = xRam000000011d81cbb8;
      }
      else if (iVar4 == 6) {
        xVar6 = xRam000000011d81cbc0;
      }
      else if (iVar4 == 7) {
        xVar6 = xRam000000011d81cbc8;
      }
      else if (iVar4 == 8) {
        xVar6 = xRam000000011d81cbd0;
      }
      else if (iVar4 == 9) {
        xVar6 = xRam000000011d81cbd8;
      }
      else if (iVar4 == 10) {
        xVar6 = xRam000000011d81cbe0;
      }
      else if (iVar4 == 0xb) {
        xVar6 = xRam000000011d81cbe8;
      }
      else if (iVar4 == 0xc) {
        xVar6 = xRam000000011d81cbf0;
      }
      else if (iVar4 == 0xd) {
        xVar6 = xRam000000011d81cbf8;
      }
      else if (iVar4 == 0xe) {
        xVar6 = xRam000000011d81cc00;
      }
      else if (iVar4 == 0xf) {
        xVar6 = xRam000000011d81cc08;
      }
      else if (iVar4 == 0x10) {
        xVar6 = xRam000000011d81cc10;
      }
      else if (iVar4 == 0x11) {
        xVar6 = xRam000000011d81cc18;
      }
      else if (iVar4 == 0x12) {
        xVar6 = xRam000000011d81cc20;
      }
      else if (iVar4 == 0x13) {
        xVar6 = xRam000000011d81cc28;
      }
      else if (iVar4 == 0x14) {
        xVar6 = xRam000000011d81cc30;
      }
      else if (iVar4 == 0x15) {
        xVar6 = xRam000000011d81cc38;
      }
      else if (iVar4 == 0x16) {
        xVar6 = xRam000000011d81cc40;
      }
      else if (iVar4 == 0x17) {
        xVar6 = xRam000000011d81cc48;
      }
      else if (iVar4 == 0x18) {
        xVar6 = xRam000000011d81cc50;
      }
      else if (iVar4 == 0x19) {
        xVar6 = xRam000000011d81cc58;
      }
      else if (iVar4 == 0x1a) {
        xVar6 = xRam000000011d81cc60;
      }
      else if (iVar4 == 0x1b) {
        xVar6 = xRam000000011d81cc68;
      }
      else if (iVar4 == 0x1c) {
        xVar6 = xRam000000011d81cc70;
      }
      else if (iVar4 == 0x1d) {
        xVar6 = xRam000000011d81cc78;
      }
      else if (iVar4 == 0x1e) {
        xVar6 = xRam000000011d81cc80;
      }
      else if (iVar4 == 0x1f) {
        xVar6 = xRam000000011d81cc88;
      }
      else if (iVar4 == 0x20) {
        xVar6 = xRam000000011d81cc90;
      }
      else if (iVar4 == 0x21) {
        xVar6 = xRam000000011d81cc98;
      }
      else if (iVar4 == 0x22) {
        xVar6 = xRam000000011d81cca0;
      }
      else if (iVar4 == 0x23) {
        xVar6 = xRam000000011d81cca8;
      }
      else if (iVar4 == 0x24) {
        xVar6 = xRam000000011d81ccb0;
      }
      else if (iVar4 == 0x25) {
        xVar6 = xRam000000011d81ccb8;
      }
      else if (iVar4 == 0x26) {
        xVar6 = xRam000000011d81ccc0;
      }
      else if (iVar4 == 0x27) {
        xVar6 = xRam000000011d81ccc8;
      }
      else if (iVar4 == 0x28) {
        xVar6 = xRam000000011d81ccd0;
      }
      else if (iVar4 == 0x29) {
        xVar6 = xRam000000011d81ccd8;
      }
      else if (iVar4 == 0x2a) {
        xVar6 = xRam000000011d81cce0;
      }
      else if (iVar4 == 0x2b) {
        xVar6 = xRam000000011d81cce8;
      }
      else if (iVar4 == 0x2c) {
        xVar6 = xRam000000011d81ccf0;
      }
      else if (iVar4 == 0x2d) {
        xVar6 = xRam000000011d81ccf8;
      }
      else if (iVar4 == 0x2e) {
        xVar6 = xRam000000011d81cd00;
      }
      else if (iVar4 == 0x2f) {
        xVar6 = xRam000000011d81cd08;
      }
      else if (iVar4 == 0x30) {
        xVar6 = xRam000000011d81cd10;
      }
      else if (iVar4 == 0x31) {
        xVar6 = xRam000000011d81cd18;
      }
      else if (iVar4 == 0x32) {
        xVar6 = xRam000000011d81cd20;
      }
      else if (iVar4 == 0x33) {
        xVar6 = xRam000000011d81cd28;
      }
      else {
        xVar6 = xRam000000011d81cd30;
        if (iVar4 != 0x34) {
          xVar6 = xRam000000011d81caf8;
        }
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x6d1,xRam000000011d81d078,xVar6,*(xunknown2 *)(unaff_x20 + 2));
    }
    if (xStack00000000000000c8._1_1_ == '\0') {
      func_0x00011d7ffeb0(*(int8 *)(unaff_x20 + 0xc6) + 0xbdc,0);
      *piRam000000011d81cdb8 = 0;
      *pxRam000000011d81cf40 = 0;
      *puRam000000011d81cf30 = 0;
      *pxRam000000011d81d080 = 0;
      *pxRam000000011d81d088 = 0;
      *pxRam000000011d81cde0 = 0;
      if (*pcRam000000011d81cea8 != '\0') {
        *pcRam000000011d81cea8 = '\0';
      }
      pcVar2 = pcRam000000011d81ce68;
      if (*pcRam000000011d81ce68 != '\0') {
        func_0x00011daf0850(4,0);
        *pcVar2 = '\0';
      }
      if (in_stack_00000088 == 0) {
        func_0x00011d7fdcc0(1);
        func_0x00011d7fdd00(1);
      }
      iVar4 = func_0x00011d729a90(in_stack_00000070._4_4_);
      if (iVar4 != 0) {
        if ((*(uint2 *)*pxRam000000011d81cd50 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
              (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) &&
             (((*(uint2 *)*pxRam000000011d81cd50 >> 1 & 1) != 0 &&
              (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
            if (iVar4 == 1) {
              xVar6 = xRam000000011d81cba0;
            }
            else if (iVar4 == 2) {
              xVar6 = xRam000000011d81cb98;
            }
            else if (iVar4 == 3) {
              xVar6 = xRam000000011d81cba8;
            }
            else if (iVar4 == 4) {
              xVar6 = xRam000000011d81cbb0;
            }
            else if (iVar4 == 5) {
              xVar6 = xRam000000011d81cbb8;
            }
            else if (iVar4 == 6) {
              xVar6 = xRam000000011d81cbc0;
            }
            else if (iVar4 == 7) {
              xVar6 = xRam000000011d81cbc8;
            }
            else if (iVar4 == 8) {
              xVar6 = xRam000000011d81cbd0;
            }
            else if (iVar4 == 9) {
              xVar6 = xRam000000011d81cbd8;
            }
            else if (iVar4 == 10) {
              xVar6 = xRam000000011d81cbe0;
            }
            else if (iVar4 == 0xb) {
              xVar6 = xRam000000011d81cbe8;
            }
            else if (iVar4 == 0xc) {
              xVar6 = xRam000000011d81cbf0;
            }
            else if (iVar4 == 0xd) {
              xVar6 = xRam000000011d81cbf8;
            }
            else if (iVar4 == 0xe) {
              xVar6 = xRam000000011d81cc00;
            }
            else if (iVar4 == 0xf) {
              xVar6 = xRam000000011d81cc08;
            }
            else if (iVar4 == 0x10) {
              xVar6 = xRam000000011d81cc10;
            }
            else if (iVar4 == 0x11) {
              xVar6 = xRam000000011d81cc18;
            }
            else if (iVar4 == 0x12) {
              xVar6 = xRam000000011d81cc20;
            }
            else if (iVar4 == 0x13) {
              xVar6 = xRam000000011d81cc28;
            }
            else if (iVar4 == 0x14) {
              xVar6 = xRam000000011d81cc30;
            }
            else if (iVar4 == 0x15) {
              xVar6 = xRam000000011d81cc38;
            }
            else if (iVar4 == 0x16) {
              xVar6 = xRam000000011d81cc40;
            }
            else if (iVar4 == 0x17) {
              xVar6 = xRam000000011d81cc48;
            }
            else if (iVar4 == 0x18) {
              xVar6 = xRam000000011d81cc50;
            }
            else if (iVar4 == 0x19) {
              xVar6 = xRam000000011d81cc58;
            }
            else if (iVar4 == 0x1a) {
              xVar6 = xRam000000011d81cc60;
            }
            else if (iVar4 == 0x1b) {
              xVar6 = xRam000000011d81cc68;
            }
            else if (iVar4 == 0x1c) {
              xVar6 = xRam000000011d81cc70;
            }
            else if (iVar4 == 0x1d) {
              xVar6 = xRam000000011d81cc78;
            }
            else if (iVar4 == 0x1e) {
              xVar6 = xRam000000011d81cc80;
            }
            else if (iVar4 == 0x1f) {
              xVar6 = xRam000000011d81cc88;
            }
            else if (iVar4 == 0x20) {
              xVar6 = xRam000000011d81cc90;
            }
            else if (iVar4 == 0x21) {
              xVar6 = xRam000000011d81cc98;
            }
            else if (iVar4 == 0x22) {
              xVar6 = xRam000000011d81cca0;
            }
            else if (iVar4 == 0x23) {
              xVar6 = xRam000000011d81cca8;
            }
            else if (iVar4 == 0x24) {
              xVar6 = xRam000000011d81ccb0;
            }
            else if (iVar4 == 0x25) {
              xVar6 = xRam000000011d81ccb8;
            }
            else if (iVar4 == 0x26) {
              xVar6 = xRam000000011d81ccc0;
            }
            else if (iVar4 == 0x27) {
              xVar6 = xRam000000011d81ccc8;
            }
            else if (iVar4 == 0x28) {
              xVar6 = xRam000000011d81ccd0;
            }
            else if (iVar4 == 0x29) {
              xVar6 = xRam000000011d81ccd8;
            }
            else if (iVar4 == 0x2a) {
              xVar6 = xRam000000011d81cce0;
            }
            else if (iVar4 == 0x2b) {
              xVar6 = xRam000000011d81cce8;
            }
            else if (iVar4 == 0x2c) {
              xVar6 = xRam000000011d81ccf0;
            }
            else if (iVar4 == 0x2d) {
              xVar6 = xRam000000011d81ccf8;
            }
            else if (iVar4 == 0x2e) {
              xVar6 = xRam000000011d81cd00;
            }
            else if (iVar4 == 0x2f) {
              xVar6 = xRam000000011d81cd08;
            }
            else if (iVar4 == 0x30) {
              xVar6 = xRam000000011d81cd10;
            }
            else if (iVar4 == 0x31) {
              xVar6 = xRam000000011d81cd18;
            }
            else if (iVar4 == 0x32) {
              xVar6 = xRam000000011d81cd20;
            }
            else if (iVar4 == 0x33) {
              xVar6 = xRam000000011d81cd28;
            }
            else {
              xVar6 = xRam000000011d81cd30;
              if (iVar4 != 0x34) {
                xVar6 = xRam000000011d81caf8;
              }
            }
            (*pcVar7)(xRam000000011d81cd80,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                      xRam000000011d81cd70,0x6ed,xVar6);
          }
          *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
        }
        if (iVar4 == 1) {
          xVar6 = xRam000000011d81cba0;
        }
        else if (iVar4 == 2) {
          xVar6 = xRam000000011d81cb98;
        }
        else if (iVar4 == 3) {
          xVar6 = xRam000000011d81cba8;
        }
        else if (iVar4 == 4) {
          xVar6 = xRam000000011d81cbb0;
        }
        else if (iVar4 == 5) {
          xVar6 = xRam000000011d81cbb8;
        }
        else if (iVar4 == 6) {
          xVar6 = xRam000000011d81cbc0;
        }
        else if (iVar4 == 7) {
          xVar6 = xRam000000011d81cbc8;
        }
        else if (iVar4 == 8) {
          xVar6 = xRam000000011d81cbd0;
        }
        else if (iVar4 == 9) {
          xVar6 = xRam000000011d81cbd8;
        }
        else if (iVar4 == 10) {
          xVar6 = xRam000000011d81cbe0;
        }
        else if (iVar4 == 0xb) {
          xVar6 = xRam000000011d81cbe8;
        }
        else if (iVar4 == 0xc) {
          xVar6 = xRam000000011d81cbf0;
        }
        else if (iVar4 == 0xd) {
          xVar6 = xRam000000011d81cbf8;
        }
        else if (iVar4 == 0xe) {
          xVar6 = xRam000000011d81cc00;
        }
        else if (iVar4 == 0xf) {
          xVar6 = xRam000000011d81cc08;
        }
        else if (iVar4 == 0x10) {
          xVar6 = xRam000000011d81cc10;
        }
        else if (iVar4 == 0x11) {
          xVar6 = xRam000000011d81cc18;
        }
        else if (iVar4 == 0x12) {
          xVar6 = xRam000000011d81cc20;
        }
        else if (iVar4 == 0x13) {
          xVar6 = xRam000000011d81cc28;
        }
        else if (iVar4 == 0x14) {
          xVar6 = xRam000000011d81cc30;
        }
        else if (iVar4 == 0x15) {
          xVar6 = xRam000000011d81cc38;
        }
        else if (iVar4 == 0x16) {
          xVar6 = xRam000000011d81cc40;
        }
        else if (iVar4 == 0x17) {
          xVar6 = xRam000000011d81cc48;
        }
        else if (iVar4 == 0x18) {
          xVar6 = xRam000000011d81cc50;
        }
        else if (iVar4 == 0x19) {
          xVar6 = xRam000000011d81cc58;
        }
        else if (iVar4 == 0x1a) {
          xVar6 = xRam000000011d81cc60;
        }
        else if (iVar4 == 0x1b) {
          xVar6 = xRam000000011d81cc68;
        }
        else if (iVar4 == 0x1c) {
          xVar6 = xRam000000011d81cc70;
        }
        else if (iVar4 == 0x1d) {
          xVar6 = xRam000000011d81cc78;
        }
        else if (iVar4 == 0x1e) {
          xVar6 = xRam000000011d81cc80;
        }
        else if (iVar4 == 0x1f) {
          xVar6 = xRam000000011d81cc88;
        }
        else if (iVar4 == 0x20) {
          xVar6 = xRam000000011d81cc90;
        }
        else if (iVar4 == 0x21) {
          xVar6 = xRam000000011d81cc98;
        }
        else if (iVar4 == 0x22) {
          xVar6 = xRam000000011d81cca0;
        }
        else if (iVar4 == 0x23) {
          xVar6 = xRam000000011d81cca8;
        }
        else if (iVar4 == 0x24) {
          xVar6 = xRam000000011d81ccb0;
        }
        else if (iVar4 == 0x25) {
          xVar6 = xRam000000011d81ccb8;
        }
        else if (iVar4 == 0x26) {
          xVar6 = xRam000000011d81ccc0;
        }
        else if (iVar4 == 0x27) {
          xVar6 = xRam000000011d81ccc8;
        }
        else if (iVar4 == 0x28) {
          xVar6 = xRam000000011d81ccd0;
        }
        else if (iVar4 == 0x29) {
          xVar6 = xRam000000011d81ccd8;
        }
        else if (iVar4 == 0x2a) {
          xVar6 = xRam000000011d81cce0;
        }
        else if (iVar4 == 0x2b) {
          xVar6 = xRam000000011d81cce8;
        }
        else if (iVar4 == 0x2c) {
          xVar6 = xRam000000011d81ccf0;
        }
        else if (iVar4 == 0x2d) {
          xVar6 = xRam000000011d81ccf8;
        }
        else if (iVar4 == 0x2e) {
          xVar6 = xRam000000011d81cd00;
        }
        else if (iVar4 == 0x2f) {
          xVar6 = xRam000000011d81cd08;
        }
        else if (iVar4 == 0x30) {
          xVar6 = xRam000000011d81cd10;
        }
        else if (iVar4 == 0x31) {
          xVar6 = xRam000000011d81cd18;
        }
        else if (iVar4 == 0x32) {
          xVar6 = xRam000000011d81cd20;
        }
        else if (iVar4 == 0x33) {
          xVar6 = xRam000000011d81cd28;
        }
        else {
          xVar6 = xRam000000011d81cd30;
          if (iVar4 != 0x34) {
            xVar6 = xRam000000011d81caf8;
          }
        }
        func_0x00011ca37134(0,xRam000000011d81cd98,0x6ed,xRam000000011d81cd90,xVar6);
      }
      cVar3 = func_0x00011d7429d0(unaff_x20[1]);
      if (cVar3 != '\0') {
        func_0x00011da35800(3);
      }
      func_0x00011da35800(1);
      *(xunknown4 *)(unaff_x19 + 0x10) = 8;
      func_0x00011d829ba0(in_stack_00000070._4_4_,0);
      cVar3 = *(char *)(unaff_x19 + 0x1c);
      goto joined_r0x00011d8009b8;
    }
  }
  *(xunknown4 *)(unaff_x19 + 0x10) = 8;
  func_0x00011d829ba0(in_stack_00000070._4_4_,0);
  cVar3 = *(char *)(unaff_x19 + 0x1c);
joined_r0x00011d8009b8:
  if (cVar3 != '\0') {
    func_0x00011da46840();
    iVar4 = func_0x00011da323f0(unaff_w28,0x80000000);
    if (iVar4 != 0) {
      pxVar8 = *(xunknown8 **)(unaff_x22 + 0xd50);
      if ((*(uint2 *)*pxVar8 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d81cd60 >> 1 & 1) != 0) &&
            (iVar5 = func_0x00011da31800(&xStack00000000000000f8), iVar5 == 0)) &&
           (((*(uint2 *)*pxVar8 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
          if (iVar4 == 1) {
            xVar6 = xRam000000011d81cba0;
          }
          else if (iVar4 == 2) {
            xVar6 = xRam000000011d81cb98;
          }
          else if (iVar4 == 3) {
            xVar6 = xRam000000011d81cba8;
          }
          else if (iVar4 == 4) {
            xVar6 = xRam000000011d81cbb0;
          }
          else if (iVar4 == 5) {
            xVar6 = xRam000000011d81cbb8;
          }
          else if (iVar4 == 6) {
            xVar6 = xRam000000011d81cbc0;
          }
          else if (iVar4 == 7) {
            xVar6 = xRam000000011d81cbc8;
          }
          else if (iVar4 == 8) {
            xVar6 = xRam000000011d81cbd0;
          }
          else if (iVar4 == 9) {
            xVar6 = xRam000000011d81cbd8;
          }
          else if (iVar4 == 10) {
            xVar6 = xRam000000011d81cbe0;
          }
          else if (iVar4 == 0xb) {
            xVar6 = xRam000000011d81cbe8;
          }
          else if (iVar4 == 0xc) {
            xVar6 = xRam000000011d81cbf0;
          }
          else if (iVar4 == 0xd) {
            xVar6 = xRam000000011d81cbf8;
          }
          else if (iVar4 == 0xe) {
            xVar6 = xRam000000011d81cc00;
          }
          else if (iVar4 == 0xf) {
            xVar6 = xRam000000011d81cc08;
          }
          else if (iVar4 == 0x10) {
            xVar6 = xRam000000011d81cc10;
          }
          else if (iVar4 == 0x11) {
            xVar6 = xRam000000011d81cc18;
          }
          else if (iVar4 == 0x12) {
            xVar6 = xRam000000011d81cc20;
          }
          else if (iVar4 == 0x13) {
            xVar6 = xRam000000011d81cc28;
          }
          else if (iVar4 == 0x14) {
            xVar6 = xRam000000011d81cc30;
          }
          else if (iVar4 == 0x15) {
            xVar6 = xRam000000011d81cc38;
          }
          else if (iVar4 == 0x16) {
            xVar6 = xRam000000011d81cc40;
          }
          else if (iVar4 == 0x17) {
            xVar6 = xRam000000011d81cc48;
          }
          else if (iVar4 == 0x18) {
            xVar6 = xRam000000011d81cc50;
          }
          else if (iVar4 == 0x19) {
            xVar6 = xRam000000011d81cc58;
          }
          else if (iVar4 == 0x1a) {
            xVar6 = xRam000000011d81cc60;
          }
          else if (iVar4 == 0x1b) {
            xVar6 = xRam000000011d81cc68;
          }
          else if (iVar4 == 0x1c) {
            xVar6 = xRam000000011d81cc70;
          }
          else if (iVar4 == 0x1d) {
            xVar6 = xRam000000011d81cc78;
          }
          else if (iVar4 == 0x1e) {
            xVar6 = xRam000000011d81cc80;
          }
          else if (iVar4 == 0x1f) {
            xVar6 = xRam000000011d81cc88;
          }
          else if (iVar4 == 0x20) {
            xVar6 = xRam000000011d81cc90;
          }
          else if (iVar4 == 0x21) {
            xVar6 = xRam000000011d81cc98;
          }
          else if (iVar4 == 0x22) {
            xVar6 = xRam000000011d81cca0;
          }
          else if (iVar4 == 0x23) {
            xVar6 = xRam000000011d81cca8;
          }
          else if (iVar4 == 0x24) {
            xVar6 = xRam000000011d81ccb0;
          }
          else if (iVar4 == 0x25) {
            xVar6 = xRam000000011d81ccb8;
          }
          else if (iVar4 == 0x26) {
            xVar6 = xRam000000011d81ccc0;
          }
          else if (iVar4 == 0x27) {
            xVar6 = xRam000000011d81ccc8;
          }
          else if (iVar4 == 0x28) {
            xVar6 = xRam000000011d81ccd0;
          }
          else if (iVar4 == 0x29) {
            xVar6 = xRam000000011d81ccd8;
          }
          else if (iVar4 == 0x2a) {
            xVar6 = xRam000000011d81cce0;
          }
          else if (iVar4 == 0x2b) {
            xVar6 = xRam000000011d81cce8;
          }
          else if (iVar4 == 0x2c) {
            xVar6 = xRam000000011d81ccf0;
          }
          else if (iVar4 == 0x2d) {
            xVar6 = xRam000000011d81ccf8;
          }
          else if (iVar4 == 0x2e) {
            xVar6 = xRam000000011d81cd00;
          }
          else if (iVar4 == 0x2f) {
            xVar6 = xRam000000011d81cd08;
          }
          else if (iVar4 == 0x30) {
            xVar6 = xRam000000011d81cd10;
          }
          else if (iVar4 == 0x31) {
            xVar6 = xRam000000011d81cd18;
          }
          else if (iVar4 == 0x32) {
            xVar6 = xRam000000011d81cd20;
          }
          else if (iVar4 == 0x33) {
            xVar6 = xRam000000011d81cd28;
          }
          else {
            xVar6 = xRam000000011d81cd30;
            if (iVar4 != 0x34) {
              xVar6 = xRam000000011d81caf8;
            }
          }
          (*pcVar7)(xRam000000011d81d090,CONCAT44(xStack00000000000000f8._4_4_,(xunknown4)xStack00000000000000f8),
                    xRam000000011d81cd70,0x708,xVar6);
        }
        *(int2 *)*pxRam000000011d81cd88 = *(int2 *)*pxRam000000011d81cd88 + 1;
      }
      if (iVar4 == 1) {
        xVar6 = xRam000000011d81cba0;
      }
      else if (iVar4 == 2) {
        xVar6 = xRam000000011d81cb98;
      }
      else if (iVar4 == 3) {
        xVar6 = xRam000000011d81cba8;
      }
      else if (iVar4 == 4) {
        xVar6 = xRam000000011d81cbb0;
      }
      else if (iVar4 == 5) {
        xVar6 = xRam000000011d81cbb8;
      }
      else if (iVar4 == 6) {
        xVar6 = xRam000000011d81cbc0;
      }
      else if (iVar4 == 7) {
        xVar6 = xRam000000011d81cbc8;
      }
      else if (iVar4 == 8) {
        xVar6 = xRam000000011d81cbd0;
      }
      else if (iVar4 == 9) {
        xVar6 = xRam000000011d81cbd8;
      }
      else if (iVar4 == 10) {
        xVar6 = xRam000000011d81cbe0;
      }
      else if (iVar4 == 0xb) {
        xVar6 = xRam000000011d81cbe8;
      }
      else if (iVar4 == 0xc) {
        xVar6 = xRam000000011d81cbf0;
      }
      else if (iVar4 == 0xd) {
        xVar6 = xRam000000011d81cbf8;
      }
      else if (iVar4 == 0xe) {
        xVar6 = xRam000000011d81cc00;
      }
      else if (iVar4 == 0xf) {
        xVar6 = xRam000000011d81cc08;
      }
      else if (iVar4 == 0x10) {
        xVar6 = xRam000000011d81cc10;
      }
      else if (iVar4 == 0x11) {
        xVar6 = xRam000000011d81cc18;
      }
      else if (iVar4 == 0x12) {
        xVar6 = xRam000000011d81cc20;
      }
      else if (iVar4 == 0x13) {
        xVar6 = xRam000000011d81cc28;
      }
      else if (iVar4 == 0x14) {
        xVar6 = xRam000000011d81cc30;
      }
      else if (iVar4 == 0x15) {
        xVar6 = xRam000000011d81cc38;
      }
      else if (iVar4 == 0x16) {
        xVar6 = xRam000000011d81cc40;
      }
      else if (iVar4 == 0x17) {
        xVar6 = xRam000000011d81cc48;
      }
      else if (iVar4 == 0x18) {
        xVar6 = xRam000000011d81cc50;
      }
      else if (iVar4 == 0x19) {
        xVar6 = xRam000000011d81cc58;
      }
      else if (iVar4 == 0x1a) {
        xVar6 = xRam000000011d81cc60;
      }
      else if (iVar4 == 0x1b) {
        xVar6 = xRam000000011d81cc68;
      }
      else if (iVar4 == 0x1c) {
        xVar6 = xRam000000011d81cc70;
      }
      else if (iVar4 == 0x1d) {
        xVar6 = xRam000000011d81cc78;
      }
      else if (iVar4 == 0x1e) {
        xVar6 = xRam000000011d81cc80;
      }
      else if (iVar4 == 0x1f) {
        xVar6 = xRam000000011d81cc88;
      }
      else if (iVar4 == 0x20) {
        xVar6 = xRam000000011d81cc90;
      }
      else if (iVar4 == 0x21) {
        xVar6 = xRam000000011d81cc98;
      }
      else if (iVar4 == 0x22) {
        xVar6 = xRam000000011d81cca0;
      }
      else if (iVar4 == 0x23) {
        xVar6 = xRam000000011d81cca8;
      }
      else if (iVar4 == 0x24) {
        xVar6 = xRam000000011d81ccb0;
      }
      else if (iVar4 == 0x25) {
        xVar6 = xRam000000011d81ccb8;
      }
      else if (iVar4 == 0x26) {
        xVar6 = xRam000000011d81ccc0;
      }
      else if (iVar4 == 0x27) {
        xVar6 = xRam000000011d81ccc8;
      }
      else if (iVar4 == 0x28) {
        xVar6 = xRam000000011d81ccd0;
      }
      else if (iVar4 == 0x29) {
        xVar6 = xRam000000011d81ccd8;
      }
      else if (iVar4 == 0x2a) {
        xVar6 = xRam000000011d81cce0;
      }
      else if (iVar4 == 0x2b) {
        xVar6 = xRam000000011d81cce8;
      }
      else if (iVar4 == 0x2c) {
        xVar6 = xRam000000011d81ccf0;
      }
      else if (iVar4 == 0x2d) {
        xVar6 = xRam000000011d81ccf8;
      }
      else if (iVar4 == 0x2e) {
        xVar6 = xRam000000011d81cd00;
      }
      else if (iVar4 == 0x2f) {
        xVar6 = xRam000000011d81cd08;
      }
      else if (iVar4 == 0x30) {
        xVar6 = xRam000000011d81cd10;
      }
      else if (iVar4 == 0x31) {
        xVar6 = xRam000000011d81cd18;
      }
      else if (iVar4 == 0x32) {
        xVar6 = xRam000000011d81cd20;
      }
      else if (iVar4 == 0x33) {
        xVar6 = xRam000000011d81cd28;
      }
      else {
        xVar6 = xRam000000011d81cd30;
        if (iVar4 != 0x34) {
          xVar6 = xRam000000011d81caf8;
        }
      }
      func_0x00011ca37134(0,xRam000000011d81cd98,0x708,xRam000000011d81d098,xVar6);
    }
  }
  *(uint4 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18) =
       *(uint4 *)(*(int8 *)(unaff_x25 + 0xda0) + unaff_x26 * 0xa18) | 0x10;
  pxVar8 = *(xunknown8 **)(unaff_x22 + 0xd50);
  if (((((*(uint2 *)*pxVar8 >> 0xc & 1) != 0) && ((*(uint2 *)*pxRam000000011d81cd58 >> 1 & 1) != 0)) &&
      (*(int2 *)*pxRam000000011d81cd68 != 0)) && (iVar4 = func_0x00011da31800(&xStack00000000000000f8), iVar4 == 0)) {
    if (((*(uint2 *)*pxVar8 >> 1 & 1) != 0) && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
      (*pcVar7)(xRam000000011d81d0a0,(xunknown4)xStack00000000000000f8,xRam000000011d81cd70,0x710);
    }
    iVar1 = *(int2 *)*pxRam000000011d81cd68;
    if (iVar1 != -1) {
      *(int2 *)*pxRam000000011d81cd68 = iVar1 + -1;
    }
  }
  func_0x00011da31390(unaff_w23,unaff_w24);
  return unaff_w21;
}
