/* Copies the member at +0xC and returns 0. */
extern void FUN_0019d0c0(char *, char *);

int FUN_001399b0(char *a, char *b)
{
    FUN_0019d0c0(a + 0xC, b + 0xC);
    return 0;
}
