extern int D_003F85F8;

int func_00102D28(void)
{
    int n = D_003F85F8;
    int i = 1;
    if (i < n) {
    again:
        i++;
        if (i < n)
            goto again;
    }
    return 0;
}
