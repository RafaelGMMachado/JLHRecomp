int FUN_00144098(short a, short b, int *out)
{
    if (out) { short d = a - b; *out = d < 0 ? -d : d; }
    if ((short)(a - b) > 0) return -1; return 1;
}
