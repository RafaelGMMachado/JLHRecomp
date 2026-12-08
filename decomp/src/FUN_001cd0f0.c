struct E { char p[0xB8]; };
extern struct E D_006C2D60[];
extern int FUN_001cd0c0(struct E *);

int FUN_001cd0f0(int i)
{
    return FUN_001cd0c0(&D_006C2D60[i]);
}
