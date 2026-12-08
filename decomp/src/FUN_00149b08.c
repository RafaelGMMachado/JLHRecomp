struct Obj { int a; };
struct T { void (*a)(void); void (*b)(void); void (*c)(void); };
extern struct Obj D_003FAAB8;
extern struct T D_00561780;
asm(".extern D_003FAAB8, 4");
extern void FUN_0017c720(struct Obj *);
extern void FUN_0017c738(struct Obj *, int);
extern void FUN_00149010(void);
extern void FUN_001490b8(void);
extern void FUN_00149160(void);

void FUN_00149b08(int init, int prio)
{
    if (prio == 0xFFFF) {
        if (init) {
            FUN_0017c720(&D_003FAAB8);
            D_00561780.a = FUN_00149010;
            D_00561780.b = FUN_001490b8;
            D_00561780.c = FUN_00149160;
        } else {
            FUN_0017c738(&D_003FAAB8, 2);
        }
    }
}
