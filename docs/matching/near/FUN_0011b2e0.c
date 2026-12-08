/* Logs the current object's name, then deletes its child (hypothesis). */
struct VEntry { short delta; short index; void (*fn)(void *, int); };
struct Info { int pad; int *(*name)(void); };
struct Type { char pad[8]; struct Info *info; };
struct Child { char pad[8]; struct VEntry *vt; };
struct Cur { char pad[0xC]; struct Child *child; };
extern struct Cur *D_003FAA40;
extern char D_003CAA88[];
extern void FUN_00380ec0(int, char *, int);

void FUN_0011b2e0(void)
{
    struct Child *c;
    if (D_003FAA40) {
        FUN_00380ec0(0x1000, D_003CAA88, *((struct Type *)D_003FAA40->child)->info->name());
        c = D_003FAA40->child;
        if (c)
            c->vt[21].fn((char *)c + c->vt[21].delta, 3);
    }
}
