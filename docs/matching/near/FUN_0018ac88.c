asm(".extern D_003F7E98, 4");
typedef struct Slot {
    char buf[0x1000];
    char x[0x30];
    int id;
    int state;
} Slot;
extern Slot D_005F4558[16];
extern int D_003F7E98;
extern void FUN_00140fb0(void *p);

int FUN_0018ac88(void)
{
    int i;
    int off;
    char *b;
    int *idp;
    for (i = 0; i < 16 && (D_005F4558 + i)->id != 0; i++)
        ;
    if (i == 16)
        return 0;
    b = (char *)D_005F4558;
    off = i * 0x1038;
    idp = (int *)(b + 0x1030 + off);
    *idp = (D_003F7E98++ << 8) | i;
    FUN_00140fb0(b + 0x1000 + off);
    *(int *)(b + off + 0x1034) = 0;
    return *idp;
}
