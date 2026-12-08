struct E
{
  char pad[0xC];
  float t;
  char pad2[0xA8];
};
extern struct E D_006C2D60[];
extern int D_003F85F8;
int FUN_001633b0(void)
{
  int new_var;
  int n = D_003F85F8;
  int count = 0;
  int i = 0;
  new_var = 0;
  if (n > new_var)
  {
    again:
    if (0.0f < D_006C2D60[i].t)
    {
      count++;
    }

    i++;
    if (i < n)
    {
      goto again;
    }
  }
  return count;
}
