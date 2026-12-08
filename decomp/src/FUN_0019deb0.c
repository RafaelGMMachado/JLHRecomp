struct O { int x0; void *x4; };
extern int FUN_00323678(void *, int *);

int FUN_0019deb0(struct O *o)
{
    int r;
    if (!o->x4)
        return 0;
    if (FUN_00323678(o->x4, &r))
        return 0;
    return r;
}
