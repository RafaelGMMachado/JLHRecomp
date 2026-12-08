struct Args
{
  int a0;
  int a1;
  int a2;
  int a3;
  int a4;
};
extern void FUN_0019d198(void *, void *, int);
extern int FUN_0019d240(void *);
extern int FUN_0019d248(void *);
struct VEnt
{
  short delta;
  short index;
  void *(*fn)();
};
struct Obj
{
  struct VEnt *vt;
};
extern struct Obj *FUN_00184158(int);
inline static void setf(struct Obj *r, float v)
{
  ((void (*)(void *, float)) r->vt[10].fn)(((char *) r) + r->vt[10].delta, v);
}

int FUN_00101620(void *state, struct Args *args)
{
  char buf[0x110];
  struct Obj *o;
  struct Obj *r;
  FUN_0019d198(buf, state, args->a1);
  o = FUN_00184158(FUN_0019d240(buf));
  if (!o)
  {
    return 0;
  }
  if (buf)
  {
    setf((struct Obj *) o->vt[41].fn(((char *) o) + o->vt[41].delta), (float) args->a2);
    return 1;
  }
  else
  {
    setf((struct Obj *) o->vt[41].fn(((char *) o) + o->vt[41].delta), (float) args->a2);
    return 1;
  }
}
