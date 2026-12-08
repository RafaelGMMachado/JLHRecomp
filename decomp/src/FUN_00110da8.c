extern void FUN_001acf48(void *);
struct S { char b[0x18]; };
extern struct S D_003A63E8;
void FUN_00110da8(unsigned char *o)
{
    struct S *s;
    FUN_001acf48(o);
    *o |= 8;
    s = &D_003A63E8;
    s->b[4] = 1; s->b[11] = 1; s->b[12] = 1; s->b[16] = 1; s->b[18] = 1; s->b[19] = 1; s->b[21] = 1; s->b[22] = 1;
}
