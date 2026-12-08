/* Returns 0 for b == 2 or b == 0x12, else 1. The game puts the 1 in the delay slot of the
   second branch; `if (b != 2 && b != 0x12) return 1; return 0;` reproduces that. */
int func_001DDB80(int a, int b)
{
    if (b != 2 && b != 0x12)
        return 1;
    return 0;
}
