/* Calls FUN_002a0d88 with the second argument's member and returns 0. */
struct Arg { char pad[4]; int x4; };
extern void FUN_002a0d88(int, int);

int FUN_002a1738(void *a, struct Arg *b)
{
    FUN_002a0d88(b->x4, 0);
    return 0;
}
