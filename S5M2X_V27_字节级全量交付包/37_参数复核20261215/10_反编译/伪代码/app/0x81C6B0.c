
uint4 F_81C6B0(xunknown1 param_1,int8 param_2)

{
  char cVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint4 uVar5;
  
  uVar2 = func_0x00011dadcea0(param_1);
  if (uVar2 == 0) {
    uVar2 = func_0x00011dadcf90(param_1,param_2 + 0x12a);
    uVar3 = uVar2;
  }
  else {
    func_0x00011d3c1440(0,xRam000000011d252858,0x299);
    uVar3 = func_0x00011dadcf90(param_1,param_2 + 0x12a);
    uVar2 = uVar2 | uVar3;
  }
  if (uVar3 == 0) {
    uVar3 = func_0x00011dadd120(param_1,param_2 + 0x18c);
  }
  else {
    func_0x00011d3c1440(0,xRam000000011d252858,0x2a0);
    uVar3 = func_0x00011dadd120(param_1,param_2 + 0x18c);
  }
  if (uVar3 == 0) {
    uVar4 = func_0x00011dadd2b0(param_1,param_2 + 0x1ee);
    uVar3 = uVar4;
  }
  else {
    func_0x00011d3c1440(0,xRam000000011d252858,0x2a6);
    uVar4 = func_0x00011dadd2b0(param_1,param_2 + 0x1ee);
    uVar3 = uVar3 | uVar4;
  }
  uVar3 = uVar3 | uVar2;
  if (uVar4 == 0) {
    cVar1 = *(char *)(param_2 + 2);
  }
  else {
    func_0x00011d3c1440(0,xRam000000011d252858,0x2ac);
    cVar1 = *(char *)(param_2 + 2);
  }
  if (cVar1 == '\x01') {
    uVar2 = func_0x00011dadd500(param_1,param_2 + 4);
    if (uVar2 != 0) {
      func_0x00011d3c1440(0,xRam000000011d252858,0x2b3);
    }
    uVar4 = func_0x00011dadd920(param_1,param_2 + 0x66);
    if (uVar4 != 0) {
      func_0x00011d3c1440(0,xRam000000011d252858,0x2b9);
    }
    uVar5 = func_0x00011daddd40(param_1,param_2 + 200);
    uVar3 = uVar4 | uVar5 | uVar3 | uVar2;
    if (uVar5 != 0) {
      func_0x00011d3c1440(0,xRam000000011d252858,0x2bf);
    }
  }
  return uVar3;
}
