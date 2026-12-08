struct VEntry { short delta; short index; void (*fn)(void *, int); };
struct Obj { char pad[8]; struct VEntry *vt; int count; };

int FUN_0011efc8(struct Obj *self)
{
    if (--self->count <= 0) {
        if (self)
            self->vt[21].fn((char *)self + self->vt[21].delta, 3);
    }
    return 1;
}
