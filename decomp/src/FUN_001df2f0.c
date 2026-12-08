/* Applies a state change to an object: states 1 and 4 restart it, 5 and 6 only
   update the mode and the 4-bit field in flags; the others just record the state. */
typedef int s32;

struct Obj {
    char pad000[0x15C];
    s32 state;
    s32 timer;
    char pad164[8];
    s32 mode;
    char pad170[0xC];
    s32 flags;
};

extern void FUN_001e0f58(struct Obj *, s32);

void FUN_001df2f0(struct Obj *obj, s32 state)
{
    switch (state) {
    case 1:
    case 4:
        obj->timer = 0;
        FUN_001e0f58(obj, 0);
        obj->state = state;
        break;
    case 5:
        obj->mode = 2;
        obj->flags = (obj->flags & ~0x1E) | 6;
        break;
    case 6:
        obj->mode = 1;
        obj->flags = (obj->flags & ~0x1E) | 8;
        break;
    case 2:
    case 3:
    default:
        obj->state = state;
        break;
    }
}
