
void F_16870(xunknown4 *param_1)

{
  int8 iVar1;
  xunknown4 *pxVar2;
  
  iVar1 = iRam000000010f93c908;
  if ((param_1 == (xunknown4 *)0x0) || (pxVar2 = (xunknown4 *)*pxRam000000010f93c900, pxVar2 == (xunknown4 *)0x0)) {
    return;
  }
  if (pxVar2 == (xunknown4 *)0xd152200) {
    *(xunknown4 *)(iRam000000010f93c908 + 0x2200) = *param_1;
    *(xunknown4 *)(iVar1 + 0x2204) = param_1[1];
    *(xunknown4 *)(iVar1 + 0x2208) = param_1[2];
    *(xunknown4 *)(iVar1 + 0x220c) = param_1[3];
  }
  else {
    *pxVar2 = *param_1;
    pxVar2[1] = param_1[1];
    pxVar2[2] = param_1[2];
    pxVar2[3] = param_1[3];
  }
  *(uint4 *)(iRam000000010f93c908 + 0x4024) = *(uint4 *)(iRam000000010f93c908 + 0x4024) | 1;
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}
