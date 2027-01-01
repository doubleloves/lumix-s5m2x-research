
uint4 F_9F6620(void)

{
  uint4 uVar1;
  int4 iVar2;
  code *pcVar3;
  xunknown4 unaff_w19;
  uint4 uVar4;
  int8 unaff_x20;
  uint4 unaff_w21;
  xunknown4 unaff_w22;
  int8 unaff_x23;
  xunknown1 xStack0000000000000088;
  int8 iStack0000000000000090;
  
  _xStack0000000000000088 = *(xunknown8 *)(iRam000000011d42ca90 + unaff_x20 * 8);
  iStack0000000000000090 = iRam000000011d42ca98 + unaff_x23;
  iVar2 = func_0x00011dabc6c0(unaff_w22,&xStack0000000000000088);
  if (iVar2 == 0) {
    uVar4 = 0;
  }
  else {
    if ((((*puRam000000011d42c9a0 & 1) != 0) && ((*(uint2 *)*pxRam000000011d42c9a8 >> 2 & 1) != 0)) &&
       (pcVar3 = (code *)func_0x00011ca368dc(), pcVar3 != (code *)0x0)) {
      (*pcVar3)(xRam000000011d42ca78,0x1366,xRam000000011d42c9c0,xRam000000011d42ca70,0x1366,xRam000000011d42c9b0,
                iVar2);
    }
    uVar4 = 2;
  }
  uVar1 = func_0x00011d424580(unaff_w19,1);
  return uVar1 | uVar4 | unaff_w21;
}
