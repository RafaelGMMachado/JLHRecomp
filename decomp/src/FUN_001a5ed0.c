extern char D_003FB0B0[8];
extern char D_003FB0B8[];
asm(".extern D_003FB0B0, 8");
extern void FUN_0017c720(char *);
extern void FUN_0017c738(char *, int);
extern void FUN_001a5ea8(char *, int);

void FUN_001a5ed0(int init, int pri)
{
    if (pri == 0xFFFF) {
        if (init) {
            FUN_0017c720(D_003FB0B0);
        } else {
            FUN_001a5ea8(D_003FB0B8, 2);
            FUN_0017c738(D_003FB0B0, 2);
        }
    }
}
