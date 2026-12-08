/* Copies a 256-byte name and terminates it. */
extern void FUN_003756a0(char *, const char *, int);

void FUN_0016bca0(char *o, const char *s)
{
    FUN_003756a0(o + 0x538, s, 0x100);
    o[0x638] = 0;
}
