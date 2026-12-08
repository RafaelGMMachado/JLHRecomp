/* Global setter; the store sits in the delay slot of jr. */
extern int D_003F8070;

void FUN_001a7128(int v)
{
    D_003F8070 = v;
}
