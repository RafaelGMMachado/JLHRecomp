extern char D_003DA290[];
extern void FUN_00380ec0(int, char *, int, int);

int FUN_001f5ea8(int a, unsigned char k)
{
    int r;
    if (k != 0x7F) {
        r = 1;
    } else {
        FUN_00380ec0(0x800, D_003DA290, 0x7F, 0x7F);
        r = 0;
    }
    return r;
}
