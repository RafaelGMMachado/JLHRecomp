extern char D_003CFA88[];
extern void FUN_00380ec0(int, char *, int);

int FUN_0016c900(char *o, int v)
{
    int r;

    if ((unsigned int)(v + 1) < 3) {
        *(int *)(o + 0xDE0) = v;
        r = 1;
    } else {
        FUN_00380ec0(0x800, D_003CFA88, v);
        r = 0;
    }
    return r;
}
