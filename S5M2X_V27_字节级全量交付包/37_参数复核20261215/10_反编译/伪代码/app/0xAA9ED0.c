
void F_AA9ED0(xunknown4 param_1)

{
  xunknown4 xVar1;
  code *pcVar2;
  int8 iVar3;
  uint4 uStack_4;
  
  uStack_4 = 0;
  if ((((*puRam000000011d4e0058 >> 3 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4e0060 >> 3 & 1) != 0)) &&
     (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
    (*pcVar2)(xRam000000011d4e0078,xRam000000011d4e0070,0x19f9,xRam000000011d4e0068,0);
  }
  iVar3 = iRam000000011d4e0080 + (int8)(int2)param_1 * 0x2d0;
  if (*(int4 *)(iVar3 + 8) != 0) {
    if ((((*puRam000000011d4e0058 & 1) != 0) && ((*(uint2 *)*pxRam000000011d4e0060 >> 2 & 1) != 0)) &&
       (pcVar2 = (code *)func_0x00011ca368dc(), pcVar2 != (code *)0x0)) {
      (*pcVar2)(xRam000000011d4e0090,0x19fc,xRam000000011d4e0088,xRam000000011d4e0070,0x19fc,xRam000000011d4e0068,
                param_1,*(xunknown4 *)(iVar3 + 8),0);
    }
    func_0x00011ca36de4();
    return;
  }
  xVar1 = *pxRam000000011d4e0098;
code_r0x00011d4dff70:
  do {
    func_0x00011ca364bc(xVar1,0x111,1,&uStack_4,0xffffffff);
    func_0x00011ca375a4(xVar1,~uStack_4);
    if ((uStack_4 & 0x11) != 0) goto code_r0x00011d4dffc0;
  } while ((uStack_4 >> 8 & 1) == 0);
  goto code_r0x00011d4dffa8;
code_r0x00011d4dffc0:
  func_0x00011d4daac0(*(xunknown2 *)(iRam000000011d4e00a0 + 0x1e0),0,uStack_4 & 0x11);
  if ((uStack_4 >> 8 & 1) != 0) {
code_r0x00011d4dffa8:
    func_0x00011d4daac0(*(xunknown2 *)(iRam000000011d4e00a0 + 0x1e0),0,1);
  }
  goto code_r0x00011d4dff70;
}
