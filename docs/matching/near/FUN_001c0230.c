/* Faltam 2 palavras: o endereco do registro fica em $v0; no jogo fica em $v1. */
struct R { char b0; unsigned char b1; unsigned char b2; char pad[0x75]; };
extern struct R D_003A5CE0[];
extern void FUN_001c0210(int);

void FUN_001c0230(int i)
{
    int t = (int)D_003A5CE0;

    t = i * 0x78 + t;
    t = ((struct R *)t)->b2;
    if (t == 0xFF)
        FUN_001c0210(i);
}
