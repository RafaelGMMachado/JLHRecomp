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
extern char D_00575238[];
extern long long FUN_003750c0(void *, int);
int FUN_001016f8(void *state, struct Args *args)
{
  char buf[0x110];
  FUN_0019d198(buf, state, args->a1);
  FUN_003750c0(D_00575238, FUN_0019d248(buf));
  return 0;
}
