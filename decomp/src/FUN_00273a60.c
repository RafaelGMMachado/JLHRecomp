/* Hypothesis: clear and forward. */
struct O { int p; struct P *f4; int f8; };
extern void FUN_00106570(void *);

void FUN_00273a60(struct O *o)
{
    o->f8 = 0;
    FUN_00106570((char *)o->f4 + 0xA8);
}
