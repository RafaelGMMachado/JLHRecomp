/* Hypothesis: address of member. */
struct O { int p; char *f4; };

char *func_00273ED0(struct O *o)
{
    return o->f4 + 0xA8;
}
