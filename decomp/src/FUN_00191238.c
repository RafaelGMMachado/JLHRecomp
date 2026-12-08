struct K { int a, b, c, d; unsigned char e; };

int FUN_00191238(struct K *x, struct K *y)
{
    int r = 0;
    if (x->a == y->a && x->b == y->b && x->c == y->c && x->d == y->d)
        r = x->e == y->e;
    return r;
}
