struct E { int a, b; };
extern volatile struct E D_006BC000[];
extern volatile int D_003FB124;
extern volatile int D_003FB128;

void FUN_001b34b0(int a, int b)
{
    int next = (D_003FB124 + 1) & 0x3F;

    if (next != D_003FB128) {
        D_006BC000[D_003FB124].a = a;
        D_006BC000[D_003FB124].b = b;
        D_003FB124 = next;
    }
}
