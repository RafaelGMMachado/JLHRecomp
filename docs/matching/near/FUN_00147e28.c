extern unsigned char D_1FC0000[];

void FUN_00147e28(void)
{
    int i = 0;
    unsigned char *p = D_1FC0000;
    do {
        i++;
        if (*p != 0xA5)
            *(int *)0 = 0;
        p = D_1FC0000 + i;
    } while (i < 0x1400);
}
