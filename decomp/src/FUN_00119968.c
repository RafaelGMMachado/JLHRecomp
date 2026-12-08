struct B16 { char b[16]; };
extern struct B16 D_003A5450;

int FUN_00119968(char *buf)
{
    char *start = buf;
    D_003A5450 = *(struct B16 *)buf;
    buf += 16;
    return buf - start;
}
