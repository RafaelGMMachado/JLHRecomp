struct U { int v; } __attribute__((packed));

int FUN_00325d08(char *o, int v)
{
    ((struct U *)(o + 0x74))->v = v;
    return 0;
}
