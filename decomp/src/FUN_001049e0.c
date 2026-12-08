struct Cmd { unsigned int n; int a1; int a2; };
extern int FUN_00104810(int, int);
int FUN_001049e0(void *state, struct Cmd *c)
{
    if ((c->n >> 2) != 2) {
        return -1;
    }
    if (FUN_00104810(c->a1, c->a2 != 0)) {
        return 0;
    }
    return -1;
}
