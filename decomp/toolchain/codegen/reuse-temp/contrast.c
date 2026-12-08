/* Contrast for reuse-temp: the natural copy with no temporary. cc1 allocates
   $a2 for the first word and $v1 for the second; the game uses $v1 for both
   (2 words differ). */
struct O { int a; int b; };

struct O *FUN_001a7560(struct O *o, struct O *s)
{
    o->a = s->a;
    o->b = s->b;
    return o;
}
