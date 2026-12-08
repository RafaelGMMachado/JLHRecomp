extern int D_004BFF70[];
int FUN_001105c0(int k)
{
  int i = 0;
  do
  {
    int *p = D_004BFF70 + i;
    i++;
    if ((*p) == k)
    {
      if (i || p)
      {
        return 1;
      }
      else
      {
        return 1;
      }
    }
  }
  while (i < 4);
  return 0;
}
