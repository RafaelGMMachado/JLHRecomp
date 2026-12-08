extern void FUN_002fe048(void);
struct C
{
  char pad[0x58];
  char f;
};
struct S
{
  struct C *c;
  int pad;
  int a;
};
void FUN_002fe008(struct S *o, int v)
{
  struct C *new_var;
  if (o->a != v)
  {
    if (new_var)
    {
      o->a = v;
      new_var = o->c;
    }
    else
    {
      o->a = v;
      new_var = o->c;
    }
    if (new_var->f == 3)
    {
      FUN_002fe048();
    }
  }
}
