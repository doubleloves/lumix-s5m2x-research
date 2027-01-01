
xunknown8 F_16570(void)

{
  char cVar1;
  char *pcVar2;
  xunknown1 axStack_2a [42];
  
  cVar1 = *pcRam000000010f93c698;
  pcVar2 = pcRam000000010f93c698;
  do {
    if (cVar1 == 'l') {
      return 0;
    }
    while (cVar1 != '\x16') {
      if (cVar1 == '2') {
        func_0x00010f992380(axStack_2a,xRam000000010f93c6a8);
      }
      else if (cVar1 == '>') {
        func_0x00010f992380(axStack_2a,xRam000000010f93c6b0);
      }
      else if (cVar1 == 'c') {
        func_0x00010f992380(axStack_2a,xRam000000010f93c6b8);
      }
      else if (cVar1 == 'k') {
        func_0x00010f992380(axStack_2a,xRam000000010f93c6c0);
      }
      else if (cVar1 == 'M') {
        func_0x00010f992380(axStack_2a,xRam000000010f93c6c8);
      }
      func_0x00010f937044(xRam000000010f93c6d0,axStack_2a,*(xunknown4 *)(pcVar2 + 4),*(xunknown4 *)(pcVar2 + 8));
      pcVar2 = pcVar2 + 0xc;
      cVar1 = *pcVar2;
      if (cVar1 == 'l') {
        return 0;
      }
    }
    func_0x00010f992380(axStack_2a,xRam000000010f93c6a0);
    func_0x00010f937044(xRam000000010f93c6d0,axStack_2a,*(xunknown4 *)(pcVar2 + 4),*(xunknown4 *)(pcVar2 + 8));
    pcVar2 = pcVar2 + 0xc;
    cVar1 = *pcVar2;
  } while( true );
}
