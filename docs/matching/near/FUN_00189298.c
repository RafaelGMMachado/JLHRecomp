typedef unsigned long u64;
extern u64 FUN_00188fc8(void *);

int FUN_00189298(void *a, void *b)
{
    if (b) {
        u64 x = FUN_00188fc8(a) & ((u64)0xF000 << 21);
        u64 y = FUN_00188fc8(b) & ((u64)0xF000 << 21);
        if (x == y)
            return 0;
        if (!(x & ((u64)0xC000 << 19)) && !(y & ((u64)0xC000 << 19)))
            return 1;
    }
    return 0;
}
