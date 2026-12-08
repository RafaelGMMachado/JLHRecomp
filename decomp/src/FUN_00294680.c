/* Constructor: zero the 59 words of the object and return it. */
struct Obj { int w[59]; };

struct Obj *FUN_00294680(struct Obj *o)
{
    int i;
    for (i = 58; i >= 0; i--)
        o->w[i] = 0;
    return o;
}
