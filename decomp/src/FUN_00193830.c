struct E { float a; float b; int c; };
struct O { char pad[8]; void *p; int c; int n; int d; int e; struct E v[1]; };
extern void FUN_00192a10(void *);

void FUN_00193830(struct O *o)
{
    int i;
    FUN_00192a10(o->p);
    i = 0;
    if (o->n > 0) {
again:
        o->v[i].a = -1.0f;
        o->v[i].b = -1.0f;
        i++;
        if (i < o->n)
            goto again;
    }
    o->n = 0;
}
