
xunknown8 F_8CAC00(xunknown8 *param_1)

{
  if ((param_1 == (xunknown8 *)0x0) || ((code *)param_1[1] == (code *)0x0)) {
    return 0;
  }
  (*(code *)param_1[1])(*param_1);
  return 1;
}
