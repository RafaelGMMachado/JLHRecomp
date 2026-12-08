asm(".extern D_003FB11C, 4");
struct N { int a; struct N *next; };
struct O { char pad[0x14]; int p; };
extern int D_003FB11C;
extern struct N D_006B45C0[];

void FUN_001b3560(struct O *o)
{
    struct N *n;

    if (o->p) {
        n = &D_006B45C0[(o->p - D_003FB11C) >> 12];
        o->p = 0;
        while (n) {
            n->a = 0;
            n = n->next;
        }
    }
}
