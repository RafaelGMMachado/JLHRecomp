struct O { int x0; void *x4; };
extern int FUN_001487c0(void *, void *);

int FUN_0038caa0(struct O *a, struct O *b)
{
    return FUN_001487c0(a->x4, b->x4) == 0;
}
