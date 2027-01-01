
xunknown8 F_AF2A80(uint4 param_1,uint8 param_2,uint4 *param_3)

{
  int8 iVar1;
  uint4 uVar2;
  uint4 uVar3;
  uint4 uVar4;
  uint4 uVar5;
  int4 iVar6;
  int8 iVar7;
  code *pcVar8;
  int8 iVar9;
  int8 iVar10;
  uint8 uVar11;
  
  param_1 = param_1 & 0xff;
  uVar11 = (uint8)param_1;
  if (param_1 < 3) {
    uVar2 = (uint4)param_2 & 0xff;
    if (uVar2 < 8) {
      if (param_3 == (uint4 *)0x0) {
        if (((*(uint2 *)*pxRam000000011d528de8 >> 3 & 1) != 0) &&
           (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
          (*pcVar8)(xRam000000011d528e00);
          return 0x5001;
        }
      }
      else if (param_3[0xd] < 0x25) {
        uVar3 = param_3[1];
        if (uVar3 < 0x10) {
          uVar4 = param_3[2];
          if ((uVar4 & 0xffff) == 0) {
            if (((*(uint2 *)*pxRam000000011d528de8 >> 3 & 1) != 0) &&
               (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
              (*pcVar8)(xRam000000011d528e18);
              return 0x5001;
            }
          }
          else {
            if (*param_3 < 5) {
              uVar5 = param_3[3];
              func_0x00011ca3625c(iRam000000011d528e28 + uVar11 * 0x120 + (uint8)uVar2 * 0x24,0,0x24);
              iVar7 = iRam000000011d528e30;
              iVar6 = 1 << (uint8)(uVar3 & 0x1f);
              iVar10 = uVar11 * 0x20 + (param_2 & 0xff);
              iVar9 = (iVar10 + 2) * 0x80;
              iVar1 = iRam000000011d528e30 + iVar9;
              *(int4 *)(iRam000000011d528e30 + iVar9) = iVar6;
              if (iVar6 != *(int4 *)(iVar7 + iVar9)) {
                if (((*(uint2 *)*pxRam000000011d528de8 >> 3 & 1) != 0) &&
                   (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
                  (*pcVar8)(xRam000000011d528e38,param_1,uVar2,iVar6);
                }
                return 0x5018;
              }
              iVar10 = iVar7 + iVar10 * 0x80;
              *(uint4 *)(iVar10 + 0x110) = uVar4;
              *(uint4 *)(iVar10 + 0x120) = uVar5;
              *(uint4 *)(iVar1 + 4) = *param_3;
              uVar11 = (uint8)param_3[0xd] + 3 >> 2;
              if (uVar11 != 0) {
                iVar10 = 0;
                do {
                  *(xunknown4 *)(iVar7 + ((uint8)uVar2 + (uint8)param_1 * 0x20) * 0x80 + 0x140 + iVar10) =
                       *(xunknown4 *)((int8)param_3 + iVar10 + 0x10);
                  iVar10 = iVar10 + 4;
                } while (((uint8)((int4)uVar11 - 1) + 1) * 4 != iVar10);
              }
              return 0;
            }
            if (((*(uint2 *)*pxRam000000011d528de8 >> 3 & 1) != 0) &&
               (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
              (*pcVar8)(xRam000000011d528e20,*param_3);
              return 0x5001;
            }
          }
        }
        else if (((*(uint2 *)*pxRam000000011d528de8 >> 3 & 1) != 0) &&
                (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
          (*pcVar8)(xRam000000011d528e10,param_3[1]);
          return 0x5001;
        }
      }
      else if (((*(uint2 *)*pxRam000000011d528de8 >> 3 & 1) != 0) &&
              (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
        (*pcVar8)(xRam000000011d528e08,param_3[0xd]);
        return 0x5001;
      }
    }
    else if (((*(uint2 *)*pxRam000000011d528de8 >> 3 & 1) != 0) &&
            (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
      (*pcVar8)(xRam000000011d528df8,uVar2);
      return 0x5001;
    }
  }
  else if (((*(uint2 *)*pxRam000000011d528de8 >> 3 & 1) != 0) &&
          (pcVar8 = (code *)func_0x00011ca368dc(), pcVar8 != (code *)0x0)) {
    (*pcVar8)(xRam000000011d528df0,uVar11);
    return 0x5001;
  }
  return 0x5001;
}
