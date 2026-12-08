/* Loads the word at +0xC0 of the object pointed to by +0x30. */
struct T { char p[0xC0]; int v; };
struct O { char p[0x30]; struct T *t; };

int func_0039FEF0(struct O *o)
{
    return o->t->v;
}
