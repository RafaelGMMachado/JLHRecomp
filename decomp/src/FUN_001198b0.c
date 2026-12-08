/* Counts consecutive used slots (hypothesis). */
extern unsigned long D_003A5450[2];
extern int FUN_00119840(int);

int FUN_001198b0(void)
{
    int n;
    int i;
    if (D_003A5450[0] == 0xFFFFFFFFUL && D_003A5450[1] == D_003A5450[0])
        return 0x30;
    n = 1;
    for (i = 1; i < 0x30; i++) {
        if (!FUN_00119840(i))
            break;
        n++;
    }
    return n;
}
