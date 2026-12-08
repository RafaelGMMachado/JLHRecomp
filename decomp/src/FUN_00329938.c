struct Obj { int a; };
extern struct Obj D_003FC000;
extern char D_006D18B8[];
asm(".extern D_003FC000, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
extern void FUN_00329908(void *);
void FUN_00329938(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FC000);
            FUN_00329908(D_006D18B8);
        } else {
            FUN_0017c738(&D_003FC000, 2);
        }
    }
}
