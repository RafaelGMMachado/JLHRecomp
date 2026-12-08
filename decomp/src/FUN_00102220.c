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
extern char D_003F6D38[];
extern char D_003F6D40[];
extern char D_00575A21[];
extern volatile int FUN_00375cc8(void *, void *, ...);
int FUN_00102220(void *state, struct Args *args)
{
  char buf[0x110];
  char a[0x50];
  char b[0x50];
  FUN_0019d198(buf, state, args->a1);
  FUN_00375cc8(a, D_003F6D38, D_00575A21);
  FUN_00375cc8(b, D_003F6D40, FUN_0019d248(buf));
  return 0;
}
