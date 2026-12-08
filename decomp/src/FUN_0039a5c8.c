/* Hypothesis: virtual call (vtable at +0) on the object from FUN_00279030.
   One temporary holds the vtable and then the method (map rule reuse-temp). */
extern char D_006C7400[];
extern char *FUN_00279030(void *);

void FUN_0039a5c8(void)
{
    char *o = FUN_00279030(D_006C7400);
    int t = *(int *)o;
    int delta = *(short *)(t + 0x48);
    t = *(int *)(t + 0x4C);
    ((void (*)())t)(o + delta);
}
