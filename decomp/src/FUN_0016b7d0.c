#define FLD(T, p, off) (*(T *)((char *)(p) + (off)))
/* Stores a value and notifies. */
extern void *D_003F7AE0;
extern void FUN_00170b28(void *);

void FUN_0016b7d0(char *o, int a)
{
    FLD(int, o, 0x63C) = a;
    FUN_00170b28(D_003F7AE0);
}
