/* Reads a flag of the object returned by FUN_0025a298 for the member at +4. */
struct Info { char pad[0x4a8]; int f; };
extern struct Info *FUN_0025a298(void *);

int FUN_0013a658(char *o)
{
    return FUN_0025a298(o + 4)->f ^ 1;
}
