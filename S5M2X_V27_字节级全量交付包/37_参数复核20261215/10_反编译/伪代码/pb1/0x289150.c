
xunknown2 F_289150(int8 param_1)

{
  xunknown1 xVar1;
  xunknown1 xVar2;
  
  xVar2 = *(xunknown1 *)(*(int8 *)(param_1 + 8) + (int8)*(int4 *)(param_1 + 200));
  xVar1 = *(xunknown1 *)(*(int8 *)(param_1 + 8) + (int8)*(int4 *)(param_1 + 200) + 1);
  *(uint8 *)(param_1 + 0xc4) =
       CONCAT44((int4)((uint8)*(xunknown8 *)(param_1 + 0xc4) >> 0x20) + (int4)((uint8)xRam000000011f03f188 >> 0x20),
                (int4)*(xunknown8 *)(param_1 + 0xc4) + (int4)xRam000000011f03f188);
  return CONCAT11(xVar1,xVar2);
}
