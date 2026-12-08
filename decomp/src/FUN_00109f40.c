/* Places an effect at (x, y, z), oriented by the normal `dir` (or by the object's
   angles), with camera shake. The game's sqrtf is FUN_0036e610. */
#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct Mtx { f32 m[3][4]; };
struct Obj { char pad[0x64]; s16 roll; u16 yaw; };
struct Rng { u32 seed; };

extern f32 D_003FAC08;
extern struct Rng D_003F7278;
extern float sqrtf(float);
extern void FUN_00374bec(void *, s32, s32);
extern void FUN_00140fb0(struct Mtx *);
extern void FUN_00141bf0(struct Mtx *, s32, s16);
extern s32 FUN_00162de0(void);
extern s32 FUN_0010a648(struct Obj *);
extern void FUN_001bbe20(V3 *, struct Mtx *);

static inline void clear_mtx(struct Mtx *m)
{
    FUN_00374bec(m, 0, sizeof(*m));
}

static inline void set(V3 *v, f32 x, f32 y, f32 z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline V3 cross(const V3 *a, const V3 *b)
{
    V3 r;

    r.x = a->y * b->z - a->z * b->y;
    r.y = a->z * b->x - a->x * b->z;
    r.z = a->x * b->y - a->y * b->x;
    return r;
}

static inline void normalize(V3 *v)
{
    f32 s = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline f32 randf(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.seed >> 16) * 0.0000152587890625f;
}

void FUN_00109f40(struct Obj *o, V3 *dir, f32 x, f32 y, f32 z)
{
    struct Mtx m;
    V3 pos;

    clear_mtx(&m);
    set(&pos, x, y, z);
    if (dir) {
        V3 axis;
        V3 right;
        V3 up;
        V3 fwd;

        set(&axis, 0.0f, 0.0f, 1.0f);
        set(&right, 0.0f, 0.0f, 0.0f);
        set(&up, 0.0f, 0.0f, 0.0f);
        set(&fwd, dir->x, dir->y, dir->z);
        right = cross(&fwd, &axis);
        normalize(&right);
        up = cross(&fwd, &right);
        normalize(&up);
        FUN_00140fb0(&m);
        m.m[0][0] = right.x;
        m.m[0][3] = right.y;
        m.m[1][2] = right.z;
        m.m[0][1] = up.x;
        m.m[1][0] = up.y;
        m.m[1][3] = up.z;
        m.m[0][2] = fwd.x;
        m.m[1][1] = fwd.y;
        m.m[2][0] = fwd.z;
    } else {
        FUN_00140fb0(&m);
        FUN_00141bf0(&m, 0, o->yaw + 0x3FD3);
        FUN_00141bf0(&m, 2, o->roll);
    }
    if (D_003FAC08 > 0.0f && !FUN_00162de0()) {
        f32 shake = D_003FAC08;
        f32 k;

        if (FUN_0010a648(o) != 1)
            shake *= 0.5f;
        FUN_00140fb0(&m);
        FUN_00141bf0(&m, 0, o->yaw + 0x3FD3);
        FUN_00141bf0(&m, 2, o->roll);
        k = (shake + shake) * (randf() - 0.5f);
        pos.x += m.m[0][1] * k;
        pos.y += m.m[1][0] * k;
        pos.z += m.m[1][3] * k;
        D_003FAC08 -= 0.5f;
    }
    FUN_001bbe20(&pos, &m);
}
