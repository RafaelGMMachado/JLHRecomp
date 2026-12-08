extern int *FUN_00176d48(char *);
extern void FUN_00118290(int, char *);
extern void FUN_00380ec0(int, char *, char *);
extern void FUN_00350a48(char *, char *);
extern char D_003D0560[];

int *FUN_00176ec0(char *name)
{
    int *r = FUN_00176d48(name);

    if (r == 0) {
        FUN_00118290(1, name);
        FUN_00380ec0(2, D_003D0560, name);
        FUN_00350a48(D_003D0560, name);
        *r = 0;
    }
    return r;
}
