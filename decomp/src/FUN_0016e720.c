struct vent { short delta; short index; void (*fn)(void *, char *); };
extern int FUN_00171d90(void);
extern char *FUN_00380ef8(int);
extern void FUN_0016ba78(char *, float);

void FUN_0016e720(char *o)
{
    char *p;

    switch (*(int *)(o + 0x75C)) {
    case 0:
        break;
    case 2:
        p = FUN_00380ef8(FUN_00171d90());
        (*(struct vent **)p)[4].fn(p + (*(struct vent **)p)[4].delta, o + 0x760);
    case 1:
        FUN_0016ba78(o, 0.8f);
        break;
    }
}
