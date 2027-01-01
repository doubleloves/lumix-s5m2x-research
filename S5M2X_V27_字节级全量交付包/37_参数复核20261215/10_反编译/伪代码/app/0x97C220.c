
void F_97C220(uint4 param_1,int4 param_2,char param_3,char param_4)

{
  bool bVar1;
  int4 iVar2;
  
  if (param_1 < 0x40000009) {
    if (param_1 < 0x40000000) {
      if (param_1 == 0x20000002) {
        bVar1 = param_2 == 2;
        iVar2 = *piRam000000011d3b24b0;
        if (param_3 == '\0') {
          if (param_4 == '\0') {
            if (bVar1) {
              iVar2 = (iVar2 - 4U < 2) + 4;
            }
            else if (param_2 == 1) {
              iVar2 = (iVar2 - 7U < 2) + 7;
            }
            else {
              iVar2 = (iVar2 - 1U < 2) + 1;
            }
          }
          else if (bVar1) {
            iVar2 = (iVar2 - 0x18U < 3) + 0x19;
          }
          else if (param_2 == 1) {
            iVar2 = (iVar2 - 0x15U < 3) + 0x16;
          }
          else {
            iVar2 = (iVar2 - 0x12U < 3) + 0x13;
          }
        }
        else if (bVar1) {
          iVar2 = (iVar2 - 0xfU < 3) + 0x10;
        }
        else if (param_2 == 1) {
          iVar2 = (iVar2 - 0xcU < 3) + 0xd;
        }
        else {
          iVar2 = (iVar2 - 9U < 3) + 10;
        }
        goto code_r0x00011d3b22f0;
      }
      if (param_1 < 0x20000003) {
        if ((param_1 < 0x10000000) || ((0x10000012 < param_1 && (param_1 != 0x20000000)))) goto code_r0x00011d3b2330;
      }
      else {
        if (param_1 == 0x20000004) {
          bVar1 = param_2 == 2;
          if (param_3 == '\0') {
            if (param_4 == '\0') {
              if (bVar1) {
                iVar2 = 3;
              }
              else {
                iVar2 = 0;
                if (param_2 == 1) {
                  iVar2 = 6;
                }
              }
            }
            else if (bVar1) {
              iVar2 = 0x18;
            }
            else {
              iVar2 = 0x12;
              if (param_2 == 1) {
                iVar2 = 0x15;
              }
            }
          }
          else {
            if (!bVar1) {
              iVar2 = 9;
              if (param_2 == 1) {
                iVar2 = 0xc;
              }
              *piRam000000011d3b24b0 = iVar2;
              return;
            }
            iVar2 = 0xf;
          }
          goto code_r0x00011d3b22f0;
        }
        if ((0x20000003 < param_1) && (param_1 != 0x20000005)) goto code_r0x00011d3b2330;
      }
    }
  }
  else if (param_1 < 0x40000020) {
    if ((param_1 < 0x40000014) && (3 < param_1 + 0xbffffff6)) goto code_r0x00011d3b2330;
  }
  else if (6 < param_1 + 0xbfffffdf) {
code_r0x00011d3b2330:
    func_0x00011d3c1440(0,xRam000000011d3b24b8,0x630);
    *piRam000000011d3b24b0 = 0xffff;
    return;
  }
  iVar2 = 0x1b;
code_r0x00011d3b22f0:
  *piRam000000011d3b24b0 = iVar2;
  return;
}
