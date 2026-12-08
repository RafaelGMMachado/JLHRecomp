extern char D_00696A10[];
void FUN_001a4840(int h)
{
    if (h != -1 && (h & 0x8000))
        *(char *)(D_00696A10 + (h & 0xFF) * 0x50 + 0x3B) = 1;
}
