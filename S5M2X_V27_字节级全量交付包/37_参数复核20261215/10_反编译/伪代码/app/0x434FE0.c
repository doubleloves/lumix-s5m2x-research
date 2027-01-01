
void F_434FE0(uint2 param_1)

{
  uint4 uVar1;
  int8 iVar2;
  int8 iVar3;
  
  if (param_1 <= *(uint2 *)(iRam000000011ce6b0a8 + 0x302)) {
    func_0x00011cf04910(*(uint2 *)(iRam000000011ce6b0a8 + 0x302),*(xunknown2 *)(iRam000000011ce6b0a8 + 0x306),
                        *(xunknown2 *)(iRam000000011ce6b0a8 + 0x300),*(xunknown2 *)(iRam000000011ce6b0a8 + 0x304));
    return;
  }
  if (param_1 < *(uint2 *)(iRam000000011ce6b0a8 + 0x36a)) {
    uVar1 = F_434F20(param_1);
    iVar2 = iRam000000011ce6b0b0 + (uint8)uVar1 * 0x18;
    iVar3 = iRam000000011ce6b0b0 + (uint8)(uVar1 + 1) * 0x18;
    func_0x00011cf04910(**(xunknown2 **)(iVar2 + 0x10),**(xunknown2 **)(iVar3 + 0x10),**(xunknown2 **)(iVar2 + 8),
                        **(xunknown2 **)(iVar3 + 8),param_1);
    return;
  }
  func_0x00011cf04910(*(xunknown2 *)(iRam000000011ce6b0a8 + 0x366),*(uint2 *)(iRam000000011ce6b0a8 + 0x36a),
                      *(xunknown2 *)(iRam000000011ce6b0a8 + 0x364),*(xunknown2 *)(iRam000000011ce6b0a8 + 0x368));
  return;
}
