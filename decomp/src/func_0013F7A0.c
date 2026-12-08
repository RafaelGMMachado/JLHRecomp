/* Flag test on the word at +0xC.  The mask goes through a variable: the tree
   folder turns `(x & 1) == 0` into a shift + xori + andi (rule mask-var-test). */
struct Obj { char pad[0xC]; int flags; };

int func_0013F7A0(struct Obj *o)
{
    int m = o->flags & 1;
    return m == 0;
}
