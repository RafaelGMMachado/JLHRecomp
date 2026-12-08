#include "../include/common.h"

typedef struct V3 { f32 x, y, z; } V3;
struct VEnt { s16 delta; s16 index; void *(*fn)(); };
struct Sub { struct VEnt *vt; char pad[0x2C]; };
struct Mover { s32 w[6]; };
struct Params { f32 speed; f32 spread; };
struct Weapon { s32 f0; struct Params *params; char pad[8]; struct VEnt *vt; };

typedef struct Proj {
    char *vt;               /* 0x00 */
    char pad04[0x54];
    struct Weapon *weapon;  /* 0x58 */
    void *owner;            /* 0x5C */
    struct Mover mover;     /* 0x60 */
    struct Sub sub;         /* 0x78 */
    char padA8[0xC];
    s16 life;               /* 0xB4 */
    s16 fB6;                /* 0xB6 */
    f32 fB8;                /* 0xB8 */
    s32 padBC;
    s64 fC0;                /* 0xC0 */
    s32 fC8;                /* 0xC8 */
} Proj;

union FloatBits { f32 f; u32 u; };

extern char D_003BE6A8[];
struct Rng { u32 seed; };
extern struct Rng D_003F7278;
extern void FUN_00188550(Proj *, void *, V3 *, s32);
extern void FUN_0025a200(void **, void *);
extern void FUN_002b6ba8(struct Mover *);
extern void FUN_002bf378(struct Sub *);
extern void FUN_002bf958(void *);
extern s64 FUN_00188fc8(void *);
extern void FUN_00188fd0(Proj *, s64);
extern void *FUN_00294700(void);
extern struct Weapon *FUN_002947c8(void *, Proj *, s32);
extern u32 FUN_003459c0(f32);
extern void FUN_002b7a70(struct Mover *, Proj *, V3 *);
extern void FUN_002b7b08(struct Mover *, f32);
extern V3 FUN_002b7a50(struct Mover *);
extern void FUN_00181ce8(Proj *);
extern void FUN_00187bd8(Proj *, void *);
extern void FUN_00188ea8(Proj *, s16);
extern void FUN_00188f00(Proj *, f32);

static inline f32 randf(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return (f32)(s32)(D_003F7278.seed >> 16) * 0.0000152587890625f;
}

static inline f32 randrange(f32 lo, f32 hi)
{
    return lo + randf() * (hi - lo);
}

/* "Quake" inverse square root without the Newton step; the bits are converted
   through (f32)u32 and __fixunssfsi (FUN_003459c0). */
static inline f32 invsqrt(f32 x)
{
    union FloatBits in, out;

    in.f = x;
    out.u = FUN_003459c0((f32)in.u * -0.5f + 1597358720.0f);
    return out.f;
}

/* Projectile constructor (returns `self`): places it at `pos`, adds a random
   spread to `aim`, normalises it and gives it the weapon speed. Names are hypotheses. */
Proj *FUN_0027c0a8(Proj *self, void *owner, V3 *pos, s16 team, V3 *aim,
                   void *arg5, void *arg6, s32 weaponId, void *parent)
{
    V3 start = *pos;
    V3 dir;
    V3 vel;
    f32 spread;
    f32 len;
    struct Mover *mover = &self->mover;
    struct Sub *sub = &self->sub;

    FUN_00188550(self, parent, &start, 0);
    self->owner = 0;
    self->vt = D_003BE6A8;
    FUN_0025a200(&self->owner, owner);
    FUN_002b6ba8(mover);
    FUN_002bf378(sub);
    FUN_002bf958(self->padA8);
    self->fB6 = 0;
    self->fC0 = 0;
    self->fC8 = 0;
    self->fB8 = 1.0f;
    FUN_00188fd0(self, FUN_00188fc8(self) | (FUN_00188fc8(owner) & ((u64)0xF000 << 21)) | 0x44000200);
    self->sub.vt[3].fn((char *)sub + self->sub.vt[3].delta, arg5);
    self->sub.vt[5].fn((char *)sub + self->sub.vt[5].delta, arg6);
    self->weapon = FUN_002947c8(FUN_00294700(), self, weaponId);

    spread = self->weapon->params->spread * 0.02f;
    dir = *aim;
    dir.x += randrange(-spread, spread);
    dir.y += randrange(-spread, spread);
    len = invsqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    dir.x *= len;
    dir.y *= len;
    dir.z *= len;

    {
        f32 speed;
        vel = dir;
        speed = self->weapon->params->speed;
        vel.x = dir.x * speed;
        vel.y = dir.y * speed;
        vel.z = dir.z * speed;
    }
    FUN_002b7a70(mover, self, &vel);
    FUN_002b7b08(mover, 0.0f);
    {
        struct Weapon *w = self->weapon;
        struct VEnt *e = &w->vt[2];
        e->fn((char *)w + e->delta, pos, (vel = FUN_002b7a50(mover), &vel), &self->fB6);
    }
    FUN_00181ce8(self);
    FUN_00187bd8(self, self->sub.vt[2].fn((char *)sub + self->sub.vt[2].delta));
    FUN_00188ea8(self, team);
    FUN_00188f00(self, 6.0f);
    self->life = 300;
    return self;
}
