
void F_9F79F0(xunknown4 param_1)

{
  xunknown4 xVar1;
  int2 iVar2;
  int2 *piVar3;
  code *pcVar4;
  int8 iVar5;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d42dc28 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42dc30 >> 3 & 1) != 0)) &&
     (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
    (*pcVar4)(xRam000000011d42dc48,xRam000000011d42dc40,0x1bbc,xRam000000011d42dc38,0);
  }
  iVar5 = iRam000000011d42dc50 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar5 + 8) != 0) {
    if ((((*puRam000000011d42dc28 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42dc30 >> 2 & 1) != 0)) &&
       (pcVar4 = (code *)func_0x00011ca368dc(), pcVar4 != (code *)0x0)) {
      (*pcVar4)(xRam000000011d42dc60,0x1bbf,xRam000000011d42dc58,xRam000000011d42dc40,0x1bbf,xRam000000011d42dc38,
                param_1,*(xunknown4 *)(iVar5 + 8),0);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar1 = *pxRam000000011d42dc68;
  do {
    do {
      do {
        func_0x00011ca364bc(xVar1,0x111,1,&uStack_4,0xffffffff);
        func_0x00011ca375a4(xVar1,~uStack_4);
        if ((uStack_4 & 0x11) != 0) {
          func_0x00011d428b60(*piRam000000011d42dc70,0,uStack_4 & 0x11);
        }
        piVar3 = piRam000000011d42dc70;
      } while ((uStack_4 >> 8 & 1) == 0);
      iVar5 = (int8)*piRam000000011d42dc70;
      iVar2 = *(int2 *)(iRam000000011d42dc50 + iVar5 * 0x2d0 + 0x52);
    } while ((iVar2 == -1) || (*(int4 *)(iRam000000011d42dc50 + (int8)iVar2 * 0x2d0) != 3));
    if (((*puRam000000011d42dc28 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42dc30 >> 3 & 1) != 0)) {
      pcVar4 = (code *)func_0x00011ca368dc(iVar5);
      if (pcVar4 != (code *)0x0) {
        (*pcVar4)(xRam000000011d42dc78,xRam000000011d42dc40,0x1c13,xRam000000011d42dc38,0);
      }
      iVar5 = (int8)*piVar3;
    }
    func_0x00011d428b60(iVar5,0,1);
  } while( true );
}
