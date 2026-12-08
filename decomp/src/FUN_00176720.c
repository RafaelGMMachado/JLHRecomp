extern char D_003F7BC0;
extern void FUN_00176630(int, int, char *, int, int);
extern void FUN_00148cc0(int);
extern void FUN_00176878(int);
extern void FUN_00147710(void);
extern void FUN_00148cc8(void);
asm(".extern D_003F7BC0, 1");

void FUN_00176720(int a, int b, int c, int d)
{
    char buf[0x10];

    FUN_00176630(a, b, buf, c, d);
    FUN_00148cc0(0xFFFFFF);
    while (D_003F7BC0) {
        FUN_00176878(0);
        FUN_00147710();
    }
    FUN_00148cc8();
}
