extern int D_003FAFE4;
extern char D_003D2488[];
extern void FUN_00380ec0(int, void *);
extern void FUN_0019aac0(int);

void FUN_0019a340(void)
{
    int old;
    FUN_00380ec0(2, D_003D2488);
    old = D_003FAFE4;
    D_003FAFE4 = 1;
    FUN_0019aac0(0);
    D_003FAFE4 = old;
}
