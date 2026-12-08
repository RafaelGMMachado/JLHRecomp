struct A { int p; int f4; };
extern void FUN_00393d30(int *, int);

int FUN_00260090(void *a, struct A *b)
{
    int buf[4];
    int v = b->f4;
    buf[0] = 0;
    FUN_00393d30(buf, v);
    return 0;
}
