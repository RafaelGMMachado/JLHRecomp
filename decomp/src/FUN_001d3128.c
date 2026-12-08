struct O { int *p; };
extern int FUN_00188fc8(int *);
extern void FUN_00188fd0(int *, int);
void FUN_001d3128(struct O *o)
{
    int **q;
    int v = FUN_00188fc8(o->p);
    o->p++;
    o->p--;
    do { q = &o->p; } while (0);
    FUN_00188fd0(*q, 0xFF7FFFFF & v);
}
