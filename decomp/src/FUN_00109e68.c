/* Stores channel i of the float table at +0xA0 and, if i is the current one,
   applies it right away.  Found by the permuter (decomp/toolchain/permuter/FUN_00109e68):
   the no-op `o++; o--;` makes cc1 read o->cur into $v0 instead of $v1. */
struct Obj { char pad[0x50]; int cur; char pad2[0x4c]; float fa0[8]; };
extern void FUN_00109dc0(struct Obj *, int, float);

void FUN_00109e68(struct Obj *o, int i, float v)
{
    o->fa0[i] = v;
    o++;
    o--;
    if (i == o->cur)
        FUN_00109dc0(o, i, v);
}
