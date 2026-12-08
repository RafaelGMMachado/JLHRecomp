struct O { char b0; char pad[3]; int sub; void *p; };
extern void *FUN_0025a298(void *);
extern void FUN_00196008(void *);
extern int FUN_00192e50(void *);
extern void FUN_00195fe8(void *);
extern void FUN_00193b38(void *);

int FUN_00193ab0(struct O *o)
{
    void *s = FUN_0025a298(&o->sub);
    int r;
    FUN_00196008(s);
    r = FUN_00192e50(o->p);
    FUN_00195fe8(s);
    if (r == 1) {
        FUN_00193b38(o);
        o->b0 = 0;
    } else if (r == 0) {
        o->b0 = 0;
    }
    return r;
}
