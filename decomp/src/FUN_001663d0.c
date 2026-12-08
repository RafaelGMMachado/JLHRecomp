struct S { float a, b, c, d; unsigned char e, f, g; };
extern float D_003F72C8, D_003F860C, D_003F7F80, D_003F7F7C;
extern unsigned char D_003FA9A4, D_003FA1A0, D_003F7DF8;

void FUN_001663d0(struct S *s)
{
    s->a = D_003F72C8;
    s->e = D_003FA9A4;
    s->d = D_003F860C;
    s->g = D_003FA1A0;
    { float t = D_003F7F80; s->b = t; t = D_003F7F7C; s->c = t; }
    s->f = D_003F7DF8;
}
