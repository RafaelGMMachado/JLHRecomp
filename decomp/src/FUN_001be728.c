void FUN_001be728(char *o)
{
    int i = 0;
    char *p;
    do {
        p = o + 0x572;
        p = p + i * 2;
        *(short *)p = 0;
        i++;
    } while (i < 8);
}
