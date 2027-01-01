
xunknown8 F_758390(int8 param_1,uint4 *param_2,int8 *param_3,xunknown4 *param_4)

{
  int8 iVar1;
  uint1 uVar2;
  uint1 uVar3;
  uint2 uVar4;
  uint4 uVar5;
  char acStack_4 [4];
  
  do {
    while( true ) {
      uVar5 = F_758220(param_1,0x4d4d);
      iVar1 = param_1 + 2;
      uVar5 = uVar5 & 0xff;
      if (uVar5 != 0xdb) break;
code_r0x00011d18e4cc:
      uVar4 = F_758220(iVar1,0x4d4d);
      param_1 = iVar1 + (uint8)uVar4;
    }
    if (0xdb < uVar5) {
      if (uVar5 < 0xf0) {
        if ((uVar5 < 0xe0) && (uVar5 != 0xdd)) {
          return 0xffffffff;
        }
      }
      else if (uVar5 != 0xfe) {
        return 0xffffffff;
      }
      goto code_r0x00011d18e4cc;
    }
    if (uVar5 == 0xc4) goto code_r0x00011d18e4cc;
    if (uVar5 < 0xc5) {
      if (uVar5 != 0xc0) {
        return 0xffffffff;
      }
      uVar5 = F_758220(param_1 + 5,0x4d4d);
      param_2[1] = uVar5 & 0xffff;
      uVar5 = F_758220(param_1 + 7,0x4d4d);
      *param_2 = uVar5 & 0xffff;
      if ((((*(char *)(param_1 + 9) != '\x03') || (3 < *(uint1 *)(param_1 + 10))) ||
          (uVar2 = *(uint1 *)(param_1 + 0xd), 3 < uVar2)) || (uVar3 = *(uint1 *)(param_1 + 0x10), 3 < uVar3)) {
        return 0xffffffff;
      }
      acStack_4[(int4)(uint4)*(uint1 *)(param_1 + 10)] = *(char *)(param_1 + 0xb);
      acStack_4[(int4)(uint4)uVar2] = *(char *)(param_1 + 0xe);
      acStack_4[(int4)(uint4)uVar3] = *(char *)(param_1 + 0x11);
      if (acStack_4[1] == '!') {
        if (acStack_4[2] != '\x11') {
          return 0xffffffff;
        }
        if (acStack_4[3] != '\x11') {
          return 0xffffffff;
        }
        *param_4 = 1;
      }
      else if (acStack_4[1] == '\"') {
        if (acStack_4[2] != '\x11') {
          return 0xffffffff;
        }
        if (acStack_4[3] != '\x11') {
          return 0xffffffff;
        }
        *param_4 = 0;
      }
      else {
        if (acStack_4[1] != '\x11') {
          return 0xffffffff;
        }
        if (acStack_4[2] != '\x11') {
          return 0xffffffff;
        }
        if (acStack_4[3] != '\x11') {
          return 0xffffffff;
        }
        *param_4 = 2;
      }
      *param_3 = param_1 + 5;
      return 0;
    }
    if (1 < uVar5 - 0xd8) {
      return 0xffffffff;
    }
    param_1 = iVar1;
  } while( true );
}
