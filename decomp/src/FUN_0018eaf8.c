struct S { char pad[0x400]; short id; };
struct O { char pad[0x720]; struct S *a; struct S *b; int pad1; char used; };
extern void FUN_0018e298(int);

void FUN_0018eaf8(struct O *o)
{
    if (o) {
        FUN_0018e298(o->a->id);
        FUN_0018e298(o->b->id);
        o->a = 0;
        o->b = 0;
        o->used = 0;
    }
}
