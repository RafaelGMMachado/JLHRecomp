struct B16 { char b[16]; };
extern struct B16 D_003A5450;

int FUN_00119930(char *buf)
{
    char *start = buf;
    *(struct B16 *)buf = D_003A5450;
    buf += 16;
    return buf - start;
}
