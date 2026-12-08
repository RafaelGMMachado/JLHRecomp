/* Builds a local record with FUN_0019d198/FUN_0019d248 and passes it on. */
struct Arg { char pad[4]; int x4; };
extern void FUN_0019d198(void *, void *, int);
extern void *FUN_0019d248(void *);
extern int FUN_002a0c28(void *);

int FUN_002a16d8(void *a, struct Arg *b)
{
    char buf[0x110];
    FUN_0019d198(buf, a, b->x4);
    return FUN_002a0c28(FUN_0019d248(buf));
}
