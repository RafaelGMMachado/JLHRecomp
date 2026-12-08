typedef struct { char pad[0x3F0]; int x3F0; } Inner;
typedef struct { Inner *p; char pad[0x1C]; int x20; } Obj;

int func_001D10E8(Obj *o, int k)
{
    if (k == 2 && o->x20 != 0)
        return 0;
    if (k == 6) {
        int t = (int)o->p;
        t = *(int *)(t + 0x3F0);
        if (t != 0)
            return 0;
    }
    return 1;
}
