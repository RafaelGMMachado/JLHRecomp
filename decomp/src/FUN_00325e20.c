struct U { int v; } __attribute__((packed));

int FUN_00325e20(char *o, int a)
{
    if (a < ((struct U *)(o + 0x18))->v)
        ((struct U *)(o + 0x18))->v = a;
    return 0;
}
