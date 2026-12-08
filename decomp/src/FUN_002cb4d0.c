typedef struct VE { short d; short i; void *(*fn)(void *); } VE;
typedef struct VG { short d; short i; void (*fn)(void *, void *, int); } VG;
extern void FUN_002cad58(void *self);

void FUN_002cb4d0(void *self)
{
    void *a;
    void *b;
    void *c;
    void *a2;
    void *b2;
    a = (*(VE **)self)[36].fn((char *)self + (*(VE **)self)[36].d);
    b = (*(VE **)a)[7].fn((char *)a + (*(VE **)a)[7].d);
    (*(VG **)b)[5].fn((char *)b + (*(VG **)b)[5].d, self, 1);
    a2 = (*(VE **)self)[36].fn((char *)self + (*(VE **)self)[36].d);
    b2 = (*(VE **)a2)[7].fn((char *)a2 + (*(VE **)a2)[7].d);
    (*(VG **)b2)[7].fn((char *)b2 + (*(VG **)b2)[7].d, self, 0x400000);
    FUN_002cad58(self);
}
