struct V { float x, y; };
extern void *FUN_001924c8(struct V *, int *, int *);
extern void FUN_00192620(void *, int, int);

void FUN_001926a8(float *p, unsigned short a, int b)
{
    struct V v;
    int x, y;
    v.x = p[0];
    v.y = p[1];
    x = 0;
    y = 0;
    FUN_00192620(FUN_001924c8(&v, &x, &y), a, b);
}
