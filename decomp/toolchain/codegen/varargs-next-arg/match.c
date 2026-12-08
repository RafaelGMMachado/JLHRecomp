extern char D_003B7038[];
extern void FUN_00376b60(void *, int, const char *, void *);
extern float FUN_0031c6e8(void);
struct O { char pad[0x84]; float t; char *vt; };

struct O *FUN_00196698(struct O *o, const char *fmt, ...)
{
    void *ap = (char *)__builtin_next_arg(fmt) - 0x30;
    o->vt = D_003B7038;
    FUN_00376b60(o, 0x7F, fmt, ap);
    o->t = FUN_0031c6e8();
    return o;
}
