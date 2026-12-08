struct O { char p[0x790]; int a; int b; int c; };
void FUN_001ca4f8(struct O *o)
{
    int c = o->c;
    if (~c != 0) {
        int a = o->a;
        o->b = a;
        o->a = c;
        o->c = -1;
    }
}
