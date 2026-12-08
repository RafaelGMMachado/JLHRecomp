extern char D_003FAC69;
extern char D_003FAC68;
asm(".extern D_003FAC68, 1");
extern char D_003CDC78[];
extern char D_003CE3B8[];
extern void FUN_00169c58(int);
extern void FUN_00162950(void);
extern void FUN_00148240(void (*)(void), int, char *, int);
extern void FUN_00380ec0(int, char *, ...);

void FUN_001628f8(int a)
{
    D_003FAC69 = a;
    D_003FAC68 = 0;
    FUN_00169c58(0);
    FUN_00148240(FUN_00162950, 0x14, D_003CDC78, 0);
    FUN_00380ec0(1, D_003CE3B8);
}
