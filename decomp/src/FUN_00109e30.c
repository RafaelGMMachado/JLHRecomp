/* Stores channel i of the short table at +0x68 and, if i is the current one,
   applies it right away (sister of FUN_00109e68).  The no-op `o++; o--;`
   found by the permuter for FUN_00109e68 also puts o->cur in $v0 here. */
struct Obj { char pad[0x50]; int cur; char pad2[0x14]; short h68[8]; };
extern void FUN_00109db8(struct Obj *, int);

void FUN_00109e30(struct Obj *o, int i, int v)
{
    o->h68[i] = v;
    o++;
    o--;
    if (i == o->cur)
        FUN_00109db8(o, v);
}
