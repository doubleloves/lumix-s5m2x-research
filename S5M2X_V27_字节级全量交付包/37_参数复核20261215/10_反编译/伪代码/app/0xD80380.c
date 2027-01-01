
int4 F_D80380(int8 param_1)

{
  xunknown8 *pxVar1;
  uint4 *puVar2;
  uint4 *puVar3;
  int4 iVar4;
  int4 iVar5;
  int4 iVar6;
  code *pcVar7;
  xunknown2 xVar8;
  xunknown8 xVar9;
  uint4 uVar10;
  int8 iVar11;
  xunknown4 *pxVar12;
  uint4 uStack_fc;
  uint2 uStack_f8;
  xunknown2 xStack_f6;
  xunknown4 xStack_f4;
  xunknown1 axStack_ec [4];
  xunknown2 xStack_e8;
  xunknown4 xStack_e4;
  xunknown4 xStack_e0;
  xunknown4 xStack_dc;
  xunknown4 xStack_d8;
  xunknown8 xStack_d4;
  xunknown8 xStack_cc;
  xunknown4 xStack_c4;
  xunknown8 xStack_c0;
  xunknown8 xStack_b8;
  uint4 uStack_a8;
  xunknown4 xStack_a4;
  xunknown4 xStack_a0;
  uint4 uStack_9c;
  xunknown4 xStack_98;
  xunknown8 xStack_94;
  xunknown1 xStack_4;
  
  uStack_fc = 0;
  func_0x00011ca3625c(axStack_ec,0,0xec);
  pxVar1 = pxRam000000011d7b9cb8;
  if (((param_1 == 0) || (*(int8 *)(param_1 + 0x48) == 0)) || (*(int8 *)(param_1 + 200) == 0)) {
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar5 = func_0x00011da31800(&uStack_f8), iVar5 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0))
               )) {
        (*pcVar7)(xRam000000011d7b9cd0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x73,xRam000000011d7b9b70);
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x73,xRam000000011d7b9ce0,xRam000000011d7b9b70);
    return 0xd;
  }
  func_0x00011da31390(0xa7,0x83);
  func_0x00011d829ba0(9,1);
  puVar2 = puRam000000011d7b9cf0;
  *puRam000000011d7b9cf0 = *(uint4 *)(*(int8 *)(param_1 + 0x30) + 4);
  *(xunknown8 *)(puVar2 + 0xc6) = *(xunknown8 *)(param_1 + 0x40);
  *(xunknown8 *)(puVar2 + 200) = *(xunknown8 *)(param_1 + 0x48);
  *(xunknown8 *)(puVar2 + 0xe8) = *(xunknown8 *)(param_1 + 200);
  *(xunknown8 *)(puVar2 + 0x108) = *(xunknown8 *)(param_1 + 0x148);
  puVar2[0x265] = 1;
  *(int8 *)(puVar2 + 0x282) = param_1 + 0x1c;
  if (*(char *)(param_1 + 0x1c) != '\0') {
    func_0x00011dae9160();
    pxVar1 = pxRam000000011d7b9cb8;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 2 & 1) != 0) && (iVar5 = func_0x00011da31800(&uStack_f8), iVar5 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0))
               )) {
        xVar9 = 0x87;
code_r0x00011d7b7e70:
        (*pcVar7)(xRam000000011d7b9cf8,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,xVar9,xRam000000011d7b9b78);
      }
code_r0x00011d7b644c:
      *(int2 *)*pxRam000000011d7b9d00 = *(int2 *)*pxRam000000011d7b9d00 + 1;
    }
