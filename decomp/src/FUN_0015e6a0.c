/* Sets the three words and caches their hash. */
struct Key { int x0; int a; int b; int c; int h; };
extern int FUN_0015e718(struct Key *);

void FUN_0015e6a0(struct Key *k, int a, int b, int c)
{
    k->a = a;
    k->b = b;
    k->c = c;
    k->h = FUN_0015e718(k);
}
