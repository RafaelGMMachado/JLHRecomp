
struct VEnt
{
  short delta;
  short index;
  int (*fn)();
};
struct Obj
{
  char pad[8];
  struct VEnt *vt;
};
int FUN_00139980(void *arg, struct Obj *o)
{
  if (o->vt)
  {
    return o->vt[10].fn(((char *) o) + o->vt[10].delta, arg);
  }
  else
  {
    return o->vt[10].fn(((char *) o) + o->vt[10].delta, arg);
  }
}
