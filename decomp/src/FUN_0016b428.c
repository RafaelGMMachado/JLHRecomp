/* Clamps a short to 15. */
struct S { short a; short b; };

void FUN_0016b428(struct S *p)
{
    int max = 15;
    if (p->b > max)
        p->b = max;
}
