extern int FUN_0031c488(void);
extern float FUN_0031c490(void);

int FUN_0019c588(void)
{
    int base = FUN_0031c488();
    int t = FUN_0031c488();
    float v;
    if (t * FUN_0031c490() >= 0.0f) {
        int u = FUN_0031c488();
        v = u * FUN_0031c490() + 0.5f;
    } else {
        int u = FUN_0031c488();
        v = u * FUN_0031c490() - 0.5f;
    }
    return base - (int)v;
}