code_r0x00011d7b6464:
    iVar5 = 0xe;
    *(xunknown4 *)(param_1 + 0x10) = 0xb;
    goto code_r0x00011d7b6470;
  }
  func_0x00011da32910(8,0);
  puVar2[0x201] = 8;
  func_0x00011ca3625c(puVar2 + 0x206,0,0xdc);
  func_0x00011d731620(puVar2);
  func_0x00011d7b6240(*(xunknown8 *)(puVar2 + 0xc6),puVar2 + 1);
  func_0x00011d846780(0x100000);
  xVar8 = 0x18;
  if (*(int4 *)(*(int8 *)(puVar2 + 200) + 0x18) != 4) {
    xVar8 = 0x19;
  }
  *(xunknown2 *)(puVar2 + 2) = xVar8;
  func_0x00011d829cf0(9,puVar2[1]);
  func_0x00011d829e20(9,(int2)puVar2[2]);
  puVar2[4] = 1;
  pxVar1 = pxRam000000011d7b9cb8;
  iVar11 = *(int8 *)(puVar2 + 0xc6);
  if ((int2)puVar2[2] == 0x18) {
    if (*(int8 *)(iVar11 + 0x38) == 0) {
      xVar9 = 0;
      if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
             (iVar5 = func_0x00011da31800(&uStack_f8), iVar5 == 0)) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d7b9d10,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9d08,0x1c2,xRam000000011d7b9b28
                    ,*(xunknown8 *)(iVar11 + 0x38));
        }
        *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
        xVar9 = *(xunknown8 *)(iVar11 + 0x38);
      }
      func_0x00011ca37134(0,xRam000000011d7b9ce8,0x1c2,xRam000000011d7b9d18,xRam000000011d7b9b28,xVar9);
    }
    else if (*(int8 *)(*(int8 *)(puVar2 + 200) + 0x20) == 0) {
      xVar9 = 0;
      if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
            (iVar5 = func_0x00011da31800(&uStack_f8), iVar5 == 0)) &&
           (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
          (*pcVar7)(xRam000000011d7b9d20,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9d08,0x1c9,xRam000000011d7b9b28
                    ,*(xunknown8 *)(*(int8 *)(puVar2 + 200) + 0x20));
        }
        *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
        xVar9 = *(xunknown8 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x20);
      }
      func_0x00011ca37134(0,xRam000000011d7b9ce8,0x1c9,xRam000000011d7b9d28,xRam000000011d7b9b28,xVar9);
    }
    else {
      iVar5 = *(int4 *)(iVar11 + 0x180);
      uVar10 = *(uint4 *)(iVar11 + 0x184);
      if (uVar10 == 0) {
        if (iVar5 == 0) goto code_r0x00011d7b71f8;
      }
      else if (iVar5 == (uVar10 + 0x1f & 0xffffffe0) * 2) goto code_r0x00011d7b71dc;
      if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
            (iVar5 = func_0x00011da31800(&uStack_f8), iVar5 == 0)) &&
           (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
          (*pcVar7)(xRam000000011d7b9d30,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9d08,0x1d0,xRam000000011d7b9ba8
                    ,*(xunknown4 *)(iVar11 + 0x184),*(xunknown4 *)(iVar11 + 0x180));
        }
        *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
        iVar5 = *(int4 *)(iVar11 + 0x180);
        uVar10 = *(uint4 *)(iVar11 + 0x184);
      }
      func_0x00011ca37134(0,xRam000000011d7b9ce8,0x1d0,xRam000000011d7b9d38,xRam000000011d7b9ba8,uVar10,iVar5);
    }
  }
  else if (*(int8 *)(iVar11 + 0x38) == 0) {
    xVar9 = 0;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
           (iVar5 = func_0x00011da31800(&uStack_f8), iVar5 == 0)) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d7b9d40,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9d08,0x1d8,xRam000000011d7b9b28,
                  *(xunknown8 *)(iVar11 + 0x38));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
      xVar9 = *(xunknown8 *)(iVar11 + 0x38);
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x1d8,xRam000000011d7b9d48,xRam000000011d7b9b28,xVar9);
  }
  else if (*(int8 *)(*(int8 *)(puVar2 + 200) + 0x20) == 0) {
    xVar9 = 0;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar5 = func_0x00011da31800(&uStack_f8), iVar5 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0))
               )) {
        (*pcVar7)(xRam000000011d7b9d50,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9d08,0x1df,xRam000000011d7b9b28,
                  *(xunknown8 *)(*(int8 *)(puVar2 + 200) + 0x20));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
      xVar9 = *(xunknown8 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x20);
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x1df,xRam000000011d7b9d58,xRam000000011d7b9b28,xVar9);
  }
  else {
    uVar10 = *(uint4 *)(iVar11 + 0x184);
    if (uVar10 != 0) {
code_r0x00011d7b71dc:
      if (*(int4 *)(iVar11 + 0x188) - 1U < 0x21c0 && uVar10 < 0x3e81) {
        iVar11 = *(int8 *)(puRam000000011d7b9cf0 + 200);
        uVar10 = *(uint4 *)(iVar11 + 0x16c);
        if ((uVar10 == 0) || (0x21bf < *(int4 *)(iVar11 + 0x170) - 1U || 16000 < uVar10)) {
          if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
            if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
                 (iVar5 = func_0x00011da31800(&uStack_f8), iVar5 == 0)) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
               (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
              (*pcVar7)(xRam000000011d7b9d70,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9d08,0x1f6,
                        xRam000000011d7b9b48,*(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x16c),
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x170));
            }
            *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
            iVar11 = *(int8 *)(puRam000000011d7b9cf0 + 200);
            uVar10 = *(uint4 *)(iVar11 + 0x16c);
          }
          func_0x00011ca37134(0,xRam000000011d7b9ce8,0x1f6,xRam000000011d7b9d78,xRam000000011d7b9b48,uVar10,
                              *(xunknown4 *)(iVar11 + 0x170));
        }
        goto code_r0x00011d7b7264;
      }
    }
code_r0x00011d7b71f8:
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar5 = func_0x00011da31800(&uStack_f8), iVar5 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0))
               )) {
        (*pcVar7)(xRam000000011d7b9d60,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9d08,0x1eb,xRam000000011d7b9b48,
                  *(xunknown4 *)(iVar11 + 0x184),*(xunknown4 *)(iVar11 + 0x188));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x1eb,xRam000000011d7b9d68,xRam000000011d7b9b48,
                        *(xunknown4 *)(iVar11 + 0x184),*(xunknown4 *)(iVar11 + 0x188));
  }
