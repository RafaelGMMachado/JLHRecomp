extern int FUN_001ca4f0(int);
extern void FUN_001cba28(int, float, float);
extern void FUN_001ca4e8(int, int);
extern void FUN_001caf90(int, int);

void FUN_001ddad0(int *p)
{
    if (FUN_001ca4f0(*p) == 1) {
        FUN_001cba28(*p, 0.75f, 100.0f);
        FUN_001ca4e8(*p, 0);
    } else if (FUN_001ca4f0(*p) == 4) {
        FUN_001caf90(*p, 0);
    }
}
