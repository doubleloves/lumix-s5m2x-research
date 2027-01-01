
void F_B0DAD0(xunknown8 param_1,int8 param_2)

{
  xunknown8 *pxVar1;
  int4 iVar2;
  int4 iVar3;
  xunknown8 *pxVar4;
  int8 iVar5;
  
  func_0x00011d586310(0,1);
  do {
    iVar2 = func_0x00011d586060(0,*(xunknown8 *)(param_2 + 0xb8),0xffffffff);
    if (iVar2 < 0) break;
    iVar2 = func_0x00011d586060(0,*(xunknown8 *)(param_2 + 0xc0),0);
    if (*(int8 *)(param_2 + 200) == 0) {
      pxVar4 = *(xunknown8 **)(param_2 + 0x140);
    }
    else {
      func_0x00011d585780(0,*(int8 *)(param_2 + 200),0xffffffff);
      pxVar4 = *(xunknown8 **)(param_2 + 0x140);
      if (*(int8 *)(param_2 + 200) != 0) {
        func_0x00011d5857a0(0);
      }
    }
    if ((pxVar4 != (xunknown8 *)0x0) && (pxVar4[2] != 0)) {
      while (iVar3 = func_0x00011d586060(0,*pxVar4,0xffffffff), -1 < iVar3) {
        (**(code **)(*(int8 *)(param_2 + 8) + 0x78))(param_2,pxVar4[2],pxVar4 + 3,pxVar4 + 7,pxVar4 + 9);
        if (*(int8 *)(param_2 + 200) != 0) {
          func_0x00011d585780(0,*(int8 *)(param_2 + 200),0xffffffff);
        }
        iVar5 = pxVar4[2];
        pxVar1 = (xunknown8 *)pxVar4[0xc];
        *(xunknown8 **)(pxVar4[0xb] + 0x60) = pxVar1;
        *(xunknown8 *)(pxVar4[0xc] + 0x58) = pxVar4[0xb];
        iVar3 = func_0x00011d585780(0,*(xunknown8 *)(iVar5 + 0x940),0xffffffff);
        if (iVar3 < 0) {
code_r0x00011d543c7c:
          if (*(int8 *)(param_2 + 200) != 0) {
            func_0x00011d5857a0(0);
          }
          break;
        }
        pxVar4[0xc] = *(xunknown8 *)(iVar5 + 0x930);
        *(xunknown8 **)(iVar5 + 0x930) = pxVar4;
        pxVar4[2] = 0;
        iVar3 = *(int4 *)(iVar5 + 0x92c) + 1;
        *(int4 *)(iVar5 + 0x92c) = iVar3;
        if (iVar3 == *(int4 *)(iVar5 + 0x928)) {
          func_0x00011d585f90(0,*(xunknown8 *)(iVar5 + 0x950),1);
          iVar3 = *(int4 *)(iVar5 + 0x92c);
        }
        if (iVar3 == 1) {
          func_0x00011d585f90(0,*(xunknown8 *)(iVar5 + 0x948));
        }
        iVar3 = func_0x00011d5857a0(0,*(xunknown8 *)(iVar5 + 0x940));
        if (iVar3 < 0) {
          func_0x00011d5857a0(0,*(xunknown8 *)(iVar5 + 0x940));
          goto code_r0x00011d543c7c;
        }
        if (*(int8 *)(param_2 + 200) != 0) {
          func_0x00011d5857a0(0);
        }
        if ((pxVar1 == (xunknown8 *)0x0) || (pxVar4 = pxVar1, pxVar1[2] == 0)) break;
      }
    }
  } while (iVar2 != 0);
  func_0x00011ca36d04();
  return;
}
