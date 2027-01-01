
void F_7BB9E0(int4 param_1,xunknown8 param_2,xunknown8 param_3)

{
  int4 iVar1;
  code *pcVar2;
  int4 *piVar3;
  int4 iVar4;
  int4 aiStack_38 [2];
  xunknown8 xStack_30;
  xunknown8 xStack_28;
  xunknown1 axStack_20 [32];
  
  func_0x00011ca3625c(aiStack_38,0,0x38);
  iVar4 = param_1;
  if (param_1 == 7) {
    pcVar2 = pcRam000000011d1f1a90;
code_r0x00011d1f1a58:
    aiStack_38[0] = param_1;
    xStack_30 = param_2;
    xStack_28 = param_3;
    if (pcVar2 != (code *)0x0) {
      (*pcVar2)(axStack_20);
    }
    func_0x00011d1f12b0(aiStack_38);
    return;
  }
  do {
    iVar1 = 0;
    piVar3 = piRam000000011d1f1a88;
    while( true ) {
      iVar1 = iVar1 + 1;
      piVar3 = piVar3 + 0x14;
      if (*piVar3 == 0x58) break;
      if (*piVar3 == iVar4) {
        pcVar2 = *(code **)(piRam000000011d1f1a88 + (int8)iVar1 * 0x14 + 0xe);
        goto code_r0x00011d1f1a58;
      }
    }
    iVar4 = 0;
  } while( true );
}
