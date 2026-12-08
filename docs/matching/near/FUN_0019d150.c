struct V { char p[0x28]; short d; short i; void (*fn)(void *, int); };
extern char *FUN_00380ef8(void);
void FUN_0019d150(char *o)
{
    char *b = FUN_00380ef8();
    struct V *v = *(struct V **)b;
    v->fn(b + v->d, *(int *)(o + 4));
}
