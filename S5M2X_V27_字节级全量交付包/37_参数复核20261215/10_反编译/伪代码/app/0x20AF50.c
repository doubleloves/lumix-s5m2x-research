
uint8 F_20AF50(int4 param_1,uint8 param_2,int8 param_3)

{
  char cVar1;
  int2 iVar2;
  int8 iVar3;
  uint1 uVar4;
  xunknown2 xVar5;
  xunknown8 xVar6;
  int4 iVar7;
  
  uVar4 = func_0x00011cb8eaf0();
  iVar3 = iRam000000011cc411a0;
  if (uVar4 != 0) {
    if (uVar4 < 5) {
      return (uint8)(param_1 == 0xf000002);
    }
    if (uVar4 == 5) {
      if (param_1 == 0xf000002) {
        if (param_2 != 0xe) {
          if (param_2 < 0xf) {
            if (param_2 == 6) goto code_r0x00011cc41094;
            if (6 < param_2) {
              if (param_2 != 7) {
                if (param_2 != 10) {
                  return 1;
                }
                goto code_r0x00011cc41070;
              }
              goto code_r0x00011cc40fd8;
            }
            if (param_2 != 5) {
              return 1;
            }
          }
          else if (param_2 != 0x45) {
            if (param_2 < 0x46) {
              if (param_2 == 0xf) {
code_r0x00011cc41094:
                xVar5 = func_0x00011ccd3900(*(xunknown8 *)(iRam000000011cc411a0 + 0x4be8),
                                            *(xunknown2 *)(iRam000000011cc411a0 + 0x4bda),0,0);
                *(xunknown2 *)(iVar3 + 0x4bda) = xVar5;
                func_0x00011d035800();
                return 1;
              }
              if (param_2 != 0x12) {
                return 1;
              }
            }
            else {
              if (param_2 == 0x46) goto code_r0x00011cc41094;
              if (param_2 != 0x48) {
                return 1;
              }
            }
code_r0x00011cc40fd8:
            if (*(char *)(iRam000000011cc411a8 + 0x29d) == '\x01') {
              func_0x00011cc40d30();
              return 1;
            }
            func_0x00011cc40e30();
            return 1;
          }
        }
        xVar5 = func_0x00011ccd3920(*(xunknown8 *)(iRam000000011cc411a0 + 0x4be8),
                                    *(xunknown2 *)(iRam000000011cc411a0 + 0x4bda),0,0);
        *(xunknown2 *)(iVar3 + 0x4bda) = xVar5;
        func_0x00011d035800();
        return 1;
      }
      if (param_1 == 0xf000010) {
        iVar7 = (int4)param_2;
        if (iVar7 == 1) {
          param_2 = param_2 & 0xffffffff;
          if (*(int2 *)(param_3 + 0x10) != *(int2 *)(param_3 + 0x20)) {
            return param_2;
          }
          if (*(int2 *)(param_3 + 0x10) != 0x1011) {
            return param_2;
          }
          cVar1 = *(char *)(iRam000000011cc411a0 + 0x4be2);
joined_r0x00011cc4113c:
          if (cVar1 == '\x02') {
            *(int2 *)(iRam000000011cc411a0 + 0x4bda) = (int2)*(xunknown4 *)(param_3 + 0x14);
            func_0x00011d035800();
            return 1;
          }
          return param_2;
        }
        if (iVar7 == 0) {
          if (*(int2 *)(param_3 + 0x10) == 0x1011) {
            cVar1 = *(char *)(iRam000000011cc411a0 + 0x4be2);
            param_2 = 1;
            goto joined_r0x00011cc4113c;
          }
        }
        else if (iVar7 == 7) {
          iVar2 = *(int2 *)(param_3 + 0x10);
          if (iVar2 == 0x1004) {
code_r0x00011cc41070:
            func_0x00011d095770(7);
            func_0x00011cfd8310(1);
            xVar6 = func_0x00011d030990();
            func_0x00011d032a90(xVar6,0);
            return 1;
          }
          if ((iVar2 == 0x1011) || (iVar2 == 0x1002)) goto code_r0x00011cc40fd8;
        }
        return 1;
      }
    }
  }
  return 0;
}
