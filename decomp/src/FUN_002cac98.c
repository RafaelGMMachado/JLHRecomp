typedef struct VE { short d; short i; void *(*fn)(void *); } VE;
typedef struct VI { short d; short i; int (*fn)(void *); } VI;
typedef struct VF { short d; short i; void (*fn)(void *, unsigned short); } VF;

void FUN_002cac98(void *self)
{
    void *a;
    void *x;
    void *t;
    void *t2;
    int t3;
    VF *e;
    char *tgt;
    a = (*(VE **)self)[36].fn((char *)self + (*(VE **)self)[36].d);
    x = (*(VE **)a)[9].fn((char *)a + (*(VE **)a)[9].d);
    e = &(*(VF **)x)[7];
    tgt = (char *)x + e->d;
    t = (*(VE **)self)[36].fn((char *)self + (*(VE **)self)[36].d);
    t2 = (*(VE **)t)[9].fn((char *)t + (*(VE **)t)[9].d);
    t3 = (*(VI **)t2)[8].fn((char *)t2 + (*(VI **)t2)[8].d);
    e->fn(tgt, t3 | 0x10);
}
