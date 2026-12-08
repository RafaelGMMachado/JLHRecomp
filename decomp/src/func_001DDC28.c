/* Hypothesis: returns 0 when b == 6 and o->p->f is non-zero, else 1.
   Caveat (permuter find): the game's registers only come out with `v` read after the merge,
   even though both branches return 1; when b != 6 that read is of an unset variable and its
   value never matters. Without the read the cc1 reuses $a0 for o->p instead of $v1. */
struct P { char p[0x3F0]; int f; };
struct O { struct P *p; };

int func_001DDC28(struct O *o, int b)
{
    int v;
    if (b == 6) {
        v = o->p->f;
        if (v != 0)
            return 0;
    }
    if (v)
        return 1;
    else
        return 1;
}
