/* Key equality. */
struct Key { int x0; int a; int b; int c; int h; };

int FUN_0015e758(struct Key *x, struct Key *y)
{
    return x->a == y->a && x->b == y->b && x->c == y->c;
}
