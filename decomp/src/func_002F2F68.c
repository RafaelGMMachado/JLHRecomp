struct S
{
  char pad0[0x4F0];
  int a;
};
int func_002F2F68(struct S *o, int x)
{
  unsigned long r = o->a;
  r = x ^ r;
  return r == 0;
}
