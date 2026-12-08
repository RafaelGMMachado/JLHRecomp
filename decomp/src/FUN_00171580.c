/* Clears the 128-byte table and its count. */
extern char D_00575DD0[];
extern int D_003FAD8C;
extern void FUN_00374bec(void *, int, int);

void FUN_00171580(void)
{
    D_003FAD8C = 0;
    FUN_00374bec(D_00575DD0, 0, 0x80);
}
