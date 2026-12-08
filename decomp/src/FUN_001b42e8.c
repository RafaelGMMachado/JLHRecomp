struct O { char pad[0x5C]; int x; };
extern char D_003F8518[];
extern int FUN_001889d8(void *, char *, int);
extern void FUN_001b40b0(void *, int);

int FUN_001b42e8(struct O *o)
{
    if (!FUN_001889d8(o, D_003F8518, 0))
        FUN_001b40b0(o, 0);
    return o->x;
}
