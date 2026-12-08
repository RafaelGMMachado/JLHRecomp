/* Copies four words of the source block into the sub-object at +0xA8 and then
   refreshes it.  The do/while(0) around the call keeps the argument setup in
   source order (map rule do-while-barrier). */
struct O {
    char pad0[0xA8];
    int sub[2];
    int a;
    char pad1[0x1C];
    int b;
    char pad2[0x1C];
    int c;
    char pad3[0x1C];
    int d;
    char pad4[0x14C];
    char *src;
    char pad5[0x178];
    int alt;
};
extern void FUN_00108588(void *, int);

void FUN_001ca6b8(struct O *o)
{
    char *src = o->src;
    int t;

    if (!o->alt) {
        t = *(int *)(src + 0x14C);
        o->a = t;
        t = *(int *)(src + 0x154);
        o->b = t;
        t = *(int *)(src + 0x15C);
        o->c = t;
        t = *(int *)(src + 0x15C);
    } else {
        t = *(int *)(src + 0x2BC);
        o->a = t;
        t = *(int *)(src + 0x2C4);
        o->b = t;
        t = *(int *)(src + 0x2C4);
        o->c = t;
        t = *(int *)(src + 0x2C4);
    }
    o->d = t;
    do {
        FUN_00108588(o->sub, 4);
    } while (0);
}
