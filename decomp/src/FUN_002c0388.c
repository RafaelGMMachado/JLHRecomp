extern char D_003C2CA0[];
extern void FUN_002bf9a0(void *, int);
extern void FUN_002bf3d8(void *, int);
extern void FUN_002bf598(void *, int);
extern void FUN_002b6c10(void *, int);
extern void FUN_002b82a0(void *, int);
extern void FUN_002b7b78(void *, int);
extern void FUN_002bd870(void *, int);
extern void FUN_001887d0(void *, int);
extern void FUN_0017b3b0(void *);

void FUN_002c0388(char *self, int flags)
{
    *(char **)self = D_003C2CA0;
    FUN_002bf9a0(self + 0x478, 2);
    FUN_002bf3d8(self + 0x448, 2);
    FUN_002bf598(self + 0x3E8, 2);
    FUN_002b6c10(self + 0x3D0, 2);
    FUN_002b82a0(self + 0x348, 2);
    FUN_002b7b78(self + 0x334, 2);
    FUN_002bd870(self + 0x58, 2);
    FUN_001887d0(self, 0);
    if (flags & 1)
        FUN_0017b3b0(self);
}
