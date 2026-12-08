struct S1 { char pad[0x216]; short a; short b; };
struct S0 { char pad[8]; struct S1 *p; };
extern struct S0 *D_003FAAFC;

int FUN_0014f820(void)
{
    struct S1 *s = D_003FAAFC->p;
    return s->b - s->a;
}
