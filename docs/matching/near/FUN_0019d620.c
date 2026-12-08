struct E { char name[0x20]; int v; };
extern void FUN_00374bec(void *, int, int);
extern void FUN_0019d3c0(struct E *, int);
extern char D_00682340[];

int FUN_0019d620(struct E *list)
{
    struct E *base, *q;

    FUN_00374bec(D_00682340, 0, 0x1000);
    base = list;
    for (q = list; q->name[0] != 0; q++, list++)
        FUN_0019d3c0(q, q->v);
    list++;
    return (char *)list - (char *)base;
}
