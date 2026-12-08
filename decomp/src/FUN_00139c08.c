/* Copies the member at +0xC, clears +0x18 and returns 0. */
struct Obj { char pad[0xC]; char m[0xC]; int f18; };
extern void FUN_0019d0c0(char *, char *);

int FUN_00139c08(struct Obj *a, struct Obj *b)
{
    FUN_0019d0c0(a->m, b->m);
    a->f18 = 0;
    return 0;
}
