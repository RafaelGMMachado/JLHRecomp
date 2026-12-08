struct Obj { int a; };
extern struct Obj D_003FB530;
asm(".extern D_003FB530, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
void FUN_00245bb8(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FB530);
        } else {
            FUN_0017c738(&D_003FB530, 2);
        }
    }
}
