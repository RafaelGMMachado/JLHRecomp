/* Faltam 3 palavras: a 1a carga de D_003F81D0 (teste de nulo) usa $v1; no jogo usa $v0. */
extern char * volatile D_003F81D0;
extern char D_003A6608[];
extern void FUN_001aa2a0(void);

char *FUN_001aea70(int a)
{
    char *r;
    char *o;

    o = D_003F81D0;
    if (!o)
        FUN_001aa2a0();
    o = D_003F81D0;
    {
        int t = *(int *)o;
        int delta = *(short *)(t + 0x18);

        t = *(int *)(t + 0x1C);
        r = ((char *(*)(char *, int, int))t)(o + delta, a, 0);
    }
    if (!r)
        r = D_003A6608;
    return r;
}
