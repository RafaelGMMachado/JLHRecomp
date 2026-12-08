struct O { int x0; void *x4; };
extern int FUN_00378d18(void *, void *);

int FUN_0038ca18(struct O *a, struct O *b)
{
    return FUN_00378d18(a->x4, b->x4) == 0;
}
