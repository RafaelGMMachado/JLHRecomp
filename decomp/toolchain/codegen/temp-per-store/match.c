/* Clears five fields through o->q, reloading the pointer each time (the stores may alias o->q).
   A temporary for two of the five loads (b and d) gives the game's single $v0; without it the
   cc1 alternates $v0/$v1. */
struct P { char p[0xC]; int a; int b; int c; int d; int e; };
struct O { char p[0x144]; struct P *q; };

void FUN_001df700(struct O *o)
{
    struct P *t;
    o->q->a = 0;
    t = o->q;
    t->b = 0;
    o->q->c = 0;
    t = o->q;
    t->d = 0;
    o->q->e = 0;
}
