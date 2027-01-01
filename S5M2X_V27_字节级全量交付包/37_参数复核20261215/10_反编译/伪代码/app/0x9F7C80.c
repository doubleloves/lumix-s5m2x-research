
void F_9F7C80(xunknown4 param_1)

{
  xunknown4 xVar1;
  int2 iVar2;
  code *pcVar3;
  int8 iVar4;
  int8 iVar5;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d42deb8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42dec0 >> 3 & 1) != 0)) &&
     (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
    (*pcVar3)(xRam000000011d42ded8,xRam000000011d42ded0,0x1c45,xRam000000011d42dec8,1);
  }
  iVar5 = iRam000000011d42dee0 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar5 + 8) != 1) {
    if ((((*puRam000000011d42deb8 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42dec0 >> 2 & 1) != 0)) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011d42def0,0x1c48,xRam000000011d42dee8,xRam000000011d42ded0,0x1c48,xRam000000011d42dec8,
                param_1,*(xunknown4 *)(iVar5 + 8),1);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar1 = *(xunknown4 *)(iRam000000011d42def8 + 4);
  do {
    do {
      do {
        func_0x00011ca364bc(xVar1,0x111,1,&uStack_4,0xffffffff);
        func_0x00011ca375a4(xVar1,~uStack_4);
        if ((uStack_4 & 0x11) != 0) {
          func_0x00011d428b60(*(xunknown2 *)(iRam000000011d42df00 + 2),1,uStack_4 & 0x11);
        }
        iVar5 = iRam000000011d42df00;
      } while ((uStack_4 >> 8 & 1) == 0);
      iVar4 = (int8)*(int2 *)(iRam000000011d42df00 + 2);
      iVar2 = *(int2 *)(iRam000000011d42dee0 + iVar4 * 0x2d0 + 0x52);
    } while ((iVar2 == -1) || (*(int4 *)(iRam000000011d42dee0 + (int8)iVar2 * 0x2d0) != 3));
    if (((*puRam000000011d42deb8 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42dec0 >> 3 & 1) != 0)) {
      pcVar3 = (code *)func_0x00011ca368dc(iVar4);
      if (pcVar3 != (code *)0x0) {
        (*pcVar3)(xRam000000011d42df08,xRam000000011d42ded0,0x1c9d,xRam000000011d42dec8,1);
      }
      iVar4 = (int8)*(int2 *)(iVar5 + 2);
    }
    func_0x00011d428b60(iVar4,1);
  } while( true );
}
