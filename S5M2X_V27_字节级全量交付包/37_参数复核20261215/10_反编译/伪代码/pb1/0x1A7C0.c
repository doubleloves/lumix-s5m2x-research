
xunknown8 F_1A7C0(int8 param_1,int4 *param_2,xunknown8 param_3)

{
  int8 iVar1;
  bool bVar2;
  int4 iVar3;
  int8 iVar4;
  xunknown8 xVar5;
  int4 iVar6;
  float4 fVar7;
  float4 fVar8;
  int4 aiStack_18 [2];
  xunknown8 xStack_10;
  int8 iStack_8;
  
  if (*param_2 < 1) {
    return 0;
  }
  iVar6 = 0;
  do {
    while( true ) {
      iVar4 = *(int8 *)(param_2 + 4) + (int8)iVar6 * 0x38;
      iVar3 = *(int4 *)(iVar4 + 0xc);
      fVar8 = (float4)*(int4 *)(iVar4 + 8);
      if (*(int4 *)(param_1 + 0x74) != 1) {
        iVar3 = -iVar3;
      }
      fVar7 = (float4)iVar3;
      aiStack_18[0] = 0;
      aiStack_18[1] = 0;
      xStack_10 = 0;
      iStack_8 = 0;
      if ((*(int8 *)(param_1 + 0x1e78) == 0) ||
         (iVar4 = F_19CE0(param_1,*(xunknown2 *)(*(int8 *)(param_2 + 2) + (int8)iVar6 * 2)), iVar4 == 0)) break;
code_r0x00011edd07f8:
      iVar1 = iRam000000011edd09b0;
      *(float4 *)(iRam000000011edd09b0 + 0x18) = fVar8;
      *(float4 *)(iVar1 + 0x1c) = fVar7;
      func_0x00011d5c1430();
      func_0x00011d5c4510(*(xunknown8 *)(param_1 + 0x1d60),0xfff);
      func_0x00011ee9ea70(*(xunknown8 *)(param_1 + 0x1d60),iVar4);
      func_0x00011ee9e9b0(param_3,*(xunknown8 *)(param_1 + 0x1d60));
code_r0x00011edd082c:
      iVar6 = iVar6 + 1;
      if (*param_2 <= iVar6) {
        return 0;
      }
    }
    xVar5 = F_1A530(param_1,param_2,iVar6,&xStack_10,aiStack_18,&iStack_8,aiStack_18 + 1);
    if ((int4)xVar5 < 0) {
      return xVar5;
    }
    if ((*(int8 *)(param_1 + 0x1e78) != 0) &&
       (iVar4 = func_0x00011ee9e840(0x3f800000,0,0,3,*piRam000000011edd09a8,*piRam000000011edd09a8 << 2,0xfff),
       iVar4 != 0)) {
      if (0 < aiStack_18[0]) {
        func_0x00011ee9ea00(iVar4,aiStack_18[0],xStack_10,iStack_8);
      }
      F_19D70(param_1,*(xunknown2 *)(*(int8 *)(param_2 + 2) + (int8)iVar6 * 2),iVar4);
      goto code_r0x00011edd07f8;
    }
    if (aiStack_18[0] < 1) goto code_r0x00011edd082c;
    bVar2 = false;
    if ((fVar8 == 0.0) && (bVar2 = false, !NAN(fVar7))) {
      bVar2 = fVar7 == 0.0;
    }
    iVar4 = iStack_8;
    if (!bVar2) {
      iVar4 = *(int8 *)(param_1 + 0x1c68) + (int8)*piRam000000011edd09a8;
      F_1A5F0(fVar8,fVar7);
    }
    func_0x00011ee9ea00(param_3,aiStack_18[0],xStack_10,iVar4);
    iVar6 = iVar6 + 1;
    if (*param_2 <= iVar6) {
      return 0;
    }
  } while( true );
}