code_r0x00011d7b7264:
  puVar2 = puRam000000011d7b9cf0;
  iVar5 = func_0x00011d6fe520(puRam000000011d7b9cf0);
  if (iVar5 == 0) {
    iVar11 = *(int8 *)(puVar2 + 0xc6);
    if (*(code **)(iVar11 + 0xbd0) != (code *)0x0) {
      xStack_e8 = (xunknown2)puVar2[2];
      xStack_d4 = *(xunknown8 *)(iVar11 + 0x28);
      xStack_cc = *(xunknown8 *)(iVar11 + 0x30);
      xStack_e4 = 1;
      xStack_dc = 0;
      xStack_d8 = 0;
      xStack_c4 = 0;
      xStack_e0 = 0xe;
      xStack_c0 = *(xunknown8 *)(*(int8 *)(puVar2 + 200) + 0x10);
      xStack_b8 = *(xunknown8 *)(*(int8 *)(puVar2 + 200) + 0x18);
      if (*(int4 *)(iVar11 + 0x184) == 0) {
        uStack_a8 = 0;
      }
      else {
        uStack_a8 = *(int4 *)(iVar11 + 0x184) + 0x1fU & 0xffffffe0;
      }
      xStack_94 = 0;
      xStack_a4 = *(xunknown4 *)(iVar11 + 0x188);
      xStack_a0 = 0x101;
      xStack_4 = (xunknown1)puRam000000011d7b9cf0[0x1ff];
      uStack_9c = uStack_a8;
      xStack_98 = xStack_a4;
      (**(code **)(iVar11 + 0xbd0))(*(xunknown8 *)(iVar11 + 0xbc8),axStack_ec);
    }
    puVar2 = puRam000000011d7b9cf0;
    pxVar12 = *(xunknown4 **)(param_1 + 200);
    *pxVar12 = **(xunknown4 **)(param_1 + 0x48);
    *(xunknown4 *)(*(int8 *)(param_1 + 200) + 4) = *(xunknown4 *)(*(int8 *)(param_1 + 0x48) + 4);
    func_0x00011ca370a4(pxVar12 + 2,*(int8 *)(puVar2 + 0xc6) + 0x28,0x178);
    xVar9 = *(xunknown8 *)(*(int8 *)(puVar2 + 200) + 0x18);
    *(xunknown8 *)(pxVar12 + 2) = *(xunknown8 *)(*(int8 *)(puVar2 + 200) + 0x10);
    *(xunknown8 *)(pxVar12 + 4) = xVar9;
    if ((int2)puVar2[2] == 0x18) {
      iVar5 = pxVar12[0x59];
      uVar10 = iVar5 + 0x1fU & 0xffffffe0;
      if (iVar5 == 0) {
        uVar10 = 0;
      }
      *(int2 *)((int8)pxVar12 + 0x172) = ((int2)uVar10 - (int2)iVar5) + *(int2 *)((int8)pxVar12 + 0x172);
      pxVar12[0x59] = uVar10;
      *(xunknown8 *)(pxVar12 + 6) = *(xunknown8 *)(*(int8 *)(puVar2 + 200) + 0x20);
    }
    else {
      uVar10 = pxVar12[0x59];
      *(xunknown8 *)(pxVar12 + 6) = *(xunknown8 *)(*(int8 *)(puVar2 + 200) + 0x20);
    }
    pxVar12[0x5f] = 2;
    F_CF9730(*(xunknown8 *)(pxVar12 + 2),*(xunknown8 *)(pxVar12 + 4),pxVar12[0x5e],2,uVar10,&uStack_f8);
    pxVar12[0x58] = (uint4)uStack_f8;
    iVar11 = *(int8 *)(param_1 + 200);
    xVar9 = *(xunknown8 *)(*(int8 *)(param_1 + 0x40) + 0xb00);
    *(xunknown8 *)(iVar11 + 0x2f8) = *(xunknown8 *)(*(int8 *)(param_1 + 0x40) + 0xaf8);
    *(xunknown8 *)(iVar11 + 0x300) = xVar9;
    iVar5 = func_0x00011d82a090(0,param_1,0);
    puVar3 = puRam000000011d7b9d80;
    puVar2 = puRam000000011d7b9cf0;
    if (iVar5 == 0) {
      *puRam000000011d7b9d80 = puRam000000011d7b9cf0[0x265];
      *(uint4 **)(puVar3 + 2) = puVar2;
      func_0x00011d4f3740(xRam000000011d7b9d88);
      iVar5 = func_0x00011d6fe840(puVar2);
      if (iVar5 == 0) {
        func_0x00011d829ba0(9,3);
        func_0x00011da31390(0xa7,0x84);
        func_0x00011da32910(8,0xfffffffb);
        uVar10 = 0;
        while (iVar5 = func_0x00011da32e30(8,4,1,&uStack_fc,1000), iVar5 == 0) {
          uVar10 = uVar10 | uStack_fc;
          if (*(char *)(param_1 + 0x1c) != '\0') {
            func_0x00011dae9160();
            pxVar1 = pxRam000000011d7b9cb8;
            if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) == 0) goto code_r0x00011d7b6464;
            if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 2 & 1) == 0) ||
                 (iVar5 = func_0x00011da31800(&uStack_f8), iVar5 != 0)) || ((*(uint2 *)*pxVar1 >> 1 & 1) == 0)) ||
               (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 == (code *)0x0)) goto code_r0x00011d7b644c;
            xVar9 = 0x114;
            goto code_r0x00011d7b7e70;
          }
          if ((uVar10 >> 2 & 1) != 0) {
            func_0x00011da31390(0xa7,0x83);
            iVar5 = func_0x00011d78f2c0(puRam000000011d7b9cf0,uStack_fc & 4,param_1);
            *(xunknown4 *)(param_1 + 0x10) = 0xb;
            if (iVar5 == 0) goto code_r0x00011d7b70e4;
            goto code_r0x00011d7b6470;
          }
          func_0x00011da32910(8,~uStack_fc);
        }
        iVar4 = iVar5;
        if (iVar5 == 0xc) {
          iVar4 = func_0x00011d8463b0(~uVar10 & 4);
          *(uint4 *)(param_1 + 0x1f8) = ~uVar10 & 4;
        }
        pxVar1 = pxRam000000011d7b9cb8;
        if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
          if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
              (iVar6 = func_0x00011da31800(&uStack_f8), iVar6 == 0)) &&
             (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0))))
          {
            if (iVar4 == 0) {
              xVar9 = xRam000000011d7b9b10;
            }
            else if (iVar4 == 1) {
              xVar9 = xRam000000011d7b9b08;
            }
            else if (iVar4 == 2) {
              xVar9 = xRam000000011d7b9b18;
            }
            else if (iVar4 == 3) {
              xVar9 = xRam000000011d7b9b20;
            }
            else if (iVar4 == 4) {
              xVar9 = xRam000000011d7b9b28;
            }
            else if (iVar4 == 5) {
              xVar9 = xRam000000011d7b9b30;
            }
            else if (iVar4 == 6) {
              xVar9 = xRam000000011d7b9b38;
            }
            else if (iVar4 == 7) {
              xVar9 = xRam000000011d7b9b40;
            }
            else if (iVar4 == 8) {
              xVar9 = xRam000000011d7b9b48;
            }
            else if (iVar4 == 9) {
              xVar9 = xRam000000011d7b9b50;
            }
            else if (iVar4 == 10) {
              xVar9 = xRam000000011d7b9b58;
            }
            else if (iVar4 == 0xb) {
              xVar9 = xRam000000011d7b9b60;
            }
            else if (iVar4 == 0xc) {
              xVar9 = xRam000000011d7b9b68;
            }
            else if (iVar4 == 0xd) {
              xVar9 = xRam000000011d7b9b70;
            }
            else if (iVar4 == 0xe) {
              xVar9 = xRam000000011d7b9b78;
            }
            else if (iVar4 == 0xf) {
              xVar9 = xRam000000011d7b9b80;
            }
            else if (iVar4 == 0x10) {
              xVar9 = xRam000000011d7b9b88;
            }
            else if (iVar4 == 0x11) {
              xVar9 = xRam000000011d7b9b90;
            }
            else if (iVar4 == 0x12) {
              xVar9 = xRam000000011d7b9b98;
            }
            else if (iVar4 == 0x13) {
              xVar9 = xRam000000011d7b9ba0;
            }
            else if (iVar4 == 0x14) {
              xVar9 = xRam000000011d7b9ba8;
            }
            else if (iVar4 == 0x15) {
              xVar9 = xRam000000011d7b9bb0;
            }
            else if (iVar4 == 0x16) {
              xVar9 = xRam000000011d7b9bb8;
            }
            else if (iVar4 == 0x17) {
              xVar9 = xRam000000011d7b9bc0;
            }
            else if (iVar4 == 0x18) {
              xVar9 = xRam000000011d7b9bc8;
            }
            else if (iVar4 == 0x19) {
              xVar9 = xRam000000011d7b9bd0;
            }
            else if (iVar4 == 0x1a) {
              xVar9 = xRam000000011d7b9bd8;
            }
            else if (iVar4 == 0x1b) {
              xVar9 = xRam000000011d7b9be0;
            }
            else if (iVar4 == 0x1c) {
              xVar9 = xRam000000011d7b9be8;
            }
            else if (iVar4 == 0x1d) {
              xVar9 = xRam000000011d7b9bf0;
            }
            else if (iVar4 == 0x1e) {
              xVar9 = xRam000000011d7b9bf8;
            }
            else if (iVar4 == 0x1f) {
              xVar9 = xRam000000011d7b9c00;
            }
            else if (iVar4 == 0x20) {
              xVar9 = xRam000000011d7b9c08;
            }
            else if (iVar4 == 0x21) {
              xVar9 = xRam000000011d7b9c10;
            }
            else if (iVar4 == 0x22) {
              xVar9 = xRam000000011d7b9c18;
            }
            else if (iVar4 == 0x23) {
              xVar9 = xRam000000011d7b9c20;
            }
            else if (iVar4 == 0x24) {
              xVar9 = xRam000000011d7b9c28;
            }
            else if (iVar4 == 0x25) {
              xVar9 = xRam000000011d7b9c30;
            }
            else if (iVar4 == 0x26) {
              xVar9 = xRam000000011d7b9c38;
            }
            else if (iVar4 == 0x27) {
              xVar9 = xRam000000011d7b9c40;
            }
            else if (iVar4 == 0x28) {
              xVar9 = xRam000000011d7b9c48;
            }
            else if (iVar4 == 0x29) {
              xVar9 = xRam000000011d7b9c50;
            }
            else if (iVar4 == 0x2a) {
              xVar9 = xRam000000011d7b9c58;
            }
            else if (iVar4 == 0x2b) {
              xVar9 = xRam000000011d7b9c60;
            }
            else if (iVar4 == 0x2c) {
              xVar9 = xRam000000011d7b9c68;
            }
            else if (iVar4 == 0x2d) {
              xVar9 = xRam000000011d7b9c70;
            }
            else if (iVar4 == 0x2e) {
              xVar9 = xRam000000011d7b9c78;
            }
            else if (iVar4 == 0x2f) {
              xVar9 = xRam000000011d7b9c80;
            }
            else if (iVar4 == 0x30) {
              xVar9 = xRam000000011d7b9c88;
            }
            else if (iVar4 == 0x31) {
              xVar9 = xRam000000011d7b9c90;
            }
            else if (iVar4 == 0x32) {
              xVar9 = xRam000000011d7b9c98;
            }
            else if (iVar4 == 0x33) {
              xVar9 = xRam000000011d7b9ca0;
            }
            else {
              xVar9 = xRam000000011d7b9cb0;
              if (iVar4 != 0x34) {
                xVar9 = xRam000000011d7b9ca8;
              }
            }
            (*pcVar7)(xRam000000011d7b9cd0,CONCAT44(xStack_f4,CONCAT22(xStack_f6,uStack_f8)),xRam000000011d7b9cc8,
                      0x10e,xVar9);
          }
          *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
        }
        if (iVar4 == 0) {
          xVar9 = xRam000000011d7b9b10;
        }
        else if (iVar4 == 1) {
          xVar9 = xRam000000011d7b9b08;
        }
        else if (iVar4 == 2) {
          xVar9 = xRam000000011d7b9b18;
        }
        else if (iVar4 == 3) {
          xVar9 = xRam000000011d7b9b20;
        }
        else if (iVar4 == 4) {
          xVar9 = xRam000000011d7b9b28;
        }
        else if (iVar4 == 5) {
          xVar9 = xRam000000011d7b9b30;
        }
        else if (iVar4 == 6) {
          xVar9 = xRam000000011d7b9b38;
        }
        else if (iVar4 == 7) {
          xVar9 = xRam000000011d7b9b40;
        }
        else if (iVar4 == 8) {
          xVar9 = xRam000000011d7b9b48;
        }
        else if (iVar4 == 9) {
          xVar9 = xRam000000011d7b9b50;
        }
        else if (iVar4 == 10) {
          xVar9 = xRam000000011d7b9b58;
        }
        else if (iVar4 == 0xb) {
          xVar9 = xRam000000011d7b9b60;
        }
        else if (iVar4 == 0xc) {
          xVar9 = xRam000000011d7b9b68;
        }
        else if (iVar4 == 0xd) {
          xVar9 = xRam000000011d7b9b70;
        }
        else if (iVar4 == 0xe) {
          xVar9 = xRam000000011d7b9b78;
        }
        else if (iVar4 == 0xf) {
          xVar9 = xRam000000011d7b9b80;
        }
        else if (iVar4 == 0x10) {
          xVar9 = xRam000000011d7b9b88;
        }
        else if (iVar4 == 0x11) {
          xVar9 = xRam000000011d7b9b90;
        }
        else if (iVar4 == 0x12) {
          xVar9 = xRam000000011d7b9b98;
        }
        else if (iVar4 == 0x13) {
          xVar9 = xRam000000011d7b9ba0;
        }
        else if (iVar4 == 0x14) {
          xVar9 = xRam000000011d7b9ba8;
        }
        else if (iVar4 == 0x15) {
          xVar9 = xRam000000011d7b9bb0;
        }
        else if (iVar4 == 0x16) {
          xVar9 = xRam000000011d7b9bb8;
        }
        else if (iVar4 == 0x17) {
          xVar9 = xRam000000011d7b9bc0;
        }
        else if (iVar4 == 0x18) {
          xVar9 = xRam000000011d7b9bc8;
        }
        else if (iVar4 == 0x19) {
          xVar9 = xRam000000011d7b9bd0;
        }
        else if (iVar4 == 0x1a) {
          xVar9 = xRam000000011d7b9bd8;
        }
        else if (iVar4 == 0x1b) {
          xVar9 = xRam000000011d7b9be0;
        }
        else if (iVar4 == 0x1c) {
          xVar9 = xRam000000011d7b9be8;
        }
        else if (iVar4 == 0x1d) {
          xVar9 = xRam000000011d7b9bf0;
        }
        else if (iVar4 == 0x1e) {
          xVar9 = xRam000000011d7b9bf8;
        }
        else if (iVar4 == 0x1f) {
          xVar9 = xRam000000011d7b9c00;
        }
        else if (iVar4 == 0x20) {
          xVar9 = xRam000000011d7b9c08;
        }
        else if (iVar4 == 0x21) {
          xVar9 = xRam000000011d7b9c10;
        }
        else if (iVar4 == 0x22) {
          xVar9 = xRam000000011d7b9c18;
        }
        else if (iVar4 == 0x23) {
          xVar9 = xRam000000011d7b9c20;
        }
        else if (iVar4 == 0x24) {
          xVar9 = xRam000000011d7b9c28;
        }
        else if (iVar4 == 0x25) {
          xVar9 = xRam000000011d7b9c30;
        }
        else if (iVar4 == 0x26) {
          xVar9 = xRam000000011d7b9c38;
        }
        else if (iVar4 == 0x27) {
          xVar9 = xRam000000011d7b9c40;
        }
        else if (iVar4 == 0x28) {
          xVar9 = xRam000000011d7b9c48;
        }
        else if (iVar4 == 0x29) {
          xVar9 = xRam000000011d7b9c50;
        }
        else if (iVar4 == 0x2a) {
          xVar9 = xRam000000011d7b9c58;
        }
        else if (iVar4 == 0x2b) {
          xVar9 = xRam000000011d7b9c60;
        }
        else if (iVar4 == 0x2c) {
          xVar9 = xRam000000011d7b9c68;
        }
        else if (iVar4 == 0x2d) {
          xVar9 = xRam000000011d7b9c70;
        }
        else if (iVar4 == 0x2e) {
          xVar9 = xRam000000011d7b9c78;
        }
        else if (iVar4 == 0x2f) {
          xVar9 = xRam000000011d7b9c80;
        }
        else if (iVar4 == 0x30) {
          xVar9 = xRam000000011d7b9c88;
        }
        else if (iVar4 == 0x31) {
          xVar9 = xRam000000011d7b9c90;
        }
        else if (iVar4 == 0x32) {
          xVar9 = xRam000000011d7b9c98;
        }
        else if (iVar4 == 0x33) {
          xVar9 = xRam000000011d7b9ca0;
        }
        else {
          xVar9 = xRam000000011d7b9cb0;
          if (iVar4 != 0x34) {
            xVar9 = xRam000000011d7b9ca8;
          }
        }
        func_0x00011ca37134(0,xRam000000011d7b9ce8,0x10e,xRam000000011d7b9ce0,xVar9);
      }
    }
  }
  *(xunknown4 *)(param_1 + 0x10) = 0xb;
