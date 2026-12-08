struct V3 { float x, y, z; };
extern int FUN_00176f38(int, int, int);
extern void FUN_001a4640(int, struct V3 *, float);

void FUN_001a5a38(int a0, int a1, struct V3 *p, float f)
{
    struct V3 v = *p;
    FUN_001a4640(FUN_00176f38(a0, a1, 1), &v, f);
}
