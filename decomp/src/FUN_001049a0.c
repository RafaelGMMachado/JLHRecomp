struct Msg { unsigned int a0; int a4; };
extern int FUN_00104810(int, int);

int FUN_001049a0(void *ctx, struct Msg *m)
{
    if ((m->a0 >> 2) != 1)
        return -1;
    if (FUN_00104810(m->a4, -1))
        return 0;
    return -1;
}
