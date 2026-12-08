/* Hypothesis: percentage getter. */
struct O { char p[0x38C]; float f38C; };

float FUN_001ec8a8(struct O *o)
{
    return o->f38C / 100.0f;
}
