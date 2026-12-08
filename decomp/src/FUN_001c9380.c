struct O { char pad[0x4A0]; void *x; };
struct M { int w[12]; };
extern void FUN_00189318(struct M *, struct O *, int);
extern void FUN_00197608(void *, int, float *, float);
extern void FUN_00197358(void *, struct M *, float);

void FUN_001c9380(struct O *o)
{
    struct M m;
    float v[2];

    if (o->x) {
        FUN_00189318(&m, o, 0x11);
        v[0] = 1.0f;
        v[1] = 0.0f;
        FUN_00197608(o->x, 4, v, 5.0f);
        FUN_00197358(o->x, &m, 0.016666668f);
    }
}
