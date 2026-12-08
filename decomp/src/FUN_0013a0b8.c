/* Hypothesis: countdown that deletes the object when it expires
   (vcall-dup-branch). */
struct VEnt { short delta; short index; void (*fn)(); };
struct Obj { char pad[8]; struct VEnt *vt; float time; float step; };

int FUN_0013a0b8(struct Obj *self)
{
    self->time -= self->step;
    if (self->time <= 0.0f && self) {
        if (self->vt) { self->vt[21].fn((char *)self + self->vt[21].delta, 3); return 1; }
        else { self->vt[21].fn((char *)self + self->vt[21].delta, 3); return 1; }
    }
    return 1;
}
