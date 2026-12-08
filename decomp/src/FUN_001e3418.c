extern unsigned long FUN_00188fc8(int);
extern void FUN_001e1318(int, int);

void FUN_001e3418(int o, int a)
{
    if (a == 0 || !(FUN_00188fc8(a) & 0xAC00800300UL))
        FUN_001e1318(o, a);
}
