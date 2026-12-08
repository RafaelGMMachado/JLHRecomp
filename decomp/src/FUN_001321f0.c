/* Hypothesis: keeps the object while flag bit 0 is set and the target state
   is 0xF; otherwise deletes it through the virtual destructor.  The two
   identical branches give the game's register allocation (vcall-dup-branch). */
struct VEnt { short delta; short index; void (*fn)(); };
struct Obj { char pad[8]; struct VEnt *vt; int flags; };
extern char *FUN_0025a298(void *);
static inline int differs(char *m) { return *(int *)(m + 0x784) ^ 0xF; }

int FUN_001321f0(struct Obj *self)
{
    char *m = FUN_0025a298((char *)self + 4);
    if (!(self->flags & 1) || differs(m)) {
        if (self) {
            if (self->vt) { self->vt[21].fn((char *)self + self->vt[21].delta, 3); return 0; }
            else { self->vt[21].fn((char *)self + self->vt[21].delta, 3); return 0; }
        }
        return 0;
    }
    return 1;
}
