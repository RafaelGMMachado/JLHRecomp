struct E { char p[0x5AC]; };
extern struct E D_006C1DF8[];
extern void FUN_001bf4e8(struct E *);

void FUN_001bf748(int i)
{
    FUN_001bf4e8(&D_006C1DF8[i]);
}
