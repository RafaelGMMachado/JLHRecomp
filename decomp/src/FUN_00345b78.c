extern char D_003EF4D8[];
extern void FUN_0017c7e8();
struct O { char pad[4]; void *p; };
void FUN_00345b78(struct O *o, int f)
{
    o->p = D_003EF4D8;
    if (f & 1) FUN_0017c7e8();
}
