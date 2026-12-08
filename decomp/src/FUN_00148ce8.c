struct Obj { int a; };
extern struct Obj D_003FAA58;
extern char D_004D5B00[];
asm(".extern D_003FAA58, 4");
extern void FUN_0017c720(void *);
extern void FUN_0017c738(void *, int);
extern void FUN_00384640(void *);
void FUN_00148ce8(int a, int b)
{
    if (b == 0xFFFF) {
        if (a) {
            FUN_0017c720(&D_003FAA58);
            FUN_00384640(D_004D5B00);
        } else {
            FUN_0017c738(&D_003FAA58, 2);
        }
    }
}
