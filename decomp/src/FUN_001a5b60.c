extern int FUN_00176f38(char *, char *, int);
extern int FUN_001a43f8(int, int, float);
extern void FUN_001a36b8(int);

void FUN_001a5b60(char *self, int a1)
{
    if (*(int *)(self + 0x40) == -1) {
        int r = FUN_001a43f8(FUN_00176f38(self, self + 0x20, 1), a1, 1.0f);
        *(int *)(self + 0x40) = r;
        FUN_001a36b8(r);
    }
}