code_r0x00011d7b6470:
  pxVar1 = pxRam000000011d7b9cb8;
  if (*(char *)(param_1 + 0x1c) == '\0') {
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0))
               )) {
        (*pcVar7)(xRam000000011d7b9d90,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x12a);
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x12a,xRam000000011d7b9d98);
    pxVar1 = pxRam000000011d7b9cb8;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0))
               )) {
        (*pcVar7)(xRam000000011d7b9da0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,299,
                  *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x30));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    puVar2 = puRam000000011d7b9cf0;
    func_0x00011ca37134(0,xRam000000011d7b9ce8,299,xRam000000011d7b9da8,
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x30));
    pxVar1 = pxRam000000011d7b9cb8;
    if ((int2)puVar2[2] == 0x18) {
      if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
             (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d7b9db0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x12d,
                    *(xunknown8 *)(*(int8 *)(puVar2 + 0xc6) + 0x38));
        }
        *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
      }
      func_0x00011ca37134(0,xRam000000011d7b9ce8,0x12d,xRam000000011d7b9db8,
                          *(xunknown8 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x38));
    }
    else {
      if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
            (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) &&
           (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
          (*pcVar7)(xRam000000011d7b9db0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x130,
                    *(xunknown8 *)(*(int8 *)(puVar2 + 0xc6) + 0x38));
        }
        *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
      }
      func_0x00011ca37134(0,xRam000000011d7b9ce8,0x130,xRam000000011d7b9db8,
                          *(xunknown8 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x38));
    }
    pxVar1 = pxRam000000011d7b9cb8;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0))
               )) {
        (*pcVar7)(xRam000000011d7b9dc0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x132,
                  *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x184));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    puVar2 = puRam000000011d7b9cf0;
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x132,xRam000000011d7b9dc8,
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x184));
    pxVar1 = pxRam000000011d7b9cb8;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
           (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d7b9dd0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x133,
                  *(xunknown4 *)(*(int8 *)(puVar2 + 0xc6) + 0x188));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    puVar2 = puRam000000011d7b9cf0;
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x133,xRam000000011d7b9dd8,
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x188));
    pxVar1 = pxRam000000011d7b9cb8;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0))
               )) {
        (*pcVar7)(xRam000000011d7b9de0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x134,
                  *(xunknown4 *)(*(int8 *)(puVar2 + 0xc6) + 0x180));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x134,xRam000000011d7b9de8,
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x180));
    pxVar1 = pxRam000000011d7b9cb8;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0))
               )) {
        (*pcVar7)(xRam000000011d7b9df0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x135,
                  *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x19c));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x135,xRam000000011d7b9df8,
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x19c));
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
           (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) &&
          ((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d7b9e00,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x136,
                  *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 400));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x136,xRam000000011d7b9e08,
                        *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 400));
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0 &&
                (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
        (*pcVar7)(xRam000000011d7b9e10,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x137,
                  *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x192));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x137,xRam000000011d7b9e18,
                        *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x192));
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0 &&
                (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
        (*pcVar7)(xRam000000011d7b9e20,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x138,
                  *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x194));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x138,xRam000000011d7b9e28,
                        *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x194));
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
           (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) &&
          ((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d7b9e30,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x139,
                  *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x196));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x139,xRam000000011d7b9e38,
                        *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xc6) + 0x196));
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0 &&
                (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
        (*pcVar7)(xRam000000011d7b9e40,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x13b);
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x13b,xRam000000011d7b9e48);
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0 &&
                (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
        (*pcVar7)(xRam000000011d7b9da0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x13c,
                  *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x18));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x13c,xRam000000011d7b9da8,
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x18));
    if ((int2)puRam000000011d7b9cf0[2] == 0x18) {
      if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
             (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) &&
            ((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d7b9db0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x13e,
                    *(xunknown8 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x20));
        }
        *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
      }
      func_0x00011ca37134(0,xRam000000011d7b9ce8,0x13e,xRam000000011d7b9db8,
                          *(xunknown8 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x20));
    }
    else {
      if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
            (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) &&
           (((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0 &&
            (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
          (*pcVar7)(xRam000000011d7b9db0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x141,
                    *(xunknown8 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x20));
        }
        *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
      }
      func_0x00011ca37134(0,xRam000000011d7b9ce8,0x141,xRam000000011d7b9db8,
                          *(xunknown8 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x20));
    }
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0 &&
                (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
        (*pcVar7)(xRam000000011d7b9dc0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x143,
                  *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x16c));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x143,xRam000000011d7b9dc8,
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x16c));
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
           (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) &&
          ((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d7b9dd0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x144,
                  *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x170));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x144,xRam000000011d7b9dd8,
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x170));
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0 &&
                (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
        (*pcVar7)(xRam000000011d7b9de0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x145,
                  *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x168));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x145,xRam000000011d7b9de8,
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x168));
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0 &&
                (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
        (*pcVar7)(xRam000000011d7b9df0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x146,
                  *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x184));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x146,xRam000000011d7b9df8,
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x184));
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
           (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) &&
          ((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d7b9e00,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x147,
                  *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x178));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x147,xRam000000011d7b9e08,
                        *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x178));
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0 &&
                (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
        (*pcVar7)(xRam000000011d7b9e10,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x148,
                  *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x17a));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x148,xRam000000011d7b9e18,
                        *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x17a));
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0 &&
                (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
        (*pcVar7)(xRam000000011d7b9e20,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x149,
                  *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x17c));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x149,xRam000000011d7b9e28,
                        *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x17c));
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
           (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) &&
          ((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d7b9e30,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x14a,
                  *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x17e));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x14a,xRam000000011d7b9e38,
                        *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 200) + 0x17e));
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0 &&
                (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
        (*pcVar7)(xRam000000011d7b9e50,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x14c);
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x14c,xRam000000011d7b9e58);
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxRam000000011d7b9cb8 >> 1 & 1) != 0 &&
                (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
        (*pcVar7)(xRam000000011d7b9da0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x14d,
                  *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x10));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x14d,xRam000000011d7b9da8,
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x10));
    pxVar1 = pxRam000000011d7b9cb8;
    if ((int2)puRam000000011d7b9cf0[2] == 0x18) {
      if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
        if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
             (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
           (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
          (*pcVar7)(xRam000000011d7b9db0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x14f,
                    *(xunknown8 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x18));
        }
        *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
      }
      func_0x00011ca37134(0,xRam000000011d7b9ce8,0x14f,xRam000000011d7b9db8,
                          *(xunknown8 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x18));
      pxVar1 = pxRam000000011d7b9cb8;
      if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
            (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) &&
           (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
          (*pcVar7)(xRam000000011d7b9e60,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x150,
                    *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x20));
        }
        *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
      }
      func_0x00011ca37134(0,xRam000000011d7b9ce8,0x150,xRam000000011d7b9e68,
                          *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x20));
    }
    else {
      if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
        if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
            (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) &&
           (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)))) {
          (*pcVar7)(xRam000000011d7b9db0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x153,
                    *(xunknown8 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x18));
        }
        *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
      }
      func_0x00011ca37134(0,xRam000000011d7b9ce8,0x153,xRam000000011d7b9db8,
                          *(xunknown8 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x18));
    }
    pxVar1 = pxRam000000011d7b9cb8;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
           (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d7b9dc0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x155,
                  *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x164));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    puVar2 = puRam000000011d7b9cf0;
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x155,xRam000000011d7b9dc8,
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x164));
    pxVar1 = pxRam000000011d7b9cb8;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0))
               )) {
        (*pcVar7)(xRam000000011d7b9dd0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x156,
                  *(xunknown4 *)(*(int8 *)(puVar2 + 0xe8) + 0x168));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    puVar2 = puRam000000011d7b9cf0;
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x156,xRam000000011d7b9dd8,
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x168));
    pxVar1 = pxRam000000011d7b9cb8;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0))
               )) {
        (*pcVar7)(xRam000000011d7b9de0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x157,
                  *(xunknown4 *)(*(int8 *)(puVar2 + 0xe8) + 0x160));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    puVar2 = puRam000000011d7b9cf0;
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x157,xRam000000011d7b9de8,
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x160));
    pxVar1 = pxRam000000011d7b9cb8;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
           (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d7b9df0,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x158,
                  *(xunknown4 *)(*(int8 *)(puVar2 + 0xe8) + 0x17c));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    puVar2 = puRam000000011d7b9cf0;
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x158,xRam000000011d7b9df8,
                        *(xunknown4 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x17c));
    pxVar1 = pxRam000000011d7b9cb8;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0))
               )) {
        (*pcVar7)(xRam000000011d7b9e00,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x159,
                  *(xunknown2 *)(*(int8 *)(puVar2 + 0xe8) + 0x170));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    puVar2 = puRam000000011d7b9cf0;
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x159,xRam000000011d7b9e08,
                        *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x170));
    pxVar1 = pxRam000000011d7b9cb8;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0))
               )) {
        (*pcVar7)(xRam000000011d7b9e10,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x15a,
                  *(xunknown2 *)(*(int8 *)(puVar2 + 0xe8) + 0x172));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    puVar2 = puRam000000011d7b9cf0;
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x15a,xRam000000011d7b9e18,
                        *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x172));
    pxVar1 = pxRam000000011d7b9cb8;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
           (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        (*pcVar7)(xRam000000011d7b9e20,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x15b,
                  *(xunknown2 *)(*(int8 *)(puVar2 + 0xe8) + 0x174));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    puVar2 = puRam000000011d7b9cf0;
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x15b,xRam000000011d7b9e28,
                        *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x174));
    pxVar1 = pxRam000000011d7b9cb8;
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if ((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) && (iVar4 = func_0x00011da31800(&uStack_f8), iVar4 == 0)
          ) && (((*(uint2 *)*pxVar1 >> 1 & 1) != 0 && (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0))
               )) {
        (*pcVar7)(xRam000000011d7b9e30,CONCAT22(xStack_f6,uStack_f8),xRam000000011d7b9cc8,0x15c,
                  *(xunknown2 *)(*(int8 *)(puVar2 + 0xe8) + 0x176));
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x15c,xRam000000011d7b9e38,
                        *(xunknown2 *)(*(int8 *)(puRam000000011d7b9cf0 + 0xe8) + 0x176));
  }
