struct item { char c[0x98]; };
struct owner { char pad[0xC08]; struct item items[8]; char pad2[0x100]; };

char *FUN_0016cd10(struct owner *o, int i)
{
    if (i < 0 || i >= *(int *)((char *)o + 0xDE4))
        return 0;
    if (!o->items[i].c[0])
        return 0;
    return (char *)&o->items[i];
}
