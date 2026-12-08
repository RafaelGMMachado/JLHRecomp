/* Local typedefs: the table tests of earlier batches reject include directives in this range. */
typedef short s16;
typedef int s32;
typedef float f32;

/* g++ 2.95 virtual table entry: { delta, index, function }. */
struct VEnt { s16 delta; s16 index; void *(*fn)(); };
struct VObj { struct VEnt *vt; };
struct Control { char pad[0xC]; void *obj; };
/* padded so that the local is a block object, placed first in the frame */
struct Handle { struct Control *c; s32 pad[3]; };
typedef struct V3 { f32 x, y, z; } V3;
struct Mtx { f32 m[3][4]; };

struct Hero {
    struct VEnt *vt;
    char pad04[0x364];
    s32 player;             /* 0x368 */
};

struct PlayerSlot { s32 character; char pad[0xB4]; };
extern struct PlayerSlot D_006C2D60[];

extern s32 FUN_001ca4f0(struct Hero *);
extern struct VObj *FUN_0025a298(struct Handle *);
extern void FUN_0025a200(struct Handle *, void *);
extern void FUN_00374bec(void *, s32, s32);
extern void FUN_00259510(void *, void *);
extern void *FUN_0017b380(s32);
extern void FUN_0029e5e0(void *, V3 *, void *, void *, void *, void *, s32, f32);
extern void FUN_00182110(void *);
extern void FUN_001ca648(struct Hero *);
extern void FUN_001ca4e8(struct Hero *, s32);
extern s32 FUN_00167d10(void);
extern void FUN_00174b78(struct Handle *);

static inline void *vcall(void *obj, s32 slot)
{
    struct VObj *o = obj;

    return o->vt[slot].fn((char *)o + o->vt[slot].delta);
}

static inline void clear_mtx(struct Mtx *m)
{
    FUN_00374bec(m, 0, sizeof(*m));
}

static inline s32 valid(struct Handle *h)
{
    struct Control *c = h->c;
    s32 r = 0;

    if (c)
        r = c->obj != 0;
    return r;
}

#define SET_FLAGS(mask)                                              \
    {                                                                \
        struct VObj *o = vcall(self, 39);                            \
        struct VEnt *e = &o->vt[9];                                  \
        e->fn((char *)o + e->delta,                                  \
              (s32)(__SIZE_TYPE__)vcall(vcall(self, 39), 8) & (mask)); \
    }

/* Runs only in states 4 and 5 (in state 5, only if a virtual query agrees):
   spawns an effect at the target and resets per-character flags. Names are hypotheses. */
void FUN_001caf90(struct Hero *self)
{
    struct Handle h;
    struct Mtx mtx;
    V3 pos;
    s32 character;

    if (FUN_001ca4f0(self) != 4) {
        struct VObj *o;
        if (FUN_001ca4f0(self) != 5)
            return;
        o = vcall(self, 37);
        if (!vcall(o, 7))
            return;
    }
    {
        struct VObj *o = vcall(self, 37);
        struct Handle *src = vcall(o, 3);
        h.c = 0;
        FUN_0025a200(&h, FUN_0025a298(src));
    }
    if (valid(&h)) {
        void *effect;
        clear_mtx(&mtx);
        FUN_00259510(FUN_0025a298(&h), &mtx);
        effect = FUN_0017b380(0x248);
        {
            struct VObj *t = FUN_0025a298(&h);
            pos = *(V3 *)vcall(t, 1);
        }
        FUN_0029e5e0(effect, &pos, &mtx,
                     vcall(vcall(FUN_0025a298(&h), 39), 2),
                     vcall(vcall(FUN_0025a298(&h), 39), 4),
                     vcall(vcall(FUN_0025a298(&h), 39), 6),
                     0x8306, 1.0f);
        FUN_00182110(FUN_0025a298(&h));
    }
    {
        struct VObj *o = vcall(self, 37);
        o->vt[5].fn((char *)o + o->vt[5].delta, self);
    }
    FUN_001ca648(self);
    FUN_001ca4e8(self, 0);
    character = D_006C2D60[self->player].character;
    if (character == 9) {
        SET_FLAGS(~2)
    } else if (character == 11 || character == 12) {
        SET_FLAGS(~1)
    } else if (character == 3) {
        if (FUN_00167d10() == 11)
            SET_FLAGS(~1)
    }
    FUN_00174b78(&h);
}
