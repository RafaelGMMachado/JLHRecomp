struct list { int a, b, c; };
extern int D_003FADB0;
extern char D_00576068[];
extern char D_005760A0[];
extern struct list D_005760D8;
extern struct list D_005760E8;
extern void FUN_0017c720(int *);
extern void FUN_0017c738(int *, int);
extern void FUN_00174798(char *);
asm(".extern D_003FADB0, 4");

void FUN_001747d0(int construct, int priority)
{
    if (priority == 0xFFFF) {
        if (construct) {
            FUN_0017c720(&D_003FADB0);
            FUN_00174798(D_00576068);
            FUN_00174798(D_005760A0);
            D_005760D8.a = 0;
            D_005760D8.b = 0;
            D_005760D8.c = 0;
            D_005760E8.a = 0;
            D_005760E8.b = 0;
            D_005760E8.c = 0;
        } else {
            FUN_0017c738(&D_003FADB0, 2);
        }
    }
}