code_r0x00011d7b70e4:
  func_0x00011d848940(0x100000);
  func_0x00011d829ba0(9,0);
  if ((*(char *)(param_1 + 0x1c) != '\0') &&
     (iVar4 = func_0x00011da323f0(8,0x80000000), pxVar1 = pxRam000000011d7b9cb8, iVar4 != 0)) {
    if ((*(uint2 *)*pxRam000000011d7b9cb8 >> 0xc & 1) != 0) {
      if (((((*(uint2 *)*pxRam000000011d7b9cc0 >> 1 & 1) != 0) &&
           (iVar6 = func_0x00011da31800(&uStack_f8), iVar6 == 0)) && ((*(uint2 *)*pxVar1 >> 1 & 1) != 0)) &&
         (pcVar7 = (code *)func_0x00011ca368dc(), pcVar7 != (code *)0x0)) {
        if (iVar4 == 1) {
          xVar9 = xRam000000011d7b9b08;
        }
        else if (iVar4 == 2) {
          xVar9 = xRam000000011d7b9b18;
        }
        else if (iVar4 == 3) {
          xVar9 = xRam000000011d7b9b20;
        }
        else if (iVar4 == 4) {
          xVar9 = xRam000000011d7b9b28;
        }
        else if (iVar4 == 5) {
          xVar9 = xRam000000011d7b9b30;
        }
        else if (iVar4 == 6) {
          xVar9 = xRam000000011d7b9b38;
        }
        else if (iVar4 == 7) {
          xVar9 = xRam000000011d7b9b40;
        }
        else if (iVar4 == 8) {
          xVar9 = xRam000000011d7b9b48;
        }
        else if (iVar4 == 9) {
          xVar9 = xRam000000011d7b9b50;
        }
        else if (iVar4 == 10) {
          xVar9 = xRam000000011d7b9b58;
        }
        else if (iVar4 == 0xb) {
          xVar9 = xRam000000011d7b9b60;
        }
        else if (iVar4 == 0xc) {
          xVar9 = xRam000000011d7b9b68;
        }
        else if (iVar4 == 0xd) {
          xVar9 = xRam000000011d7b9b70;
        }
        else if (iVar4 == 0xe) {
          xVar9 = xRam000000011d7b9b78;
        }
        else if (iVar4 == 0xf) {
          xVar9 = xRam000000011d7b9b80;
        }
        else if (iVar4 == 0x10) {
          xVar9 = xRam000000011d7b9b88;
        }
        else if (iVar4 == 0x11) {
          xVar9 = xRam000000011d7b9b90;
        }
        else if (iVar4 == 0x12) {
          xVar9 = xRam000000011d7b9b98;
        }
        else if (iVar4 == 0x13) {
          xVar9 = xRam000000011d7b9ba0;
        }
        else if (iVar4 == 0x14) {
          xVar9 = xRam000000011d7b9ba8;
        }
        else if (iVar4 == 0x15) {
          xVar9 = xRam000000011d7b9bb0;
        }
        else if (iVar4 == 0x16) {
          xVar9 = xRam000000011d7b9bb8;
        }
        else if (iVar4 == 0x17) {
          xVar9 = xRam000000011d7b9bc0;
        }
        else if (iVar4 == 0x18) {
          xVar9 = xRam000000011d7b9bc8;
        }
        else if (iVar4 == 0x19) {
          xVar9 = xRam000000011d7b9bd0;
        }
        else if (iVar4 == 0x1a) {
          xVar9 = xRam000000011d7b9bd8;
        }
        else if (iVar4 == 0x1b) {
          xVar9 = xRam000000011d7b9be0;
        }
        else if (iVar4 == 0x1c) {
          xVar9 = xRam000000011d7b9be8;
        }
        else if (iVar4 == 0x1d) {
          xVar9 = xRam000000011d7b9bf0;
        }
        else if (iVar4 == 0x1e) {
          xVar9 = xRam000000011d7b9bf8;
        }
        else if (iVar4 == 0x1f) {
          xVar9 = xRam000000011d7b9c00;
        }
        else if (iVar4 == 0x20) {
          xVar9 = xRam000000011d7b9c08;
        }
        else if (iVar4 == 0x21) {
          xVar9 = xRam000000011d7b9c10;
        }
        else if (iVar4 == 0x22) {
          xVar9 = xRam000000011d7b9c18;
        }
        else if (iVar4 == 0x23) {
          xVar9 = xRam000000011d7b9c20;
        }
        else if (iVar4 == 0x24) {
          xVar9 = xRam000000011d7b9c28;
        }
        else if (iVar4 == 0x25) {
          xVar9 = xRam000000011d7b9c30;
        }
        else if (iVar4 == 0x26) {
          xVar9 = xRam000000011d7b9c38;
        }
        else if (iVar4 == 0x27) {
          xVar9 = xRam000000011d7b9c40;
        }
        else if (iVar4 == 0x28) {
          xVar9 = xRam000000011d7b9c48;
        }
        else if (iVar4 == 0x29) {
          xVar9 = xRam000000011d7b9c50;
        }
        else if (iVar4 == 0x2a) {
          xVar9 = xRam000000011d7b9c58;
        }
        else if (iVar4 == 0x2b) {
          xVar9 = xRam000000011d7b9c60;
        }
        else if (iVar4 == 0x2c) {
          xVar9 = xRam000000011d7b9c68;
        }
        else if (iVar4 == 0x2d) {
          xVar9 = xRam000000011d7b9c70;
        }
        else if (iVar4 == 0x2e) {
          xVar9 = xRam000000011d7b9c78;
        }
        else if (iVar4 == 0x2f) {
          xVar9 = xRam000000011d7b9c80;
        }
        else if (iVar4 == 0x30) {
          xVar9 = xRam000000011d7b9c88;
        }
        else if (iVar4 == 0x31) {
          xVar9 = xRam000000011d7b9c90;
        }
        else if (iVar4 == 0x32) {
          xVar9 = xRam000000011d7b9c98;
        }
        else if (iVar4 == 0x33) {
          xVar9 = xRam000000011d7b9ca0;
        }
        else {
          xVar9 = xRam000000011d7b9cb0;
          if (iVar4 != 0x34) {
            xVar9 = xRam000000011d7b9ca8;
          }
        }
        (*pcVar7)(xRam000000011d7b9e70,CONCAT44(xStack_f4,CONCAT22(xStack_f6,uStack_f8)),xRam000000011d7b9cc8,0x169,
                  xVar9);
      }
      *(int2 *)*pxRam000000011d7b9cd8 = *(int2 *)*pxRam000000011d7b9cd8 + 1;
    }
    if (iVar4 == 1) {
      xVar9 = xRam000000011d7b9b08;
    }
    else if (iVar4 == 2) {
      xVar9 = xRam000000011d7b9b18;
    }
    else if (iVar4 == 3) {
      xVar9 = xRam000000011d7b9b20;
    }
    else if (iVar4 == 4) {
      xVar9 = xRam000000011d7b9b28;
    }
    else if (iVar4 == 5) {
      xVar9 = xRam000000011d7b9b30;
    }
    else if (iVar4 == 6) {
      xVar9 = xRam000000011d7b9b38;
    }
    else if (iVar4 == 7) {
      xVar9 = xRam000000011d7b9b40;
    }
    else if (iVar4 == 8) {
      xVar9 = xRam000000011d7b9b48;
    }
    else if (iVar4 == 9) {
      xVar9 = xRam000000011d7b9b50;
    }
    else if (iVar4 == 10) {
      xVar9 = xRam000000011d7b9b58;
    }
    else if (iVar4 == 0xb) {
      xVar9 = xRam000000011d7b9b60;
    }
    else if (iVar4 == 0xc) {
      xVar9 = xRam000000011d7b9b68;
    }
    else if (iVar4 == 0xd) {
      xVar9 = xRam000000011d7b9b70;
    }
    else if (iVar4 == 0xe) {
      xVar9 = xRam000000011d7b9b78;
    }
    else if (iVar4 == 0xf) {
      xVar9 = xRam000000011d7b9b80;
    }
    else if (iVar4 == 0x10) {
      xVar9 = xRam000000011d7b9b88;
    }
    else if (iVar4 == 0x11) {
      xVar9 = xRam000000011d7b9b90;
    }
    else if (iVar4 == 0x12) {
      xVar9 = xRam000000011d7b9b98;
    }
    else if (iVar4 == 0x13) {
      xVar9 = xRam000000011d7b9ba0;
    }
    else if (iVar4 == 0x14) {
      xVar9 = xRam000000011d7b9ba8;
    }
    else if (iVar4 == 0x15) {
      xVar9 = xRam000000011d7b9bb0;
    }
    else if (iVar4 == 0x16) {
      xVar9 = xRam000000011d7b9bb8;
    }
    else if (iVar4 == 0x17) {
      xVar9 = xRam000000011d7b9bc0;
    }
    else if (iVar4 == 0x18) {
      xVar9 = xRam000000011d7b9bc8;
    }
    else if (iVar4 == 0x19) {
      xVar9 = xRam000000011d7b9bd0;
    }
    else if (iVar4 == 0x1a) {
      xVar9 = xRam000000011d7b9bd8;
    }
    else if (iVar4 == 0x1b) {
      xVar9 = xRam000000011d7b9be0;
    }
    else if (iVar4 == 0x1c) {
      xVar9 = xRam000000011d7b9be8;
    }
    else if (iVar4 == 0x1d) {
      xVar9 = xRam000000011d7b9bf0;
    }
    else if (iVar4 == 0x1e) {
      xVar9 = xRam000000011d7b9bf8;
    }
    else if (iVar4 == 0x1f) {
      xVar9 = xRam000000011d7b9c00;
    }
    else if (iVar4 == 0x20) {
      xVar9 = xRam000000011d7b9c08;
    }
    else if (iVar4 == 0x21) {
      xVar9 = xRam000000011d7b9c10;
    }
    else if (iVar4 == 0x22) {
      xVar9 = xRam000000011d7b9c18;
    }
    else if (iVar4 == 0x23) {
      xVar9 = xRam000000011d7b9c20;
    }
    else if (iVar4 == 0x24) {
      xVar9 = xRam000000011d7b9c28;
    }
    else if (iVar4 == 0x25) {
      xVar9 = xRam000000011d7b9c30;
    }
    else if (iVar4 == 0x26) {
      xVar9 = xRam000000011d7b9c38;
    }
    else if (iVar4 == 0x27) {
      xVar9 = xRam000000011d7b9c40;
    }
    else if (iVar4 == 0x28) {
      xVar9 = xRam000000011d7b9c48;
    }
    else if (iVar4 == 0x29) {
      xVar9 = xRam000000011d7b9c50;
    }
    else if (iVar4 == 0x2a) {
      xVar9 = xRam000000011d7b9c58;
    }
    else if (iVar4 == 0x2b) {
      xVar9 = xRam000000011d7b9c60;
    }
    else if (iVar4 == 0x2c) {
      xVar9 = xRam000000011d7b9c68;
    }
    else if (iVar4 == 0x2d) {
      xVar9 = xRam000000011d7b9c70;
    }
    else if (iVar4 == 0x2e) {
      xVar9 = xRam000000011d7b9c78;
    }
    else if (iVar4 == 0x2f) {
      xVar9 = xRam000000011d7b9c80;
    }
    else if (iVar4 == 0x30) {
      xVar9 = xRam000000011d7b9c88;
    }
    else if (iVar4 == 0x31) {
      xVar9 = xRam000000011d7b9c90;
    }
    else if (iVar4 == 0x32) {
      xVar9 = xRam000000011d7b9c98;
    }
    else if (iVar4 == 0x33) {
      xVar9 = xRam000000011d7b9ca0;
    }
    else {
      xVar9 = xRam000000011d7b9cb0;
      if (iVar4 != 0x34) {
        xVar9 = xRam000000011d7b9ca8;
      }
    }
    func_0x00011ca37134(0,xRam000000011d7b9ce8,0x169,xRam000000011d7b9e78,xVar9);
  }
  *puRam000000011d7b9cf0 = *puRam000000011d7b9cf0 | 0x10;
  func_0x00011da31390(0xa7,0x82);
  return iVar5;
}
