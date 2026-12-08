extern unsigned char D_00576068[];
extern unsigned short D_003FADB8;
extern unsigned short D_003FADBA;
extern unsigned short D_003FADBC;
extern unsigned short D_003FADBE;

static __inline__ int *pmax(int *a, int *b) { return *a < *b ? b : a; }

/* Hypothesis: adds a signed 4-short offset to four unsigned bytes and clamps each at 0 (pointer-returning max, values kept on the stack). */
void FUN_00172608(short *o)
{
    int v0, z0, v1, z1, v2, z2, v3, z3;
    z0 = 0;
    v0 = D_00576068[0x30] + o[0];
    D_003FADB8 = *pmax(&v0, &z0);
    z1 = 0;
    v1 = D_00576068[0x31] + o[1];
    D_003FADBA = *pmax(&v1, &z1);
    z2 = 0;
    v2 = D_00576068[0x32] + o[2];
    D_003FADBC = *pmax(&v2, &z2);
    z3 = 0;
    v3 = D_00576068[0x33] + o[3];
    D_003FADBE = *pmax(&v3, &z3);
}
