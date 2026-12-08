struct Obj { int a; };
extern struct Obj D_003FA958;
extern char D_004C0120[];
asm(".extern D_003FA958, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
extern void FUN_00110c58(void *);
void FUN_00111798(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FA958);
            FUN_00110c58(D_004C0120);
        } else {
            FUN_0017c738(&D_003FA958, 2);
        }
    }
}
