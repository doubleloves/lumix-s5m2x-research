
xunknown4 F_389F70(uint8 param_1)

{
  return *(xunknown4 *)
          (iRam000000011cdbff98 + ((uint8)*(uint4 *)(iRam000000011cdbffa0 + 0xa0) * 5 + (param_1 & 0xffffffff)) * 4 +
          4);
}
