extern void FUN_00374bec(void *, int, int);

void FUN_00167038(char *self, int a1, int a2)
{
    FUN_00374bec(self, 0, 0x38);
    *(int *)self = a2;
    *(int *)(self + 0x14) = a1;
    *(int *)(self + 0x20) = -1;
    *(int *)(self + 0x1C) = -1;
}
