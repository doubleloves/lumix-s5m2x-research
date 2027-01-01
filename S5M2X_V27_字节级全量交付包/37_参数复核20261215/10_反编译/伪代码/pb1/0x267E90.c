
void F_267E90(void)

{
  bool bVar1;
  bool bVar2;
  bool bVar3;
  char cVar4;
  int2 iVar5;
  int2 iVar6;
  int2 iVar7;
  int2 iVar8;
  int2 iVar9;
  xunknown2 xVar10;
  uint4 uVar11;
  uint4 uVar12;
  uint4 uVar13;
  uint4 uVar14;
  uint4 uVar15;
  uint4 uVar16;
  xunknown4 xVar17;
  uint4 uVar18;
  uint4 uVar19;
  uint4 uVar20;
  uint4 uVar21;
  uint4 uVar22;
  int8 iVar23;
  xunknown8 xVar24;
  int8 iVar25;
  int4 iVar26;
  int2 *piVar27;
  int2 *piVar28;
  int4 iVar29;
  uint8 uVar30;
  xunknown4 in_stack_ffffffffffffff58;
  xunknown4 xVar31;
  xunknown4 in_stack_ffffffffffffff60;
  uint2 uVar32;
  uint4 in_stack_ffffffffffffff68;
  uint2 uVar33;
  xunknown2 in_stack_ffffffffffffff70;
  uint2 uVar34;
  xunknown1 xVar35;
  xunknown8 xStack_8;
  
  func_0x00011eede170(0);
  func_0x00011efec950(0);
  cVar4 = func_0x00011efed380();
  if (cVar4 != '\0') {
    func_0x00011efec950(1);
  }
  func_0x00011efed870();
  uVar11 = func_0x00011eef9e20();
  uVar11 = uVar11 & 0xffff;
  iVar23 = func_0x00011eea3360();
  iVar5 = *(int2 *)(iVar23 + 0x4bea);
  xVar10 = 0x2cd;
  uVar30 = 0;
  iVar6 = 0;
  while( true ) {
    if ((uint2)(iVar6 - 0x3bU) < 4) {
      func_0x00011eefce50(xVar10,4);
      func_0x00011eefce50(0x137f,1);
      uVar30 = (uint8)((int4)uVar30 + 1U & 0xff);
      iVar23 = iRam000000011f01ef68 + uVar30 * 4;
      iVar6 = *(int2 *)(iRam000000011f01ef68 + uVar30 * 4);
    }
    else {
      func_0x00011eefce50(xVar10,4);
      uVar30 = (uint8)((int4)uVar30 + 1U & 0xff);
      iVar23 = iRam000000011f01ef68 + uVar30 * 4;
      iVar6 = *(int2 *)(iRam000000011f01ef68 + uVar30 * 4);
    }
    uVar34 = (uint2)((uint4)in_stack_ffffffffffffff58 >> 0x10);
    uVar32 = (uint2)((uint4)in_stack_ffffffffffffff60 >> 0x10);
    xVar35 = (xunknown1)((uint2)in_stack_ffffffffffffff70 >> 8);
    if (iVar6 == -1) break;
    xVar10 = *(xunknown2 *)(iVar23 + 2);
  }
  uVar12 = func_0x00011eef9f60();
  uVar13 = func_0x00011eef9f20();
  uVar12 = ((int4)((uVar12 & 0xffff) + (uVar13 & 0xffff)) >> 1) - 0x113U & 0xffff;
  iVar23 = func_0x00011eea3360();
  bVar1 = iVar5 == 0;
  iVar5 = *(int2 *)(iVar23 + 8);
  iVar23 = func_0x00011eea3360();
  bVar2 = false;
  uVar13 = func_0x00011ef083b0(*(xunknown8 *)(iVar23 + 0x4d90),0x1620);
  if ((uVar13 & 0xff) != 0xff) {
    iVar23 = func_0x00011eea3360();
    bVar2 = *(char *)(*(int8 *)(iVar23 + 0x4d90) + (uint8)(uVar13 & 0xff) * 0x10 + 2) == '\x04';
  }
  uVar13 = func_0x00011eef9f60();
  uVar14 = func_0x00011eef9f20();
  uVar15 = func_0x00011eef9f60();
  uVar16 = func_0x00011eef9f20();
  func_0x00011ef47310(uVar11,uVar11 + 0x3e,((int4)((uVar13 & 0xffff) + (uVar14 & 0xffff)) >> 1) + -0x156,
                      ((int4)((uVar15 & 0xffff) + (uVar16 & 0xffff)) >> 1) + 0x156,0xe6,0);
  if (bVar2) {
    uVar13 = func_0x00011eef9f60();
    uVar14 = func_0x00011eef9f20();
    uVar13 = (uVar13 & 0xffff) + (uVar14 & 0xffff) >> 1;
    uVar14 = func_0x00011eef9e20();
    iVar23 = func_0x00011eea3360();
    F_18C4A0(*(xunknown2 *)(iVar23 + 0x4d88),0x1620,0,uVar13 - 0x114,(uVar14 & 0xffff) + 6,uVar13 + 0x114,
             (uVar14 & 0xffff) + 0x38);
  }
  if (bVar1 && iVar5 == 0x1003) {
    uVar13 = func_0x00011eef9f60();
    uVar14 = func_0x00011eef9f20();
    uVar15 = func_0x00011eef9e20();
    func_0x00011ef476f0(((int4)((uVar13 & 0xffff) + (uVar14 & 0xffff)) >> 1) + -0x114,(uVar15 & 0xffff) + 6,0x228,0x32
                        ,2,6,0);
    iVar23 = func_0x00011eea3360();
    iVar5 = *(int2 *)(iVar23 + 8);
  }
  else {
    uVar13 = func_0x00011eef9f60();
    uVar14 = func_0x00011eef9f20();
    uVar15 = func_0x00011eef9e20();
    func_0x00011ef476f0(((int4)((uVar13 & 0xffff) + (uVar14 & 0xffff)) >> 1) + -0x114,(uVar15 & 0xffff) + 6,0x228,0x32
                        ,2,0x140,0);
    iVar23 = func_0x00011eea3360();
    iVar5 = *(int2 *)(iVar23 + 8);
  }
  if (iVar5 == 0x1003) {
    func_0x00011efb6f20();
  }
  iVar23 = func_0x00011eea3360();
  uVar13 = func_0x00011efb6970(*(xunknown1 *)(iVar23 + 0xe1c),iRam000000011f01ef68);
  if ((uVar13 & 0xffff) == 0xffff) {
code_r0x00011f01e0b4:
    iVar23 = func_0x00011eea3360();
    cVar4 = func_0x00011ef083b0(*(xunknown8 *)(iVar23 + 0x4d90),0x1601);
    if (cVar4 != -1) goto code_r0x00011f01e0d0;
code_r0x00011f01ea20:
    iVar23 = func_0x00011eea3360();
    cVar4 = func_0x00011ef083b0(*(xunknown8 *)(iVar23 + 0x4d90),0x1600);
    if (cVar4 != -1) goto code_r0x00011f01e0d0;
    iVar23 = func_0x00011eea3360();
    iVar5 = *(int2 *)(iVar23 + 8);
  }
  else {
    iVar23 = func_0x00011eea3360();
    if ((((*(char *)(iVar23 + 0xe1c) != ';') && (iVar23 = func_0x00011eea3360(), *(char *)(iVar23 + 0xe1c) != '<')) &&
        (iVar23 = func_0x00011eea3360(), *(char *)(iVar23 + 0xe1c) != '=')) &&
       (iVar23 = func_0x00011eea3360(), *(char *)(iVar23 + 0xe1c) != '>')) {
      iVar23 = func_0x00011eea3360();
      cVar4 = func_0x00011efc4b60(*(xunknown1 *)(iVar23 + 0xe1c));
      if (cVar4 == '\0') {
        uVar14 = func_0x00011eefce50(uVar13,4);
        uVar15 = func_0x00011eef9e20();
        uVar16 = func_0x00011eef9e20();
        uVar18 = func_0x00011eefc3d0(uVar13);
        func_0x00011ef4a0c0((uVar12 * 2 + 0x226) - (uVar14 & 0xffff) >> 1 & 0xffff,
                            ((uVar15 & 0xffff) + (uVar16 & 0xffff) + 0x3e) - (uVar18 & 0xffff) >> 1 & 0xffff,uVar13,4,
                            0xec,0);
      }
      else {
        iVar23 = func_0x00011eea3360();
        iVar23 = func_0x00011efc4b80(*(xunknown1 *)(iVar23 + 0xe1c),0);
        iVar25 = func_0x00011eea3360();
        xVar17 = func_0x00011efb6970(*(xunknown1 *)(iVar25 + 0xe1c),xRam000000011f01ef70);
        xStack_8 = 0;
        if (iVar23 != 0) {
          uVar14 = func_0x00011ef498e0(iVar23,8);
          uVar33 = (uint2)(in_stack_ffffffffffffff68 >> 0x10);
          uVar15 = func_0x00011eef9e20();
          uVar16 = func_0x00011eef9e20();
          uVar18 = func_0x00011ef4a560(iVar23,8);
          uVar19 = func_0x00011eef9e20();
          uVar20 = func_0x00011eef9e20();
          uVar21 = func_0x00011eefc3d0(xVar17);
          uVar22 = func_0x00011eefce50(xVar17,1);
          uVar13 = 0x226;
          if ((uVar14 & 0xffff) + (uVar22 & 0xffff) < 0x226) {
            uVar13 = func_0x00011eefce50(xVar17,1);
            uVar13 = (uVar14 & 0xffff) + (uVar13 & 0xffff) & 0xffff;
          }
          uVar22 = (uVar12 * 2 + 0x226) - uVar13 >> 1 & 0xffff;
          func_0x00011ef4a0c0(uVar22,((uVar19 & 0xffff) + (uVar20 & 0xffff) + 0x3e) - (uVar21 & 0xffff) >> 1 & 0xffff,
                              xVar17,1,xRam000000011f01ef78,0);
          uVar14 = func_0x00011eefce50(xVar17,1);
          uVar19 = func_0x00011eef9f60();
          uVar20 = func_0x00011eef9f20();
          iVar5 = func_0x00011eefce50(xVar17,1);
          xStack_8 = CONCAT62(xStack_8._2_6_,iVar5 + -0x113 + (int2)((uVar19 & 0xffff) + (uVar20 & 0xffff) >> 1));
          iVar5 = func_0x00011eef9e20();
          xStack_8._0_4_ = CONCAT22(iVar5 + 7,(uint2)xStack_8);
          iVar5 = func_0x00011eefce50(xVar17,1);
          xStack_8 = CONCAT26(0x30,CONCAT24(iVar5 + 0x226,(xunknown4)xStack_8));
          uVar19 = func_0x00011eefce50(xVar17,1);
          in_stack_ffffffffffffff68 = (uint4)uVar33 << 0x10;
          iVar26 = (uint4)uVar34 << 0x10;
          func_0x00011eea17b0(xRam000000011f01ef80,&xStack_8,uVar22 + (uVar14 & 0xffff) & 0xffff,
                              ((uVar15 & 0xffff) + (uVar16 & 0xffff) + 0x3e) - (uVar18 & 0xffff) >> 1 & 0xffff,
                              uVar13 - (uVar19 & 0xffff),0,0xec,8,iVar23,iVar26,(uint4)uVar32 << 0x10,
                              in_stack_ffffffffffffff68,CONCAT11(xVar35,1),1,0);
          uVar34 = (uint2)((uint4)iVar26 >> 0x10);
          iVar23 = func_0x00011eea3360();
          iVar25 = func_0x00011eea3360();
          func_0x00011eea0200(0x19,iVar23 + 0xe1c,*(xunknown1 *)(iVar25 + 0xe1c),0x100000001,0);
        }
      }
      goto code_r0x00011f01e0b4;
    }
    iVar23 = func_0x00011eea3360();
    uVar14 = func_0x00011efb6970(*(xunknown1 *)(iVar23 + 0xe27),xRam000000011f01ef70);
    uVar15 = 0;
    if ((uVar14 & 0xffff) != 0xffff) {
      uVar15 = func_0x00011eefce50(uVar13,4);
      uVar16 = func_0x00011eefce50(uVar14,1);
      uVar15 = (uVar12 * 2 + 0x226) - ((uVar15 & 0xffff) + (uVar16 & 0xffff)) >> 1 & 0xffff;
      uVar16 = func_0x00011eefce50(uVar13,4);
      uVar18 = func_0x00011eef9e20();
      uVar19 = func_0x00011eef9e20();
      uVar20 = func_0x00011eefc3d0(uVar14);
      func_0x00011ef4a0c0(uVar15 + (uVar16 & 0xffff) & 0xffff,
                          ((uVar18 & 0xffff) + (uVar19 & 0xffff) + 0x3e) - (uVar20 & 0xffff) >> 1 & 0xffff,uVar14,1,
                          xRam000000011f01ef78,0);
    }
    uVar14 = func_0x00011eef9e20();
    uVar16 = func_0x00011eef9e20();
    uVar18 = func_0x00011eefc3d0(uVar13);
    func_0x00011ef4a0c0(uVar15,((uVar14 & 0xffff) + (uVar16 & 0xffff) + 0x3e) - (uVar18 & 0xffff) >> 1 & 0xffff,uVar13
                        ,4,0xec,0);
    iVar23 = func_0x00011eea3360();
    cVar4 = func_0x00011ef083b0(*(xunknown8 *)(iVar23 + 0x4d90),0x1601);
    if (cVar4 == -1) goto code_r0x00011f01ea20;
code_r0x00011f01e0d0:
    uVar13 = func_0x00011eef9f60();
    uVar14 = func_0x00011eef9f20();
    uVar15 = func_0x00011eef9e20();
    func_0x00011ef41f60(0,0,1,((int4)((uVar13 & 0xffff) + (uVar14 & 0xffff)) >> 1) + -0x114,(uVar15 & 0xffff) + 6,
                        0x228,0x32,4,2,CONCAT22(uVar34,10),0,in_stack_ffffffffffffff68 & 0xffffff00);
    iVar23 = func_0x00011eea3360();
    iVar5 = *(int2 *)(iVar23 + 8);
  }
  if (bVar1 && iVar5 == 0x1003) {
    iVar23 = func_0x00011eea3360();
    piVar27 = *(int2 **)(iVar23 + 0x4bf8);
    if (*piVar27 != -1) {
      if (*piVar27 == 1) {
        piVar28 = piVar27;
      }
      else {
        uVar30 = 0;
        do {
          uVar13 = (int4)uVar30 + 1U & 0xff;
          uVar30 = (uint8)uVar13;
          if (uVar13 == 0xff || piVar27[uVar30 * 8] == -1) goto code_r0x00011f01e144;
          piVar28 = piVar27 + uVar30 * 8;
        } while (piVar27[uVar30 * 8] != 1);
      }
      piVar27 = *(int2 **)(piVar28 + 4);
      if ((piVar27 != (int2 *)0x0) && (*piVar27 != -1)) {
        if ((char)piVar27[1] != '\x04') {
          uVar30 = 0;
          do {
            uVar13 = (int4)uVar30 + 1U & 0xff;
            uVar30 = (uint8)uVar13;
            if (uVar13 == 0xff || piVar27[uVar30 * 8] == -1) goto code_r0x00011f01e144;
          } while ((char)piVar27[uVar30 * 8 + 1] != '\x04');
        }
        uVar13 = func_0x00011eefce50(0x29ad,1);
        func_0x00011ef4a0c0((uVar12 * 2 + 0x226) - (uVar13 & 0xffff) >> 1 & 0xffff,uVar11 + 0x42,0x29ad,1,
                            xRam000000011f01ef88,0);
      }
    }
  }
code_r0x00011f01e144:
  F_266C40();
  xVar24 = func_0x00011eef6a90(0);
  uVar34 = 0x160b;
  uVar12 = 0;
  uVar11 = 0;
  uVar16 = 0;
  func_0x00011eefbcf0(xVar24,0x11,0x3d,0,4,0x160a,0,0,0xffff,8,0,0,0x160b,0);
  iVar23 = func_0x00011eea3360();
  uVar13 = func_0x00011ef083b0(*(xunknown8 *)(iVar23 + 0x4d90),0x1609);
  iVar5 = func_0x00011eef9f20();
  iVar6 = func_0x00011eefc120(4);
  iVar5 = iVar5 + iVar6;
  iVar6 = func_0x00011eef6a90(0);
  iVar6 = iVar6 + -4;
  uVar14 = func_0x00011eefce50(0x298c,2);
  uVar15 = func_0x00011eefce50(0x692,4);
  if (((uVar13 & 0xff) != 0xff) &&
     (iVar23 = func_0x00011eea3360(),
     *(char *)(*(int8 *)(iVar23 + 0x4d90) + (uint8)(uVar13 & 0xff) * 0x10 + 2) == '\x04')) {
    uVar34 = uVar34 & 0xff00;
    uVar16 = CONCAT31((unkint3)(uVar16 >> 8),1);
    uVar11 = uVar11 & 0xffffff00;
    uVar12 = CONCAT22((int2)(uVar12 >> 0x10),4);
    func_0x00011eefc130(iVar5 + 0x10,iVar6,(uVar14 & 0xffff) + (uVar15 & 0xffff) + 0x1c,0x40,0x1609,0,0x298c,2,0x692,
                        uVar12,uVar11,uVar16,uVar34);
  }
  iVar7 = func_0x00011eefce50(0x298c,2);
  iVar8 = func_0x00011eefce50(0xbeb,4);
  iVar7 = iVar7 + iVar8 + 0x1c;
  iVar23 = func_0x00011eea3360();
  uVar13 = func_0x00011ef083b0(*(xunknown8 *)(iVar23 + 0x4d90),0x161f);
  if (((uVar13 & 0xff) != 0xff) &&
     (iVar23 = func_0x00011eea3360(),
     *(char *)(*(int8 *)(iVar23 + 0x4d90) + (uint8)(uVar13 & 0xff) * 0x10 + 2) == '\x04')) {
    uVar34 = uVar34 & 0xff00;
    uVar16 = CONCAT31((unkint3)(uVar16 >> 8),1);
    uVar11 = uVar11 & 0xffffff00;
    uVar12 = CONCAT22((int2)(uVar12 >> 0x10),4);
    func_0x00011eefc130(iVar5 + 0x10,iVar6,iVar7,0x40,0x161f,0,0x298c,2,0xbeb,uVar12,uVar11,uVar16,uVar34);
  }
  iVar23 = func_0x00011eea3360();
  uVar13 = func_0x00011ef083b0(*(xunknown8 *)(iVar23 + 0x4d90),0x1611);
  if (((uVar13 & 0xff) == 0xff) ||
     (iVar23 = func_0x00011eea3360(),
     *(char *)(*(int8 *)(iVar23 + 0x4d90) + (uint8)(uVar13 & 0xff) * 0x10 + 2) != '\x04')) {
    bVar2 = false;
  }
  else {
    uVar13 = func_0x00011eefce50(0xc26,4);
    xVar10 = (xunknown2)(uVar12 >> 0x10);
    uVar14 = func_0x00011eefce50(0x3a6f,2);
    uVar34 = uVar34 & 0xff00;
    uVar16 = CONCAT31((unkint3)(uVar16 >> 8),1);
    uVar11 = uVar11 & 0xffffff00;
    uVar12 = CONCAT22(xVar10,4);
    func_0x00011eefc130(iVar7 + iVar5 + 0x20,iVar6,(uVar13 & 0xffff) + (uVar14 & 0xffff) + 0x1c,0x40,0x1611,0,0x3a6f,2
                        ,0xc26,uVar12,uVar11,uVar16,uVar34);
    bVar2 = true;
  }
  iVar23 = func_0x00011eea3360();
  bVar1 = false;
  uVar13 = func_0x00011ef083b0(*(xunknown8 *)(iVar23 + 0x4d90),0x162a);
  if ((uVar13 & 0xff) != 0xff) {
    iVar23 = func_0x00011eea3360();
    bVar1 = *(char *)(*(int8 *)(iVar23 + 0x4d90) + (uint8)(uVar13 & 0xff) * 0x10 + 2) == '\x04';
  }
  iVar23 = func_0x00011eea3360();
  bVar3 = false;
  uVar13 = func_0x00011ef083b0(*(xunknown8 *)(iVar23 + 0x4d90),0x1630);
  if ((uVar13 & 0xff) != 0xff) {
    iVar23 = func_0x00011eea3360();
    bVar3 = *(char *)(*(int8 *)(iVar23 + 0x4d90) + (uint8)(uVar13 & 0xff) * 0x10 + 2) == '\x04';
  }
  iVar23 = func_0x00011eea3360();
  uVar13 = func_0x00011ef083b0(*(xunknown8 *)(iVar23 + 0x4d90),0x162d);
  if (((uVar13 & 0xff) == 0xff) ||
     (iVar23 = func_0x00011eea3360(),
     *(char *)(*(int8 *)(iVar23 + 0x4d90) + (uint8)(uVar13 & 0xff) * 0x10 + 2) != '\x04')) {
    iVar23 = func_0x00011eea3360();
    uVar13 = func_0x00011ef083b0(*(xunknown8 *)(iVar23 + 0x4d90),0x161d);
    if (((uVar13 & 0xff) == 0xff) ||
       (iVar23 = func_0x00011eea3360(),
       *(char *)(*(int8 *)(iVar23 + 0x4d90) + (uint8)(uVar13 & 0xff) * 0x10 + 2) != '\x04')) {
      if (bVar2) goto code_r0x00011f01e550;
code_r0x00011f01e31c:
      xVar10 = (xunknown2)(uVar12 >> 0x10);
      goto joined_r0x00011f01e31c;
    }
    if (bVar2) goto code_r0x00011f01ee40;
    iVar8 = iVar7 + iVar5 + 0x20;
  }
  else {
    iVar8 = func_0x00011eefce50(0xffc,4);
    iVar9 = func_0x00011eefce50(0x3a69,2);
    iVar9 = iVar8 + iVar9 + 0x1c;
    if (bVar2) {
      iVar23 = func_0x00011eea3360();
      if (*(char *)(iVar23 + 0x11c5) != '\x01') {
        xVar17 = func_0x00011eef9f20();
        xVar10 = (xunknown2)(uVar12 >> 0x10);
        uVar11 = func_0x00011eef6a90(0);
        uVar13 = func_0x00011eefc3d0(0x3a69);
        uVar12 = CONCAT22(xVar10,0xffc);
        func_0x00011ef41290(xVar17,((uVar11 & 0xffff) - 0x42) - (uVar13 & 0xffff),iVar9,0x38,0,0x6d,0x162d,0x3a69,2,
                            uVar12,4,uVar16 & 0xffffff00,uVar34 & 0xff00);
      }
      iVar23 = func_0x00011eea3360();
      uVar11 = func_0x00011ef083b0(*(xunknown8 *)(iVar23 + 0x4d90),0x161d);
      if (((uVar11 & 0xff) == 0xff) ||
         (iVar23 = func_0x00011eea3360(),
         *(char *)(*(int8 *)(iVar23 + 0x4d90) + (uint8)(uVar11 & 0xff) * 0x10 + 2) != '\x04')) {
code_r0x00011f01e550:
        iVar23 = func_0x00011eea3360();
        if (*(char *)(iVar23 + 0x11c5) == '\x01') {
          return;
        }
        if ((!bVar1) && (!bVar3)) {
          return;
        }
        bVar2 = false;
      }
      else {
code_r0x00011f01ee40:
        iVar23 = func_0x00011eea3360();
        if (*(char *)(iVar23 + 0x11c5) == '\x01') {
          return;
        }
        bVar2 = (bool)(bVar1 | bVar3);
        if (!bVar2) {
          bVar3 = false;
          bVar1 = false;
          bVar2 = true;
          xVar24 = 0xbec;
          goto code_r0x00011f01e578;
        }
      }
      xVar24 = 0xffc;
code_r0x00011f01e578:
      xStack_8 = 0;
      iVar23 = func_0x00011eea3360();
      if (*(char *)(iVar23 + 0x1443) == 'O') {
        iVar23 = func_0x00011eea3360();
        cVar4 = *(char *)(iVar23 + 0x1444);
      }
      else {
        iVar23 = func_0x00011eea3360();
        cVar4 = *(char *)(iVar23 + 0x1443);
      }
      if (cVar4 == 'O') {
        xVar10 = func_0x00011eef9f20();
        iVar6 = func_0x00011eef6a90(0);
        iVar5 = func_0x00011eefc3d0(0x3a69);
        iVar5 = (iVar6 + -0x42) - iVar5;
      }
      else {
        xVar10 = func_0x00011eef9f20();
        iVar5 = func_0x00011eef6a90(0);
        iVar6 = func_0x00011eefc3d0(0x3a69);
        iVar7 = func_0x00011eefc3d0(0x133f);
        iVar5 = (iVar5 + -0x4e) - (iVar6 + iVar7);
      }
      uVar11 = func_0x00011eefce50(0x3a69,2);
      uVar13 = func_0x00011eefce50(xVar24,4);
      uVar14 = func_0x00011eefc3d0(0x3a69);
      func_0x00011ef3f410(&xStack_8,0x6f,xVar10,iVar5,(uVar11 & 0xffff) + (uVar13 & 0xffff) + 0xc,
                          (uVar14 & 0xffff) + 4,0,0);
      xVar17 = 0x161d;
      if (!bVar2) {
        xVar17 = 0;
      }
      if (bVar1) {
        xVar17 = 0x162a;
      }
      if (bVar3) {
        xVar17 = 0x1630;
      }
      iVar23 = func_0x00011eea3360(0x1630);
      func_0x00011ef3efe0(0x6f,0,*(xunknown2 *)(iVar23 + 0x4d88),xVar17,0,xStack_8 & 0xffff,xStack_8._2_2_,
                          xStack_8._4_2_,xStack_8 >> 0x30,uVar12 & 0xffffff00);
      iVar26 = (int4)xStack_8._2_2_;
      iVar29 = (int4)xStack_8._6_2_;
      uVar11 = func_0x00011eefc3d0(0x3a69);
      func_0x00011ef3f9c0((uint2)xStack_8 + 4,(iVar29 + iVar26 * 2) - (uVar11 & 0xffff) >> 1 & 0xffff,0x3a69,2,0x6f,0,
                          0);
      iVar26 = (int4)xStack_8._2_2_;
      iVar29 = (int4)xStack_8._6_2_;
      uVar11 = func_0x00011eefc3d0(xVar24);
      uVar34 = (uint2)xStack_8;
      uVar12 = func_0x00011eefce50(0x3a69,2);
      func_0x00011ef3f9c0(uVar34 + 4 + (uVar12 & 0xffff),(iVar29 + iVar26 * 2) - (uVar11 & 0xffff) >> 1 & 0xffff,
                          xVar24,4,0x6f,0,0);
      return;
    }
    iVar8 = iVar7 + iVar5 + 0x20;
    uVar34 = uVar34 & 0xff00;
    uVar11 = uVar11 & 0xffffff00;
    uVar12 = CONCAT22((int2)(uVar12 >> 0x10),4);
    func_0x00011eefc130(iVar8,iVar6,iVar9,0x40,0x162d,0,0x3a69,2,0xffc,uVar12,uVar11,1,uVar34);
    iVar23 = func_0x00011eea3360();
    uVar13 = func_0x00011ef083b0(*(xunknown8 *)(iVar23 + 0x4d90),0x161d);
    if ((uVar13 & 0xff) == 0xff) goto code_r0x00011f01e31c;
    iVar23 = func_0x00011eea3360();
    xVar10 = (xunknown2)(uVar12 >> 0x10);
    if (*(char *)(*(int8 *)(iVar23 + 0x4d90) + (uint8)(uVar13 & 0xff) * 0x10 + 2) != '\x04')
    goto joined_r0x00011f01e31c;
  }
  xVar10 = (xunknown2)(uVar12 >> 0x10);
  xVar17 = func_0x00011eefce50(0x3a69,2);
  uVar34 = uVar34 & 0xff00;
  uVar11 = uVar11 & 0xffffff00;
  xVar31 = CONCAT22(xVar10,4);
  func_0x00011eefc130(iVar8,iVar6,xVar17,0x40,0x161d,0,0x3a69,2,0xbec,xVar31,uVar11,1,uVar34);
  xVar10 = (xunknown2)((uint4)xVar31 >> 0x10);
joined_r0x00011f01e31c:
  if (bVar1) {
    uVar12 = func_0x00011eefce50(0xffc,4);
    uVar13 = func_0x00011eefce50(0x3a69,2);
    uVar34 = uVar34 & 0xff00;
    uVar11 = uVar11 & 0xffffff00;
    xVar17 = CONCAT22(xVar10,4);
    func_0x00011eefc130(iVar7 + iVar5 + 0x20,iVar6,(uVar12 & 0xffff) + (uVar13 & 0xffff) + 0x1c,0x40,0x162a,0,0x3a69,2
                        ,0xffc,xVar17,uVar11,1,uVar34);
    xVar10 = (xunknown2)((uint4)xVar17 >> 0x10);
  }
  if (!bVar3) {
    return;
  }
  uVar12 = func_0x00011eefce50(0xffc,4);
  uVar13 = func_0x00011eefce50(0x3a69,2);
  func_0x00011eefc130(iVar7 + iVar5 + 0x20,iVar6,(uVar12 & 0xffff) + (uVar13 & 0xffff) + 0x1c,0x40,0x1630,0,0x3a69,2,
                      0xffc,CONCAT22(xVar10,4),uVar11 & 0xffffff00,1,uVar34 & 0xff00);
  return;
}
