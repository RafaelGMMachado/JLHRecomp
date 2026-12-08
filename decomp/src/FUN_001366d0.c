/* g++ 2.95 constructor shape with two inline three-word clears (hypothesis). */
extern char D_003B3028[];
extern void FUN_0011b358(char *);
struct V3 { int x, y, z; };
static inline void clear(struct V3 *v) { v->x = 0; v->y = 0; v->z = 0; }

char *FUN_001366d0(char *self)
{
    FUN_0011b358(self);
    *(char **)(self + 8) = D_003B3028;
    clear((struct V3 *)(self + 0xC));
    clear((struct V3 *)(self + 0x18));
    return self;
}
