struct V
{
  short d;
  short i;
  void (*fn)(void *);
};
struct O
{
  char p0[0x10];
  int x10;
  char p1[8];
  int t;
  char p2[0xC];
  struct V *vt;
};
extern int D_003F736C;
extern unsigned char FUN_001d2628(int);
extern int FUN_0019f428(struct O *, int);
int FUN_0019f710(struct O *o, int d)
{
  if ((D_003F736C < (o->t + d)) || (FUN_001d2628(o->x10 + 0x6F8) == 0))
  {
    if (FUN_0019f428(o, 0) != 0)
    {
      return 0;
    }
  }
  if (o->vt)
  {
    o->vt[2].fn(((char *) o) + o->vt[2].d);
    return 1;
  }
  else
  {
    o->vt[2].fn(((char *) o) + o->vt[2].d);
    return 1;
  }
}
