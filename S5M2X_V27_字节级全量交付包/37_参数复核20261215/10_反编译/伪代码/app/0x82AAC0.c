
void F_82AAC0(int8 param_1,int8 param_2,int8 param_3)

{
  char cVar1;
  int8 iVar2;
  xunknown2 xVar3;
  int8 iVar4;
  xunknown8 xVar5;
  
  *(xunknown1 *)(param_3 + 0xc) = 0;
  *(xunknown1 *)(param_3 + 0x10) = 0xe;
  *(xunknown4 *)(param_3 + 8) = 3;
  xVar3 = 0xfe00;
  if (*(int4 *)(param_1 + 0xa74) == 7) {
    xVar3 = 0;
  }
  *(xunknown2 *)(param_3 + 0xa8) = xVar3;
  xVar5 = xRam000000011d260f30;
  *(xunknown2 *)(param_3 + 0xbc) = 0;
  *(xunknown8 *)(param_3 + 0xaa) = xVar5;
  xVar5 = xRam000000011d260f38;
  *(xunknown2 *)(param_3 + 0xba) = 0xffff;
  *(xunknown8 *)(param_3 + 0xb2) = xVar5;
  *(xunknown4 *)(param_3 + 0xd8) = *(xunknown4 *)(param_1 + 0xa74);
  F_823DF0(param_1,param_3 + 0xe0,param_3 + 8);
  *(xunknown1 *)(param_3 + 0x96) = 0;
  *(xunknown1 *)(param_3 + 0x9c) = 0;
  *(xunknown2 *)(param_3 + 0x9e) = 0x40;
  *(xunknown1 *)(param_3 + 0xa0) = 0;
  *(xunknown2 *)(param_3 + 0xa2) = 0x40;
  *(xunknown4 *)(param_3 + 0x98) = 0;
  *(xunknown1 *)(param_3 + 0x2620) = 1;
  func_0x00011ca370a4(param_3 + 0x2628,param_2 + 8,0xa0);
  *(xunknown4 *)(param_3 + 0x2628) = 3;
  *(xunknown2 *)(param_3 + 0x262c) = 0;
  *(xunknown1 *)(param_3 + 0x2630) = 0xe;
  iVar2 = param_3 + 0x26ca;
  cVar1 = *(char *)(param_1 + 0x1e);
  if (*(char *)(param_1 + 10) == '\0') {
    if (cVar1 == '\0') {
      *(xunknown2 *)(param_3 + 0x26c8) = 0;
      func_0x00011ca370a4(iVar2,xRam000000011d260f58,0x12);
    }
    else if (cVar1 == '\x02') {
      *(xunknown2 *)(param_3 + 0x26c8) = 0xfc00;
      func_0x00011ca370a4(iVar2,xRam000000011d260f60,0x12);
    }
    else {
      func_0x00011d3c1460(cVar1 == '\x01',cVar1,xRam000000011d260f48,0x1fb2);
      *(xunknown2 *)(param_3 + 0x26c8) = 0xfc00;
      func_0x00011ca370a4(iVar2,xRam000000011d260f68,0x12);
    }
  }
  else if (cVar1 == '\0') {
    *(xunknown2 *)(param_3 + 0x26c8) = 0;
    func_0x00011ca370a4(iVar2,xRam000000011d260f40,0x12);
  }
  else {
    func_0x00011d3c1460(cVar1 == '\x01',cVar1,xRam000000011d260f48,0x1fa2);
    *(xunknown2 *)(param_3 + 0x26c8) = 0xfc00;
    func_0x00011ca370a4(iVar2,xRam000000011d260f50,0x12);
  }
  *(xunknown2 *)(param_3 + 0x26dc) = 0;
  *(xunknown1 *)(param_3 + 0x26de) = *(xunknown1 *)(param_3 + 0x262d);
  *(xunknown8 *)(param_3 + 0x26e0) = 0;
  *(xunknown8 *)(param_3 + 0x26e8) = 0;
  *(xunknown8 *)(param_3 + 0x26f0) = 0;
  *(xunknown4 *)(param_3 + 0x26f8) = *(xunknown4 *)(param_1 + 0xa74);
  *(xunknown4 *)(param_3 + 0x2700) = 0;
  *(xunknown2 *)(param_3 + 0x2704) = 0;
  if ((*(char *)(param_1 + 10) == '\0') && (*(char *)(param_1 + 0x1e) == '\x01')) {
    *(xunknown2 *)(param_3 + 0x2706) = 0x120;
    *(xunknown2 *)(param_3 + 0x2708) = 0x120;
    *(xunknown2 *)(param_3 + 0x270a) = 0x120;
  }
  else {
    *(xunknown2 *)(param_3 + 0x2706) = 0x100;
    *(xunknown2 *)(param_3 + 0x2708) = 0x100;
    *(xunknown2 *)(param_3 + 0x270a) = 0x100;
  }
  iVar2 = param_3 + 0x2740;
  *(xunknown4 *)(param_3 + 0x270c) = 0x3fff;
  *(xunknown4 *)(param_3 + 10000) = 0;
  *(xunknown4 *)(param_3 + 0x2714) = 0x3fff;
  *(xunknown4 *)(param_3 + 0x2718) = 0;
  *(xunknown4 *)(param_3 + 0x271c) = 0x3fff;
  *(xunknown4 *)(param_3 + 0x2720) = 0;
  cVar1 = *(char *)(param_1 + 0x1e);
  if (*(char *)(param_1 + 10) == '\0') {
    if (cVar1 == '\0') {
      func_0x00011ca370a4(iVar2,xRam000000011d260f80,0x12);
    }
    else if (cVar1 == '\x02') {
      func_0x00011ca370a4(iVar2,xRam000000011d260f88,0x12);
    }
    else {
      func_0x00011d3c1460(cVar1 == '\x01',cVar1,xRam000000011d260f48,0x1ff8);
      func_0x00011ca370a4(iVar2,xRam000000011d260f90,0x12);
    }
  }
  else if (cVar1 == '\0') {
    func_0x00011ca370a4(iVar2,xRam000000011d260f70,0x12);
  }
  else {
    func_0x00011d3c1460(cVar1 == '\x01',cVar1,xRam000000011d260f48,0x1fea);
    func_0x00011ca370a4(iVar2,xRam000000011d260f78,0x12);
  }
  *(xunknown2 *)(param_3 + 0x2752) = 0x2000;
  *(xunknown1 *)(param_3 + 0x2754) = 1;
  cVar1 = *(char *)(param_1 + 0x1e);
  if (*(char *)(param_1 + 10) == '\0') {
    if (cVar1 == '\0') goto code_r0x00011d260ca4;
    if (cVar1 != '\x02') {
      xVar5 = 0x2026;
      goto code_r0x00011d260d98;
    }
    *(xunknown2 *)(param_3 + 0x2756) = 0x40;
    *(xunknown2 *)(param_3 + 0x2758) = 0xf0;
    *(xunknown2 *)(param_3 + 0x275a) = 0x3ff;
  }
  else {
    if (cVar1 != '\0') {
      xVar5 = 0x2013;
code_r0x00011d260d98:
      func_0x00011d3c1460(cVar1 == '\x01',cVar1,xRam000000011d260f48,xVar5);
      *(xunknown2 *)(param_3 + 0x2756) = 0x40;
      *(xunknown2 *)(param_3 + 0x2758) = 0xdc;
      *(xunknown2 *)(param_3 + 0x275a) = 0x3ac;
      *(xunknown2 *)(param_3 + 0x275c) = 0;
      iVar2 = *(int8 *)(param_1 + 0xad8);
      goto joined_r0x00011d260dd4;
    }
code_r0x00011d260ca4:
    *(xunknown2 *)(param_3 + 0x2756) = 0;
    *(xunknown2 *)(param_3 + 0x2758) = 0x100;
    *(xunknown2 *)(param_3 + 0x275a) = 0x3ff;
  }
  *(xunknown2 *)(param_3 + 0x275c) = 0;
  iVar2 = *(int8 *)(param_1 + 0xad8);
joined_r0x00011d260dd4:
  if ((iVar2 == 0) || (*(int8 *)(iVar2 + 0x28) == 0)) {
    *(xunknown1 *)(param_3 + 0x2728) = 0;
  }
  else {
    *(xunknown1 *)(param_3 + 0x2728) = 1;
    iVar4 = *(int8 *)(iVar2 + 0x28);
    *(int8 *)(param_3 + 0x2690) = iVar4;
    *(int8 *)(param_3 + 0x2698) = iVar4 + 0x4cc4;
    *(int8 *)(param_3 + 0x26a0) = iVar4 + 0x9988;
    *(xunknown4 *)(param_3 + 0x2730) = *(xunknown4 *)(iVar2 + 0x18);
  }
  *(xunknown2 *)(param_3 + 0x272a) = 0;
  *(xunknown1 *)(param_3 + 0x272c) = 0x40;
  *(xunknown2 *)(param_3 + 0x272e) = 0x4000;
  *(xunknown8 *)(param_3 + 0x2738) = 0;
  return;
}
