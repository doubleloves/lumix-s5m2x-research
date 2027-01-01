
int4 F_83CDE0(int8 param_1)

{
  int8 iVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  char cVar6;
  char cVar7;
  char cVar8;
  char cVar9;
  char cVar10;
  char cVar11;
  char cVar12;
  char cVar13;
  uint2 uVar14;
  uint4 uVar15;
  int4 iVar16;
  
  iVar1 = iRam000000011d273348;
  if ((*(uint2 *)(iRam000000011d273348 + 0x188ce) & 0xf) != 0) {
    cVar2 = func_0x00011d272130();
    cVar3 = func_0x00011d2721a0(param_1);
    if (cVar2 != '\0' || cVar3 != '\0') {
      uVar14 = *(uint2 *)(iVar1 + 0x188ce) & 0xf;
      if (uVar14 == 5) {
        return 4;
      }
      if (uVar14 < 6) {
        if (uVar14 == 2) {
          return 1;
        }
        if (uVar14 == 3) {
          return 2;
        }
        if (uVar14 == 1) {
          return 0;
        }
        return 3;
      }
      if (uVar14 == 7) {
        return 6;
      }
      if (uVar14 < 7) {
        return 5;
      }
      if (uVar14 == 8) {
        return 7;
      }
      if (uVar14 == 9) {
        return 8;
      }
      return 3;
    }
  }
  iVar1 = iRam000000011d273348;
  if (((*(uint2 *)(iRam000000011d273348 + 0x188c4) & 0xf0) == 0) ||
     (cVar2 = func_0x00011d271d30(param_1), cVar2 == '\0')) {
    uVar15 = *(uint4 *)(param_1 + 0x1c);
    if ((uVar15 < 0x1e) || (uVar15 - 0x58 < 8)) {
      return *(int4 *)(iRam000000011d273350 + (uint8)uVar15 * 4);
    }
    uVar15 = func_0x00011d272ca0(param_1);
    cVar2 = func_0x00011d271d30(param_1);
    cVar3 = func_0x00011d271fd0(param_1);
    cVar4 = func_0x00011d271fb0(param_1);
    cVar5 = func_0x00011d271f90(param_1);
    cVar6 = func_0x00011d271f70(param_1);
    cVar7 = func_0x00011d271eb0(param_1);
    cVar8 = func_0x00011d271e90(param_1);
    cVar9 = func_0x00011d271f10(param_1);
    cVar10 = func_0x00011d271f30(param_1);
    func_0x00011d271e70(param_1);
    func_0x00011d271e50(param_1);
    cVar11 = func_0x00011d272360(param_1);
    cVar12 = func_0x00011d272340(param_1);
    cVar13 = func_0x00011d271ef0(param_1);
    if (cVar2 == '\0' && cVar13 == '\0') {
      return 5;
    }
    if (cVar9 == '\0') {
      if (cVar10 == '\0') {
        if (cVar8 == '\0') {
          if (cVar7 == '\0') {
            if (cVar6 == '\0') {
              if (cVar5 == '\0') {
                if (cVar4 == '\0') {
                  if (cVar3 == '\0') {
                    if (cVar13 == '\0') {
                      return 5;
                    }
                    if (cVar12 == '\0') {
                      if (cVar11 == '\0') {
                        iVar16 = piRam000000011d273358[0x27];
                      }
                      else {
                        iVar16 = piRam000000011d273358[0x29];
                      }
                    }
                    else {
                      iVar16 = piRam000000011d273358[0x28];
                    }
                  }
                  else if (uVar15 < 0x3d) {
                    if (cVar12 == '\0') {
                      if (cVar11 == '\0') {
                        iVar16 = *piRam000000011d273358;
                      }
                      else {
                        iVar16 = piRam000000011d273358[2];
                      }
                    }
                    else {
                      iVar16 = piRam000000011d273358[1];
                    }
                  }
                  else {
                    if (0x78 < uVar15) {
                      return 5;
                    }
                    if (cVar12 == '\0') {
                      if (cVar11 == '\0') {
                        iVar16 = piRam000000011d273358[3];
                      }
                      else {
                        iVar16 = piRam000000011d273358[5];
                      }
                    }
                    else {
                      iVar16 = piRam000000011d273358[4];
                    }
                  }
                }
                else if (uVar15 < 0x3d) {
                  if (cVar12 == '\0') {
                    if (cVar11 == '\0') {
                      iVar16 = piRam000000011d273358[6];
                    }
                    else {
                      iVar16 = piRam000000011d273358[8];
                    }
                  }
                  else {
                    iVar16 = piRam000000011d273358[7];
                  }
                }
                else if (uVar15 < 0x79) {
                  if (cVar12 == '\0') {
                    if (cVar11 == '\0') {
                      iVar16 = piRam000000011d273358[9];
                    }
                    else {
                      iVar16 = piRam000000011d273358[0xb];
                    }
                  }
                  else {
                    iVar16 = piRam000000011d273358[10];
                  }
                }
                else {
                  if (300 < uVar15) {
                    return 5;
                  }
                  if (cVar12 == '\0') {
                    if (cVar11 == '\0') {
                      iVar16 = piRam000000011d273358[0xc];
                    }
                    else {
                      iVar16 = piRam000000011d273358[0xe];
                    }
                  }
                  else {
                    iVar16 = piRam000000011d273358[0xd];
                  }
                }
              }
              else if (uVar15 < 0x3d) {
                if (cVar12 == '\0') {
                  if (cVar11 == '\0') {
                    iVar16 = piRam000000011d273358[0xf];
                  }
                  else {
                    iVar16 = piRam000000011d273358[0x11];
                  }
                }
                else {
                  iVar16 = piRam000000011d273358[0x10];
                }
              }
              else {
                if (0x78 < uVar15) {
                  return 5;
                }
                if (cVar12 == '\0') {
                  if (cVar11 == '\0') {
                    iVar16 = piRam000000011d273358[0x12];
                  }
                  else {
                    iVar16 = piRam000000011d273358[0x14];
                  }
                }
                else {
                  iVar16 = piRam000000011d273358[0x13];
                }
              }
            }
            else if (uVar15 < 0x3d) {
              if (cVar12 == '\0') {
                if (cVar11 == '\0') {
                  iVar16 = piRam000000011d273358[0x15];
                }
                else {
                  iVar16 = piRam000000011d273358[0x17];
                }
              }
              else {
                iVar16 = piRam000000011d273358[0x16];
              }
            }
            else {
              if (0x78 < uVar15) {
                return 5;
              }
              if (cVar12 == '\0') {
                if (cVar11 == '\0') {
                  iVar16 = piRam000000011d273358[0x18];
                }
                else {
                  iVar16 = piRam000000011d273358[0x1a];
                }
              }
              else {
                iVar16 = piRam000000011d273358[0x19];
              }
            }
          }
          else if (cVar12 == '\0') {
            if (cVar11 == '\0') {
              iVar16 = piRam000000011d273358[0x1b];
            }
            else {
              iVar16 = piRam000000011d273358[0x1d];
            }
          }
          else {
            iVar16 = piRam000000011d273358[0x1c];
          }
        }
        else if (cVar12 == '\0') {
          if (cVar11 == '\0') {
            iVar16 = piRam000000011d273358[0x1e];
          }
          else {
            iVar16 = piRam000000011d273358[0x20];
          }
        }
        else {
          iVar16 = piRam000000011d273358[0x1f];
        }
      }
      else if (cVar12 == '\0') {
        if (cVar11 == '\0') {
          iVar16 = piRam000000011d273358[0x21];
        }
        else {
          iVar16 = piRam000000011d273358[0x23];
        }
      }
      else {
        iVar16 = piRam000000011d273358[0x22];
      }
    }
    else if (cVar12 == '\0') {
      if (cVar11 == '\0') {
        iVar16 = piRam000000011d273358[0x24];
      }
      else {
        iVar16 = piRam000000011d273358[0x26];
      }
    }
    else {
      iVar16 = piRam000000011d273358[0x25];
    }
    if (iVar16 == 9) {
      iVar16 = 5;
    }
    return iVar16;
  }
  uVar14 = *(uint2 *)(iVar1 + 0x188c4) >> 4 & 0xf;
  if (uVar14 == 4) {
    return 3;
  }
  if (uVar14 < 5) {
    if (uVar14 == 2) {
      return 1;
    }
    if (2 < uVar14) {
      return 2;
    }
    if (uVar14 == 1) {
      return 0;
    }
  }
  else {
    if (uVar14 == 7) {
      return 6;
    }
    if (uVar14 < 8) {
      if (uVar14 == 5) {
        return 4;
      }
    }
    else {
      if (uVar14 == 8) {
        return 7;
      }
      if (uVar14 == 9) {
        return 8;
      }
    }
  }
  return 5;
}
