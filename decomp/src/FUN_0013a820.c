/* Reads a flag of the object returned by FUN_0025a298 for the member at +4. */
struct Info { char pad[0x49c]; int f; };
extern struct Info *FUN_0025a298(void *);

int FUN_0013a820(char *o)
{
    return FUN_0025a298(o + 4)->f ^ 1;
}
