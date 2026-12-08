extern char D_003D1A18[];
extern char D_003D1A28[];
extern char D_003D1A38[];
extern int D_003FAF14;
extern int D_003FAF18;
extern int FUN_00176f38(void *, void *, int);

void FUN_0017d628(void)
{
    D_003FAF14 = FUN_00176f38(D_003D1A18, D_003D1A28, 1);
    D_003FAF18 = FUN_00176f38(D_003D1A18, D_003D1A38, 1);
}
