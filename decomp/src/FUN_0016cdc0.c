extern int FUN_00164d40(int);

int FUN_0016cdc0(char *o, int v, int i)
{
    if (i < 0 || i >= *(int *)(o + 0xDE4))
        return 0;
    *(int *)(o + 0xBB4) = v;
    if (v > 0) {
        *(char *)(o + 0xBB8) = FUN_00164d40(v);
        *(char *)(o + 0xBB9) = 0;
    } else {
        *(char *)(o + 0xBB8) = 0;
    }
    return 1;
}
