/* Copy constructor through FUN_0015e6a0. */
struct Key { int x0; int a; int b; int c; int h; };
extern void FUN_0015e6a0(struct Key *, int, int, int);

void FUN_0015e790(struct Key *k, struct Key *src)
{
    FUN_0015e6a0(k, src->a, src->b, src->c);
}
