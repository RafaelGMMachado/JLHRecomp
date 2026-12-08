extern int FUN_00104db8(void *);
extern void FUN_00104e10(void *, int);

int FUN_00104e78(void *p)
{
    int r = FUN_00104db8(p);
    FUN_00104e10(p, r);
    return r;
}
