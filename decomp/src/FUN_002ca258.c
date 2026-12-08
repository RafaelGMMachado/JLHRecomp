/* Hypothesis: planar distance from the object to a point reached through a chain of
   virtual calls. Vtable at +0; each entry is a `this` adjustment and a method. */
#include "../include/common.h"

typedef struct VEntry {
    s16 delta;
    s16 pad;
    void *(*method)(void *);
} VEntry;

typedef struct VObject {
    VEntry *vtable;
} VObject;

typedef struct Point {
    f32 x, y, z;
} Point;

extern f32 sqrtf(f32);

static inline void *vcall(void *object, s32 slot)
{
    VEntry *entry = &((VObject *)object)->vtable[slot];

    return entry->method((char *)object + entry->delta);
}

f32 FUN_002ca258(VObject *self)
{
    Point target = *(Point *)vcall(vcall(vcall(vcall(self, 36), 9), 6), 8);
    Point *here = vcall(self, 1);
    f32 dx = here->x - target.x;
    f32 dy = here->y - target.y;

    return sqrtf(dx * dx + dy * dy);
}
