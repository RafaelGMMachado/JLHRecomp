typedef struct Tbl {
    unsigned keys[0x20];
    char ent[0x2100 - 0x80];
    unsigned count;
} Tbl;
extern int FUN_003751d8(char *s);
extern unsigned FUN_0019dc38(Tbl *t, char *s, int n);
extern void FUN_00380ec0(int lvl, char *fmt, char *s);
extern char D_003D2C40[];
extern char D_003FB030[];

char *FUN_0019db60(Tbl *t, char *name)
{
    unsigned i = 0;
    if (name != 0) {
        unsigned h = FUN_0019dc38(t, name, FUN_003751d8(name));
        for (i = 0; i < t->count; i++) {
            if (h == t->keys[i])
                break;
        }
    }
    if (i < t->count)
        return t->ent + i * 0x104;
    FUN_00380ec0(4, D_003D2C40, name);
    return D_003FB030;
}
