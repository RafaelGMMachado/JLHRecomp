typedef struct Xf { int w[12]; } Xf;
typedef struct Slot {
    char buf[0x1000];
    Xf x;
    int id;
    int state;
} Slot;
extern Slot D_005F4558[16];

void FUN_0018adc8(int id, Xf *src)
{
    if (id != 0) {
        Slot *base = D_005F4558;
        int i = id & 0xFF;
        if (base[i].id == id)
            (base + i)->x = *src;
    }
}
