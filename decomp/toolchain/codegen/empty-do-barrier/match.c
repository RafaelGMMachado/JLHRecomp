struct S { float a, b, c, d; char e, f; unsigned char g; };
extern volatile float D_003F72C8, D_003F860C, D_003F7F80, D_003F7F7C;
extern int D_003FA9A4, D_003F7DF8;
extern unsigned char D_003FA1A0;

void FUN_00166428(struct S *s)
{
    float t;
    int u;
    t = s->a; D_003F72C8 = t;
    u = s->e; D_003FA9A4 = u;
    do { } while (0);
    t = s->d; D_003F860C = t;
    u = s->g; D_003FA1A0 = u;
    t = s->b; D_003F7F80 = t;
    t = s->c; D_003F7F7C = t;
    u = s->f; D_003F7DF8 = u;
}
