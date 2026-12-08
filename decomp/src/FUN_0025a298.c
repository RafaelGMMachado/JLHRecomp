/* Hypothesis: singleton fallback. */
struct Q { char p[0xC]; int fC; };
extern char D_006C7400[];

int FUN_0025a298(struct Q **pp)
{
    struct Q *q = *pp;
    if (q)
        return q->fC;
    return (int)D_006C7400;
}
