struct B
{
  char p[0x14];
  unsigned char v;
};
extern char D_003A5CE0[];
extern int FUN_001aa5a0(int);
int FUN_001aa6d0(int *p)
{
  int k = FUN_001aa5a0(*p);
  int n = (k * 11) + ((*p) * 0x78);
  return ((struct B *) (D_003A5CE0 - (-n)))->v;
}
