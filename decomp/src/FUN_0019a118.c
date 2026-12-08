asm(".extern D_003FAD52, 2");
asm(".extern D_003FB018, 4");

extern signed char D_003FAFE3;
extern int D_003FB018;
extern short D_003FAD52;
extern char D_003D2400[];
extern void FUN_0019b7f0(int);
extern unsigned int FUN_0031c4c0(int, int, int);
extern void FUN_0019b298(void);
extern void FUN_00148240(void *, int, void *, int);
void FUN_0019a118(void)
{
  int new_var;
  D_003FAFE3 = -1;
  D_003FB018 = 0;
  FUN_0019b7f0(0);
  D_003FAD52 = 0x78;
  FUN_0031c4c0(0x16, 0, 0);
  new_var = 0x37;
  FUN_00148240(FUN_0019b298, new_var, D_003D2400, 2);
}
