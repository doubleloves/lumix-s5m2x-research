
void F_DE9240(void)

{
  int8 iVar1;
  xunknown8 *pxVar2;
  int4 iVar3;
  xunknown4 xVar4;
  int4 iVar5;
  code *pcVar6;
  xunknown8 xVar7;
  int8 iStack_10;
  xunknown8 xStack_8;
  
  iStack_10 = 0;
  do {
    iVar3 = func_0x00011da338c0(2,&iStack_10,0xffffffff);
    iVar1 = iStack_10;
    while (iStack_10 = iVar1, iVar3 != 0) {
      if ((*(uint2 *)*pxRam000000011d821360 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d821368 >> 1 & 1) != 0) &&
             (iVar5 = func_0x00011da31800(&xStack_8), iVar5 == 0)) &&
            ((*(uint2 *)*pxRam000000011d821360 >> 1 & 1) != 0)) &&
           (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
          if (iVar3 == 1) {
            xVar7 = xRam000000011d8211b8;
          }
          else if (iVar3 == 2) {
            xVar7 = xRam000000011d8211b0;
          }
          else if (iVar3 == 3) {
            xVar7 = xRam000000011d8211c0;
          }
          else if (iVar3 == 4) {
            xVar7 = xRam000000011d8211c8;
          }
          else if (iVar3 == 5) {
            xVar7 = xRam000000011d8211d0;
          }
          else if (iVar3 == 6) {
            xVar7 = xRam000000011d8211d8;
          }
          else if (iVar3 == 7) {
            xVar7 = xRam000000011d8211e0;
          }
          else if (iVar3 == 8) {
            xVar7 = xRam000000011d8211e8;
          }
          else if (iVar3 == 9) {
            xVar7 = xRam000000011d8211f0;
          }
          else if (iVar3 == 10) {
            xVar7 = xRam000000011d8211f8;
          }
          else {
            xVar7 = xRam000000011d821200;
            if (((iVar3 != 0xb) && (xVar7 = xRam000000011d821208, iVar3 != 0xc)) &&
               (xVar7 = xRam000000011d821210, iVar3 != 0xd)) {
              if (iVar3 == 0xe) {
                xVar7 = xRam000000011d821218;
              }
              else if (iVar3 == 0xf) {
                xVar7 = xRam000000011d821220;
              }
              else if (iVar3 == 0x10) {
                xVar7 = xRam000000011d821228;
              }
              else if (iVar3 == 0x11) {
                xVar7 = xRam000000011d821230;
              }
              else if (iVar3 == 0x12) {
                xVar7 = xRam000000011d821238;
              }
              else if (iVar3 == 0x13) {
                xVar7 = xRam000000011d821240;
              }
              else if (iVar3 == 0x14) {
                xVar7 = xRam000000011d821248;
              }
              else if (iVar3 == 0x15) {
                xVar7 = xRam000000011d821250;
              }
              else if (iVar3 == 0x16) {
                xVar7 = xRam000000011d821258;
              }
              else if (iVar3 == 0x17) {
                xVar7 = xRam000000011d821260;
              }
              else if (iVar3 == 0x18) {
                xVar7 = xRam000000011d821268;
              }
              else if (iVar3 == 0x19) {
                xVar7 = xRam000000011d821270;
              }
              else if (iVar3 == 0x1a) {
                xVar7 = xRam000000011d821278;
              }
              else if (iVar3 == 0x1b) {
                xVar7 = xRam000000011d821280;
              }
              else if (iVar3 == 0x1c) {
                xVar7 = xRam000000011d821288;
              }
              else if (iVar3 == 0x1d) {
                xVar7 = xRam000000011d821290;
              }
              else if (iVar3 == 0x1e) {
                xVar7 = xRam000000011d821298;
              }
              else if (iVar3 == 0x1f) {
                xVar7 = xRam000000011d8212a0;
              }
              else if (iVar3 == 0x20) {
                xVar7 = xRam000000011d8212a8;
              }
              else if (iVar3 == 0x21) {
                xVar7 = xRam000000011d8212b0;
              }
              else if (iVar3 == 0x22) {
                xVar7 = xRam000000011d8212b8;
              }
              else if (iVar3 == 0x23) {
                xVar7 = xRam000000011d8212c0;
              }
              else if (iVar3 == 0x24) {
                xVar7 = xRam000000011d8212c8;
              }
              else if (iVar3 == 0x25) {
                xVar7 = xRam000000011d8212d0;
              }
              else if (iVar3 == 0x26) {
                xVar7 = xRam000000011d8212d8;
              }
              else if (iVar3 == 0x27) {
                xVar7 = xRam000000011d8212e0;
              }
              else if (iVar3 == 0x28) {
                xVar7 = xRam000000011d8212e8;
              }
              else if (iVar3 == 0x29) {
                xVar7 = xRam000000011d8212f0;
              }
              else if (iVar3 == 0x2a) {
                xVar7 = xRam000000011d8212f8;
              }
              else if (iVar3 == 0x2b) {
                xVar7 = xRam000000011d821300;
              }
              else if (iVar3 == 0x2c) {
                xVar7 = xRam000000011d821308;
              }
              else if (iVar3 == 0x2d) {
                xVar7 = xRam000000011d821310;
              }
              else if (iVar3 == 0x2e) {
                xVar7 = xRam000000011d821318;
              }
              else if (iVar3 == 0x2f) {
                xVar7 = xRam000000011d821320;
              }
              else if (iVar3 == 0x30) {
                xVar7 = xRam000000011d821328;
              }
              else if (iVar3 == 0x31) {
                xVar7 = xRam000000011d821330;
              }
              else if (iVar3 == 0x32) {
                xVar7 = xRam000000011d821338;
              }
              else if (iVar3 == 0x33) {
                xVar7 = xRam000000011d821340;
              }
              else if (iVar3 == 0x34) {
                xVar7 = xRam000000011d821350;
              }
              else {
                xVar7 = xRam000000011d821348;
              }
            }
          }
          (*pcVar6)(xRam000000011d821378,xStack_8,xRam000000011d821370,0xbd,xVar7);
        }
        *(int2 *)*pxRam000000011d821380 = *(int2 *)*pxRam000000011d821380 + 1;
      }
      if (iVar3 == 1) {
        xVar7 = xRam000000011d8211b8;
      }
      else if (iVar3 == 2) {
        xVar7 = xRam000000011d8211b0;
      }
      else if (iVar3 == 3) {
        xVar7 = xRam000000011d8211c0;
      }
      else if (iVar3 == 4) {
        xVar7 = xRam000000011d8211c8;
      }
      else if (iVar3 == 5) {
        xVar7 = xRam000000011d8211d0;
      }
      else if (iVar3 == 6) {
        xVar7 = xRam000000011d8211d8;
      }
      else if (iVar3 == 7) {
        xVar7 = xRam000000011d8211e0;
      }
      else if (iVar3 == 8) {
        xVar7 = xRam000000011d8211e8;
      }
      else if (iVar3 == 9) {
        xVar7 = xRam000000011d8211f0;
      }
      else if (iVar3 == 10) {
        xVar7 = xRam000000011d8211f8;
      }
      else if (iVar3 == 0xb) {
        xVar7 = xRam000000011d821200;
      }
      else if (iVar3 == 0xc) {
        xVar7 = xRam000000011d821208;
      }
      else if (iVar3 == 0xd) {
        xVar7 = xRam000000011d821210;
      }
      else if (iVar3 == 0xe) {
        xVar7 = xRam000000011d821218;
      }
      else if (iVar3 == 0xf) {
        xVar7 = xRam000000011d821220;
      }
      else if (iVar3 == 0x10) {
        xVar7 = xRam000000011d821228;
      }
      else if (iVar3 == 0x11) {
        xVar7 = xRam000000011d821230;
      }
      else if (iVar3 == 0x12) {
        xVar7 = xRam000000011d821238;
      }
      else if (iVar3 == 0x13) {
        xVar7 = xRam000000011d821240;
      }
      else if (iVar3 == 0x14) {
        xVar7 = xRam000000011d821248;
      }
      else {
        xVar7 = xRam000000011d821250;
        if (((iVar3 != 0x15) && (xVar7 = xRam000000011d821258, iVar3 != 0x16)) &&
           (xVar7 = xRam000000011d821260, iVar3 != 0x17)) {
          if (iVar3 == 0x18) {
            xVar7 = xRam000000011d821268;
          }
          else if (iVar3 == 0x19) {
            xVar7 = xRam000000011d821270;
          }
          else if (iVar3 == 0x1a) {
            xVar7 = xRam000000011d821278;
          }
          else if (iVar3 == 0x1b) {
            xVar7 = xRam000000011d821280;
          }
          else if (iVar3 == 0x1c) {
            xVar7 = xRam000000011d821288;
          }
          else if (iVar3 == 0x1d) {
            xVar7 = xRam000000011d821290;
          }
          else if (iVar3 == 0x1e) {
            xVar7 = xRam000000011d821298;
          }
          else if (iVar3 == 0x1f) {
            xVar7 = xRam000000011d8212a0;
          }
          else if (iVar3 == 0x20) {
            xVar7 = xRam000000011d8212a8;
          }
          else if (iVar3 == 0x21) {
            xVar7 = xRam000000011d8212b0;
          }
          else if (iVar3 == 0x22) {
            xVar7 = xRam000000011d8212b8;
          }
          else if (iVar3 == 0x23) {
            xVar7 = xRam000000011d8212c0;
          }
          else if (iVar3 == 0x24) {
            xVar7 = xRam000000011d8212c8;
          }
          else if (iVar3 == 0x25) {
            xVar7 = xRam000000011d8212d0;
          }
          else if (iVar3 == 0x26) {
            xVar7 = xRam000000011d8212d8;
          }
          else if (iVar3 == 0x27) {
            xVar7 = xRam000000011d8212e0;
          }
          else if (iVar3 == 0x28) {
            xVar7 = xRam000000011d8212e8;
          }
          else if (iVar3 == 0x29) {
            xVar7 = xRam000000011d8212f0;
          }
          else if (iVar3 == 0x2a) {
            xVar7 = xRam000000011d8212f8;
          }
          else if (iVar3 == 0x2b) {
            xVar7 = xRam000000011d821300;
          }
          else if (iVar3 == 0x2c) {
            xVar7 = xRam000000011d821308;
          }
          else if (iVar3 == 0x2d) {
            xVar7 = xRam000000011d821310;
          }
          else if (iVar3 == 0x2e) {
            xVar7 = xRam000000011d821318;
          }
          else if (iVar3 == 0x2f) {
            xVar7 = xRam000000011d821320;
          }
          else if (iVar3 == 0x30) {
            xVar7 = xRam000000011d821328;
          }
          else if (iVar3 == 0x31) {
            xVar7 = xRam000000011d821330;
          }
          else if (iVar3 == 0x32) {
            xVar7 = xRam000000011d821338;
          }
          else if (iVar3 == 0x33) {
            xVar7 = xRam000000011d821340;
          }
          else if (iVar3 == 0x34) {
            xVar7 = xRam000000011d821350;
          }
          else {
            xVar7 = xRam000000011d821348;
          }
        }
      }
      func_0x00011ca37134(0,xRam000000011d821390,0xbd,xRam000000011d821388,xVar7);
      iVar3 = func_0x00011da338c0(2,&iStack_10,0xffffffff);
      iVar1 = iStack_10;
    }
    xVar4 = func_0x00011d7fff00(1,iVar1);
    *(xunknown4 *)(iVar1 + 0x1e8) = xVar4;
    pxVar2 = pxRam000000011d821360;
    iVar3 = *(int4 *)(iStack_10 + 0x1e8);
    if (iVar3 != 0) {
      if (iVar3 == 0x33 || iVar3 == 0xe) {
        if ((*(uint2 *)*pxRam000000011d821360 & 0x1000) != 0) {
          if (((((*(uint2 *)*pxRam000000011d821368 >> 2 & 1) != 0) &&
               (iVar3 = func_0x00011da31800(&xStack_8), iVar3 == 0)) && ((*(uint2 *)*pxVar2 >> 1 & 1) != 0)) &&
             (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
            iVar3 = *(int4 *)(iStack_10 + 0x1e8);
            if (iVar3 == 0) {
              xVar7 = xRam000000011d821358;
            }
            else if (iVar3 == 1) {
              xVar7 = xRam000000011d8211b8;
            }
            else if (iVar3 == 2) {
              xVar7 = xRam000000011d8211b0;
            }
            else if (iVar3 == 3) {
              xVar7 = xRam000000011d8211c0;
            }
            else if (iVar3 == 4) {
              xVar7 = xRam000000011d8211c8;
            }
            else if (iVar3 == 5) {
              xVar7 = xRam000000011d8211d0;
            }
            else {
              xVar7 = xRam000000011d8211d8;
              if (((iVar3 != 6) && (xVar7 = xRam000000011d8211e0, iVar3 != 7)) &&
                 (xVar7 = xRam000000011d8211e8, iVar3 != 8)) {
                if (iVar3 == 9) {
                  xVar7 = xRam000000011d8211f0;
                }
                else if (iVar3 == 10) {
                  xVar7 = xRam000000011d8211f8;
                }
                else if (iVar3 == 0xb) {
                  xVar7 = xRam000000011d821200;
                }
                else if (iVar3 == 0xc) {
                  xVar7 = xRam000000011d821208;
                }
                else if (iVar3 == 0xd) {
                  xVar7 = xRam000000011d821210;
                }
                else if (iVar3 == 0xe) {
                  xVar7 = xRam000000011d821218;
                }
                else if (iVar3 == 0xf) {
                  xVar7 = xRam000000011d821220;
                }
                else if (iVar3 == 0x10) {
                  xVar7 = xRam000000011d821228;
                }
                else if (iVar3 == 0x11) {
                  xVar7 = xRam000000011d821230;
                }
                else if (iVar3 == 0x12) {
                  xVar7 = xRam000000011d821238;
                }
                else if (iVar3 == 0x13) {
                  xVar7 = xRam000000011d821240;
                }
                else if (iVar3 == 0x14) {
                  xVar7 = xRam000000011d821248;
                }
                else if (iVar3 == 0x15) {
                  xVar7 = xRam000000011d821250;
                }
                else if (iVar3 == 0x16) {
                  xVar7 = xRam000000011d821258;
                }
                else if (iVar3 == 0x17) {
                  xVar7 = xRam000000011d821260;
                }
                else if (iVar3 == 0x18) {
                  xVar7 = xRam000000011d821268;
                }
                else if (iVar3 == 0x19) {
                  xVar7 = xRam000000011d821270;
                }
                else if (iVar3 == 0x1a) {
                  xVar7 = xRam000000011d821278;
                }
                else if (iVar3 == 0x1b) {
                  xVar7 = xRam000000011d821280;
                }
                else if (iVar3 == 0x1c) {
                  xVar7 = xRam000000011d821288;
                }
                else if (iVar3 == 0x1d) {
                  xVar7 = xRam000000011d821290;
                }
                else if (iVar3 == 0x1e) {
                  xVar7 = xRam000000011d821298;
                }
                else if (iVar3 == 0x1f) {
                  xVar7 = xRam000000011d8212a0;
                }
                else if (iVar3 == 0x20) {
                  xVar7 = xRam000000011d8212a8;
                }
                else if (iVar3 == 0x21) {
                  xVar7 = xRam000000011d8212b0;
                }
                else if (iVar3 == 0x22) {
                  xVar7 = xRam000000011d8212b8;
                }
                else if (iVar3 == 0x23) {
                  xVar7 = xRam000000011d8212c0;
                }
                else if (iVar3 == 0x24) {
                  xVar7 = xRam000000011d8212c8;
                }
                else if (iVar3 == 0x25) {
                  xVar7 = xRam000000011d8212d0;
                }
                else if (iVar3 == 0x26) {
                  xVar7 = xRam000000011d8212d8;
                }
                else if (iVar3 == 0x27) {
                  xVar7 = xRam000000011d8212e0;
                }
                else if (iVar3 == 0x28) {
                  xVar7 = xRam000000011d8212e8;
                }
                else if (iVar3 == 0x29) {
                  xVar7 = xRam000000011d8212f0;
                }
                else if (iVar3 == 0x2a) {
                  xVar7 = xRam000000011d8212f8;
                }
                else if (iVar3 == 0x2b) {
                  xVar7 = xRam000000011d821300;
                }
                else if (iVar3 == 0x2c) {
                  xVar7 = xRam000000011d821308;
                }
                else if (iVar3 == 0x2d) {
                  xVar7 = xRam000000011d821310;
                }
                else if (iVar3 == 0x2e) {
                  xVar7 = xRam000000011d821318;
                }
                else if (iVar3 == 0x2f) {
                  xVar7 = xRam000000011d821320;
                }
                else if (iVar3 == 0x30) {
                  xVar7 = xRam000000011d821328;
                }
                else if (iVar3 == 0x31) {
                  xVar7 = xRam000000011d821330;
                }
                else if (iVar3 == 0x32) {
                  xVar7 = xRam000000011d821338;
                }
                else if (iVar3 == 0x33) {
                  xVar7 = xRam000000011d821340;
                }
                else if (iVar3 == 0x34) {
                  xVar7 = xRam000000011d821350;
                }
                else {
                  xVar7 = xRam000000011d821348;
                }
              }
            }
            (*pcVar6)(xRam000000011d821398,xStack_8,xRam000000011d821370,0xc6,xVar7,*(xunknown4 *)(iStack_10 + 0x14));
          }
          *(int2 *)*pxRam000000011d8213a0 = *(int2 *)*pxRam000000011d8213a0 + 1;
        }
      }
      else {
        if ((*(uint2 *)*pxRam000000011d821360 & 0x1000) == 0) {
code_r0x00011d81f9d8:
          if (iVar3 == 1) {
            xVar7 = xRam000000011d8211b8;
          }
          else if (iVar3 == 2) {
            xVar7 = xRam000000011d8211b0;
          }
          else if (iVar3 == 3) {
            xVar7 = xRam000000011d8211c0;
          }
          else if (iVar3 == 4) {
            xVar7 = xRam000000011d8211c8;
          }
          else if (iVar3 == 5) {
            xVar7 = xRam000000011d8211d0;
          }
          else if (iVar3 == 6) {
            xVar7 = xRam000000011d8211d8;
          }
          else if (iVar3 == 7) {
            xVar7 = xRam000000011d8211e0;
          }
          else if (iVar3 == 8) {
            xVar7 = xRam000000011d8211e8;
          }
          else if (iVar3 == 9) {
            xVar7 = xRam000000011d8211f0;
          }
          else if (iVar3 == 10) {
            xVar7 = xRam000000011d8211f8;
          }
          else if (iVar3 == 0xb) {
            xVar7 = xRam000000011d821200;
          }
          else if (iVar3 == 0xc) {
            xVar7 = xRam000000011d821208;
          }
          else if (iVar3 == 0xd) {
            xVar7 = xRam000000011d821210;
          }
          else if (iVar3 == 0xe) {
            xVar7 = xRam000000011d821218;
          }
          else if (iVar3 == 0xf) {
            xVar7 = xRam000000011d821220;
          }
          else {
            xVar7 = xRam000000011d821228;
            if (((iVar3 != 0x10) && (xVar7 = xRam000000011d821230, iVar3 != 0x11)) &&
               (xVar7 = xRam000000011d821238, iVar3 != 0x12)) {
              if (iVar3 == 0x13) {
                xVar7 = xRam000000011d821240;
              }
              else if (iVar3 == 0x14) {
                xVar7 = xRam000000011d821248;
              }
              else if (iVar3 == 0x15) {
                xVar7 = xRam000000011d821250;
              }
              else if (iVar3 == 0x16) {
                xVar7 = xRam000000011d821258;
              }
              else if (iVar3 == 0x17) {
                xVar7 = xRam000000011d821260;
              }
              else if (iVar3 == 0x18) {
                xVar7 = xRam000000011d821268;
              }
              else if (iVar3 == 0x19) {
                xVar7 = xRam000000011d821270;
              }
              else if (iVar3 == 0x1a) {
                xVar7 = xRam000000011d821278;
              }
              else if (iVar3 == 0x1b) {
                xVar7 = xRam000000011d821280;
              }
              else if (iVar3 == 0x1c) {
                xVar7 = xRam000000011d821288;
              }
              else if (iVar3 == 0x1d) {
                xVar7 = xRam000000011d821290;
              }
              else if (iVar3 == 0x1e) {
                xVar7 = xRam000000011d821298;
              }
              else if (iVar3 == 0x1f) {
                xVar7 = xRam000000011d8212a0;
              }
              else if (iVar3 == 0x20) {
                xVar7 = xRam000000011d8212a8;
              }
              else if (iVar3 == 0x21) {
                xVar7 = xRam000000011d8212b0;
              }
              else if (iVar3 == 0x22) {
                xVar7 = xRam000000011d8212b8;
              }
              else if (iVar3 == 0x23) {
                xVar7 = xRam000000011d8212c0;
              }
              else if (iVar3 == 0x24) {
                xVar7 = xRam000000011d8212c8;
              }
              else if (iVar3 == 0x25) {
                xVar7 = xRam000000011d8212d0;
              }
              else if (iVar3 == 0x26) {
                xVar7 = xRam000000011d8212d8;
              }
              else if (iVar3 == 0x27) {
                xVar7 = xRam000000011d8212e0;
              }
              else if (iVar3 == 0x28) {
                xVar7 = xRam000000011d8212e8;
              }
              else if (iVar3 == 0x29) {
                xVar7 = xRam000000011d8212f0;
              }
              else if (iVar3 == 0x2a) {
                xVar7 = xRam000000011d8212f8;
              }
              else if (iVar3 == 0x2b) {
                xVar7 = xRam000000011d821300;
              }
              else if (iVar3 == 0x2c) {
                xVar7 = xRam000000011d821308;
              }
              else if (iVar3 == 0x2d) {
                xVar7 = xRam000000011d821310;
              }
              else if (iVar3 == 0x2e) {
                xVar7 = xRam000000011d821318;
              }
              else if (iVar3 == 0x2f) {
                xVar7 = xRam000000011d821320;
              }
              else if (iVar3 == 0x30) {
                xVar7 = xRam000000011d821328;
              }
              else if (iVar3 == 0x31) {
                xVar7 = xRam000000011d821330;
              }
              else if (iVar3 == 0x32) {
                xVar7 = xRam000000011d821338;
              }
              else if (iVar3 == 0x33) {
                xVar7 = xRam000000011d821340;
              }
              else if (iVar3 == 0x34) {
                xVar7 = xRam000000011d821350;
              }
              else {
                xVar7 = xRam000000011d821348;
              }
            }
          }
        }
        else {
          if (((((*(uint2 *)*pxRam000000011d821368 >> 1 & 1) != 0) &&
               (iVar3 = func_0x00011da31800(&xStack_8), iVar3 == 0)) && ((*(uint2 *)*pxVar2 >> 1 & 1) != 0)) &&
             (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)) {
            iVar3 = *(int4 *)(iStack_10 + 0x1e8);
            if (iVar3 == 0) {
              xVar7 = xRam000000011d821358;
            }
            else if (iVar3 == 1) {
              xVar7 = xRam000000011d8211b8;
            }
            else if (iVar3 == 2) {
              xVar7 = xRam000000011d8211b0;
            }
            else if (iVar3 == 3) {
              xVar7 = xRam000000011d8211c0;
            }
            else if (iVar3 == 4) {
              xVar7 = xRam000000011d8211c8;
            }
            else if (iVar3 == 5) {
              xVar7 = xRam000000011d8211d0;
            }
            else {
              xVar7 = xRam000000011d8211d8;
              if (((iVar3 != 6) && (xVar7 = xRam000000011d8211e0, iVar3 != 7)) &&
                 (xVar7 = xRam000000011d8211e8, iVar3 != 8)) {
                if (iVar3 == 9) {
                  xVar7 = xRam000000011d8211f0;
                }
                else if (iVar3 == 10) {
                  xVar7 = xRam000000011d8211f8;
                }
                else if (iVar3 == 0xb) {
                  xVar7 = xRam000000011d821200;
                }
                else if (iVar3 == 0xc) {
                  xVar7 = xRam000000011d821208;
                }
                else if (iVar3 == 0xd) {
                  xVar7 = xRam000000011d821210;
                }
                else if (iVar3 == 0xe) {
                  xVar7 = xRam000000011d821218;
                }
                else if (iVar3 == 0xf) {
                  xVar7 = xRam000000011d821220;
                }
                else if (iVar3 == 0x10) {
                  xVar7 = xRam000000011d821228;
                }
                else if (iVar3 == 0x11) {
                  xVar7 = xRam000000011d821230;
                }
                else if (iVar3 == 0x12) {
                  xVar7 = xRam000000011d821238;
                }
                else if (iVar3 == 0x13) {
                  xVar7 = xRam000000011d821240;
                }
                else if (iVar3 == 0x14) {
                  xVar7 = xRam000000011d821248;
                }
                else if (iVar3 == 0x15) {
                  xVar7 = xRam000000011d821250;
                }
                else if (iVar3 == 0x16) {
                  xVar7 = xRam000000011d821258;
                }
                else if (iVar3 == 0x17) {
                  xVar7 = xRam000000011d821260;
                }
                else if (iVar3 == 0x18) {
                  xVar7 = xRam000000011d821268;
                }
                else if (iVar3 == 0x19) {
                  xVar7 = xRam000000011d821270;
                }
                else if (iVar3 == 0x1a) {
                  xVar7 = xRam000000011d821278;
                }
                else if (iVar3 == 0x1b) {
                  xVar7 = xRam000000011d821280;
                }
                else if (iVar3 == 0x1c) {
                  xVar7 = xRam000000011d821288;
                }
                else if (iVar3 == 0x1d) {
                  xVar7 = xRam000000011d821290;
                }
                else if (iVar3 == 0x1e) {
                  xVar7 = xRam000000011d821298;
                }
                else if (iVar3 == 0x1f) {
                  xVar7 = xRam000000011d8212a0;
                }
                else if (iVar3 == 0x20) {
                  xVar7 = xRam000000011d8212a8;
                }
                else if (iVar3 == 0x21) {
                  xVar7 = xRam000000011d8212b0;
                }
                else if (iVar3 == 0x22) {
                  xVar7 = xRam000000011d8212b8;
                }
                else if (iVar3 == 0x23) {
                  xVar7 = xRam000000011d8212c0;
                }
                else if (iVar3 == 0x24) {
                  xVar7 = xRam000000011d8212c8;
                }
                else if (iVar3 == 0x25) {
                  xVar7 = xRam000000011d8212d0;
                }
                else if (iVar3 == 0x26) {
                  xVar7 = xRam000000011d8212d8;
                }
                else if (iVar3 == 0x27) {
                  xVar7 = xRam000000011d8212e0;
                }
                else if (iVar3 == 0x28) {
                  xVar7 = xRam000000011d8212e8;
                }
                else if (iVar3 == 0x29) {
                  xVar7 = xRam000000011d8212f0;
                }
                else if (iVar3 == 0x2a) {
                  xVar7 = xRam000000011d8212f8;
                }
                else if (iVar3 == 0x2b) {
                  xVar7 = xRam000000011d821300;
                }
                else if (iVar3 == 0x2c) {
                  xVar7 = xRam000000011d821308;
                }
                else if (iVar3 == 0x2d) {
                  xVar7 = xRam000000011d821310;
                }
                else if (iVar3 == 0x2e) {
                  xVar7 = xRam000000011d821318;
                }
                else if (iVar3 == 0x2f) {
                  xVar7 = xRam000000011d821320;
                }
                else if (iVar3 == 0x30) {
                  xVar7 = xRam000000011d821328;
                }
                else if (iVar3 == 0x31) {
                  xVar7 = xRam000000011d821330;
                }
                else if (iVar3 == 0x32) {
                  xVar7 = xRam000000011d821338;
                }
                else if (iVar3 == 0x33) {
                  xVar7 = xRam000000011d821340;
                }
                else if (iVar3 == 0x34) {
                  xVar7 = xRam000000011d821350;
                }
                else {
                  xVar7 = xRam000000011d821348;
                }
              }
            }
            (*pcVar6)(xRam000000011d8213a8,xStack_8,xRam000000011d821370,0xc9,xVar7,*(xunknown4 *)(iStack_10 + 0x14));
          }
          *(int2 *)*pxRam000000011d821380 = *(int2 *)*pxRam000000011d821380 + 1;
          iVar3 = *(int4 *)(iStack_10 + 0x1e8);
          if (iVar3 != 0) goto code_r0x00011d81f9d8;
          xVar7 = xRam000000011d821358;
        }
        func_0x00011ca37134(0,xRam000000011d821390,0xc9,xRam000000011d8213b0,xVar7,*(xunknown4 *)(iStack_10 + 0x14));
      }
    }
    iVar3 = func_0x00011da33350(0,iStack_10);
    if (iVar3 != 0) {
      if ((*(uint2 *)*pxRam000000011d821360 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d821368 >> 1 & 1) != 0) &&
            (iVar5 = func_0x00011da31800(&xStack_8), iVar5 == 0)) &&
           (((*(uint2 *)*pxRam000000011d821360 >> 1 & 1) != 0 &&
            (pcVar6 = (code *)func_0x00011ca368dc(), pcVar6 != (code *)0x0)))) {
          if (iVar3 == 1) {
            xVar7 = xRam000000011d8211b8;
          }
          else if (iVar3 == 2) {
            xVar7 = xRam000000011d8211b0;
          }
          else if (iVar3 == 3) {
            xVar7 = xRam000000011d8211c0;
          }
          else if (iVar3 == 4) {
            xVar7 = xRam000000011d8211c8;
          }
          else if (iVar3 == 5) {
            xVar7 = xRam000000011d8211d0;
          }
          else if (iVar3 == 6) {
            xVar7 = xRam000000011d8211d8;
          }
          else if (iVar3 == 7) {
            xVar7 = xRam000000011d8211e0;
          }
          else if (iVar3 == 8) {
            xVar7 = xRam000000011d8211e8;
          }
          else {
            xVar7 = xRam000000011d8211f0;
            if ((iVar3 != 9) && (xVar7 = xRam000000011d8211f8, iVar3 != 10)) {
              if (iVar3 == 0xb) {
                xVar7 = xRam000000011d821200;
              }
              else if (iVar3 == 0xc) {
                xVar7 = xRam000000011d821208;
              }
              else if (iVar3 == 0xd) {
                xVar7 = xRam000000011d821210;
              }
              else if (iVar3 == 0xe) {
                xVar7 = xRam000000011d821218;
              }
              else if (iVar3 == 0xf) {
                xVar7 = xRam000000011d821220;
              }
              else if (iVar3 == 0x10) {
                xVar7 = xRam000000011d821228;
              }
              else if (iVar3 == 0x11) {
                xVar7 = xRam000000011d821230;
              }
              else if (iVar3 == 0x12) {
                xVar7 = xRam000000011d821238;
              }
              else if (iVar3 == 0x13) {
                xVar7 = xRam000000011d821240;
              }
              else if (iVar3 == 0x14) {
                xVar7 = xRam000000011d821248;
              }
              else if (iVar3 == 0x15) {
                xVar7 = xRam000000011d821250;
              }
              else if (iVar3 == 0x16) {
                xVar7 = xRam000000011d821258;
              }
              else if (iVar3 == 0x17) {
                xVar7 = xRam000000011d821260;
              }
              else if (iVar3 == 0x18) {
                xVar7 = xRam000000011d821268;
              }
              else if (iVar3 == 0x19) {
                xVar7 = xRam000000011d821270;
              }
              else if (iVar3 == 0x1a) {
                xVar7 = xRam000000011d821278;
              }
              else if (iVar3 == 0x1b) {
                xVar7 = xRam000000011d821280;
              }
              else if (iVar3 == 0x1c) {
                xVar7 = xRam000000011d821288;
              }
              else if (iVar3 == 0x1d) {
                xVar7 = xRam000000011d821290;
              }
              else if (iVar3 == 0x1e) {
                xVar7 = xRam000000011d821298;
              }
              else if (iVar3 == 0x1f) {
                xVar7 = xRam000000011d8212a0;
              }
              else if (iVar3 == 0x20) {
                xVar7 = xRam000000011d8212a8;
              }
              else if (iVar3 == 0x21) {
                xVar7 = xRam000000011d8212b0;
              }
              else if (iVar3 == 0x22) {
                xVar7 = xRam000000011d8212b8;
              }
              else if (iVar3 == 0x23) {
                xVar7 = xRam000000011d8212c0;
              }
              else if (iVar3 == 0x24) {
                xVar7 = xRam000000011d8212c8;
              }
              else if (iVar3 == 0x25) {
                xVar7 = xRam000000011d8212d0;
              }
              else if (iVar3 == 0x26) {
                xVar7 = xRam000000011d8212d8;
              }
              else if (iVar3 == 0x27) {
                xVar7 = xRam000000011d8212e0;
              }
              else if (iVar3 == 0x28) {
                xVar7 = xRam000000011d8212e8;
              }
              else if (iVar3 == 0x29) {
                xVar7 = xRam000000011d8212f0;
              }
              else if (iVar3 == 0x2a) {
                xVar7 = xRam000000011d8212f8;
              }
              else if (iVar3 == 0x2b) {
                xVar7 = xRam000000011d821300;
              }
              else if (iVar3 == 0x2c) {
                xVar7 = xRam000000011d821308;
              }
              else if (iVar3 == 0x2d) {
                xVar7 = xRam000000011d821310;
              }
              else if (iVar3 == 0x2e) {
                xVar7 = xRam000000011d821318;
              }
              else if (iVar3 == 0x2f) {
                xVar7 = xRam000000011d821320;
              }
              else if (iVar3 == 0x30) {
                xVar7 = xRam000000011d821328;
              }
              else if (iVar3 == 0x31) {
                xVar7 = xRam000000011d821330;
              }
              else if (iVar3 == 0x32) {
                xVar7 = xRam000000011d821338;
              }
              else if (iVar3 == 0x33) {
                xVar7 = xRam000000011d821340;
              }
              else if (iVar3 == 0x34) {
                xVar7 = xRam000000011d821350;
              }
              else {
                xVar7 = xRam000000011d821348;
              }
            }
          }
          (*pcVar6)(xRam000000011d8213a8,xStack_8,xRam000000011d821370,0xd1,xVar7,*(xunknown4 *)(iStack_10 + 0x14));
        }
        *(int2 *)*pxRam000000011d821380 = *(int2 *)*pxRam000000011d821380 + 1;
      }
      if (iVar3 == 1) {
        xVar7 = xRam000000011d8211b8;
      }
      else if (iVar3 == 2) {
        xVar7 = xRam000000011d8211b0;
      }
      else if (iVar3 == 3) {
        xVar7 = xRam000000011d8211c0;
      }
      else if (iVar3 == 4) {
        xVar7 = xRam000000011d8211c8;
      }
      else if (iVar3 == 5) {
        xVar7 = xRam000000011d8211d0;
      }
      else if (iVar3 == 6) {
        xVar7 = xRam000000011d8211d8;
      }
      else if (iVar3 == 7) {
        xVar7 = xRam000000011d8211e0;
      }
      else if (iVar3 == 8) {
        xVar7 = xRam000000011d8211e8;
      }
      else if (iVar3 == 9) {
        xVar7 = xRam000000011d8211f0;
      }
      else if (iVar3 == 10) {
        xVar7 = xRam000000011d8211f8;
      }
      else if (iVar3 == 0xb) {
        xVar7 = xRam000000011d821200;
      }
      else if (iVar3 == 0xc) {
        xVar7 = xRam000000011d821208;
      }
      else if (iVar3 == 0xd) {
        xVar7 = xRam000000011d821210;
      }
      else if (iVar3 == 0xe) {
        xVar7 = xRam000000011d821218;
      }
      else if (iVar3 == 0xf) {
        xVar7 = xRam000000011d821220;
      }
      else if (iVar3 == 0x10) {
        xVar7 = xRam000000011d821228;
      }
      else if (iVar3 == 0x11) {
        xVar7 = xRam000000011d821230;
      }
      else {
        xVar7 = xRam000000011d821238;
        if (((iVar3 != 0x12) && (xVar7 = xRam000000011d821240, iVar3 != 0x13)) &&
           (xVar7 = xRam000000011d821248, iVar3 != 0x14)) {
          if (iVar3 == 0x15) {
            xVar7 = xRam000000011d821250;
          }
          else if (iVar3 == 0x16) {
            xVar7 = xRam000000011d821258;
          }
          else if (iVar3 == 0x17) {
            xVar7 = xRam000000011d821260;
          }
          else if (iVar3 == 0x18) {
            xVar7 = xRam000000011d821268;
          }
          else if (iVar3 == 0x19) {
            xVar7 = xRam000000011d821270;
          }
          else if (iVar3 == 0x1a) {
            xVar7 = xRam000000011d821278;
          }
          else if (iVar3 == 0x1b) {
            xVar7 = xRam000000011d821280;
          }
          else if (iVar3 == 0x1c) {
            xVar7 = xRam000000011d821288;
          }
          else if (iVar3 == 0x1d) {
            xVar7 = xRam000000011d821290;
          }
          else if (iVar3 == 0x1e) {
            xVar7 = xRam000000011d821298;
          }
          else if (iVar3 == 0x1f) {
            xVar7 = xRam000000011d8212a0;
          }
          else if (iVar3 == 0x20) {
            xVar7 = xRam000000011d8212a8;
          }
          else if (iVar3 == 0x21) {
            xVar7 = xRam000000011d8212b0;
          }
          else if (iVar3 == 0x22) {
            xVar7 = xRam000000011d8212b8;
          }
          else if (iVar3 == 0x23) {
            xVar7 = xRam000000011d8212c0;
          }
          else if (iVar3 == 0x24) {
            xVar7 = xRam000000011d8212c8;
          }
          else if (iVar3 == 0x25) {
            xVar7 = xRam000000011d8212d0;
          }
          else if (iVar3 == 0x26) {
            xVar7 = xRam000000011d8212d8;
          }
          else if (iVar3 == 0x27) {
            xVar7 = xRam000000011d8212e0;
          }
          else if (iVar3 == 0x28) {
            xVar7 = xRam000000011d8212e8;
          }
          else if (iVar3 == 0x29) {
            xVar7 = xRam000000011d8212f0;
          }
          else if (iVar3 == 0x2a) {
            xVar7 = xRam000000011d8212f8;
          }
          else if (iVar3 == 0x2b) {
            xVar7 = xRam000000011d821300;
          }
          else if (iVar3 == 0x2c) {
            xVar7 = xRam000000011d821308;
          }
          else if (iVar3 == 0x2d) {
            xVar7 = xRam000000011d821310;
          }
          else if (iVar3 == 0x2e) {
            xVar7 = xRam000000011d821318;
          }
          else if (iVar3 == 0x2f) {
            xVar7 = xRam000000011d821320;
          }
          else if (iVar3 == 0x30) {
            xVar7 = xRam000000011d821328;
          }
          else if (iVar3 == 0x31) {
            xVar7 = xRam000000011d821330;
          }
          else if (iVar3 == 0x32) {
            xVar7 = xRam000000011d821338;
          }
          else if (iVar3 == 0x33) {
            xVar7 = xRam000000011d821340;
          }
          else if (iVar3 == 0x34) {
            xVar7 = xRam000000011d821350;
          }
          else {
            xVar7 = xRam000000011d821348;
          }
        }
      }
      func_0x00011ca37134(0,xRam000000011d821390,0xd1,xRam000000011d8213b0,xVar7,*(xunknown4 *)(iStack_10 + 0x14));
    }
  } while( true );
}
