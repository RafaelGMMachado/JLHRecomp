struct N { int a; int b; };
extern struct N *FUN_0033fee0(void);

int FUN_00340050(void)
{
    struct N *n = FUN_0033fee0();
    if (n)
        return n->b;
    return 0;
}
