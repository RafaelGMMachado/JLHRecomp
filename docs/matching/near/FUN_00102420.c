extern int FUN_00188fc8(void *);
extern void FUN_00188fd0(void *, int);
void FUN_00102420(void *o, int kind, int on)
{
    if (o && kind == 0xE) {
        if (on) {
            int v = FUN_00188fc8(o); do { FUN_00188fd0(o, v | 0x4000); } while (0);
        } else {
            FUN_00188fd0(o, FUN_00188fc8(o) & ~0x4000);
        }
    }
}
