
void F_AAB0B0(xunknown4 param_1)

{
  xunknown4 xVar1;
  code *pcVar2;
  int8 iVar3;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4e1240 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4e1248 >> 3 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d4e1260,xRam000000011d4e1258,0x1a77,xRam000000011d4e1250,1);
  }
  iVar3 = iRam000000011d4e1268 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar3 + 8) != 1) {
    if ((((*puRam000000011d4e1240 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4e1248 >> 2 & 1) != 0)) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011d4e1278,0x1a7a,xRam000000011d4e1270,xRam000000011d4e1258,0x1a7a,xRam000000011d4e1250,
                param_1,*(xunknown4 *)(iVar3 + 8),1);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar1 = *(xunknown4 *)(iRam000000011d4e1280 + 4);
code_r0x00011d4e1150:
  do {
    func_0x00011ca364bc(xVar1,0x111,1,&uStack_4,0xffffffff);
    func_0x00011ca375a4(xVar1,~uStack_4);
    if ((uStack_4 & 0x11) != 0) goto code_r0x00011d4e11a0;
  } while ((uStack_4 >> 8 & 1) == 0);
  goto code_r0x00011d4e1188;
code_r0x00011d4e11a0:
  func_0x00011d4daac0(*(xunknown2 *)(iRam000000011d4e1288 + 0x3c8),1,uStack_4 & 0x11);
  if ((uStack_4 >> 8 & 1) != 0) {
code_r0x00011d4e1188:
    func_0x00011d4daac0(*(xunknown2 *)(iRam000000011d4e1288 + 0x3c8),1);
  }
  goto code_r0x00011d4e1150;
}
