struct I { int k; char pad2[0x1c]; };
struct O { char pad[4]; char n; char pad1[3]; struct I it[1]; };

struct I *FUN_00106ee0(struct O *o, int k)
{
  int new_var;
  int i;
  if ((o == 0) || (k == 0))
  {
    return 0;
  }
  new_var = 0;
  i = new_var;
  if (o->n > new_var)
  {
    do
    {
      if (o->it[i].k == k)
      {
        return &o->it[i];
      }
      i++;
    }
    while (i < o->n);
  }
  return 0;
}
