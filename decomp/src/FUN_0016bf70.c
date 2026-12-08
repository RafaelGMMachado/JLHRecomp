/* Copies a 256-byte name, terminates it, and refreshes. */
extern void FUN_003756a0(char *, const char *, int);
extern void FUN_0016bef0(char *);

void FUN_0016bf70(char *o, const char *s)
{
    FUN_003756a0(o + 0x654, s, 0x100);
    o[0x754] = 0;
    FUN_0016bef0(o);
}
