/* Turns three self-relative offsets into pointers. */
struct Hdr { int a; int b; int o8; int oC; int o10; };
extern void FUN_001aed90(int);

void FUN_0014d3c0(struct Hdr *h)
{
    h->o8 += (int)h;
    h->oC += (int)h;
    h->o10 += (int)h;
    FUN_001aed90(h->o10);
}
