struct VE { short d; short i; void (*fn)(void *); };
struct V { char p[0x10]; short d; short i; void (*fn)(void *); };
struct O { char p[0x2C]; struct V *v; };
void FUN_0023d118(struct O *o)
{
    struct V *v = o->v;
    v->fn((char *)o + v->d);
}
