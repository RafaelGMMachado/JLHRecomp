struct P { char p[0x1B4]; int f; };
struct O { struct P *p; };
extern void FUN_00174b78(void *);

void FUN_001d6b00(struct O *o)
{
    FUN_00174b78((char *)o->p + 0x1B4);
}
