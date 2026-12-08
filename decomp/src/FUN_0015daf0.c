extern char *FUN_0015c9f8(int);
extern void FUN_00384ee0(void *, int);

void FUN_0015daf0(int key, int unused, int row, int col)
{
    char *s = FUN_0015c9f8(key);
    FUN_00384ee0(s + 0x38, row * *(int *)(s + 0xC) + col);
}
