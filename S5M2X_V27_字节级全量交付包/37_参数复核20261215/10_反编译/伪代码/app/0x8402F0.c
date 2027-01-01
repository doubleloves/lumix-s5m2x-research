
char * F_8402F0(char *param_1,xunknown8 param_2)

{
  char *pcVar1;
  char *pcVar2;
  xunknown4 *pxVar3;
  int8 iStack_18;
  xunknown8 xStack_10;
  xunknown8 xStack_8;
  
  pcVar2 = (char *)func_0x00011d2d52a0();
  if (*param_1 != '\0') {
    pxVar3 = (xunknown4 *)func_0x00011d26c890(*(xunknown4 *)(pcVar2 + 4));
    F_836AE0(*(xunknown4 *)(pcVar2 + 8));
    *pxVar3 = *(xunknown4 *)(pcVar2 + 0x84);
    pxVar3[1] = *(xunknown4 *)(pcVar2 + 0x88);
    pxVar3[2] = *(xunknown4 *)(pcVar2 + 0x74);
    pxVar3[3] = *(xunknown4 *)(pcVar2 + 0x78);
    pcVar1 = param_1 + 0x80;
    if (param_1[0x5f] != '\0') {
      pcVar1 = param_1 + 0x98;
    }
    func_0x00011d2d11e0(param_1[0x5e],param_1[0x60],*(xunknown8 *)pcVar1,*(xunknown8 *)(param_1 + 0x90),pcVar2 + 0x50,
                        &xStack_10);
    *(xunknown8 *)(pxVar3 + 4) = xStack_10;
    *(xunknown8 *)(pxVar3 + 6) = xStack_8;
    F_83EC90(*(xunknown8 *)(param_1 + 0x20),&iStack_18);
    *(xunknown2 *)(pxVar3 + 8) = *(xunknown2 *)(iStack_18 + 0x24);
    *(xunknown2 *)((int8)pxVar3 + 0x22) = *(xunknown2 *)(iStack_18 + 0x26);
    *(char *)(pxVar3 + 9) = pcVar2[0x68];
    *(char *)((int8)pxVar3 + 0x25) = pcVar2[0x69];
    *(xunknown1 *)(pxVar3 + 0x1c6) = 0;
    func_0x00011cfbe490(1,pxVar3 + 10);
    func_0x00011d26c9c0(*(xunknown4 *)(pcVar2 + 4),0);
    func_0x00011d26cbb0(*(xunknown4 *)(pcVar2 + 4),1);
    func_0x00011d2794c0(param_2,*(xunknown4 *)(pcVar2 + 4));
  }
  if (*pcVar2 != '\0') {
    func_0x00011cdfd230(pcVar2 + 0x84,pcVar2 + 0x60);
  }
  return pcVar2;
}
