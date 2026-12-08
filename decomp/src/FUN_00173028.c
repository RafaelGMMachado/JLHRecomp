struct vec { float x, y, z; };
extern void FUN_00172ac0(struct vec *, int, int, int, int, int, int, int, int, int);
extern void FUN_00172488(void);
extern char D_003D01D8[];
extern void FUN_00148240(void (*)(void), int, char *, int);

static inline void set(struct vec *p, float x, float y, float z)
{
    p->x = x;
    p->y = y;
    p->z = z;
}

void FUN_00173028(void)
{
    struct vec v;

    set(&v, -1.0f, -1.0f, 1.0f);
    FUN_00172ac0(&v, 0x40, 0x46, 0x50, 0, 0x20, 0x20, 0x20, 0, 0x80);
    FUN_00148240(FUN_00172488, 0xC, D_003D01D8, 0);
}
