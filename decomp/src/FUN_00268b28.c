/* Hypothesis: member destructor and forward. */
extern void FUN_002bfd98(void *);
extern void FUN_00256c10(void *, int, int, int);

void FUN_00268b28(char *o)
{
    FUN_002bfd98(o + 0x1BC);
    FUN_00256c10(o, 0, 1, 1);
}
