struct S { unsigned int key; int a, b; };
extern struct S D_005EAE70[];

int func_00181AC0(unsigned char *a, unsigned char *b)
{
    unsigned int x = D_005EAE70[*a].key;
    unsigned int y = D_005EAE70[*b].key;

    if (y >= x)
        return x < y ? -1 : 0;
    return 1;
}
