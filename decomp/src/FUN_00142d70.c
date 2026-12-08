/* Converts the float angle from FUN_0036dea0 to 16-bit binary angle units
   (65536 / 2pi = 10430.378). */
extern float FUN_0036dea0(float, float);

short FUN_00142d70(float y, float x)
{
    return (int)(FUN_0036dea0(y, x) * 10430.3779296875f);
}
