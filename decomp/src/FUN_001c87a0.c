/* Plays a voice line of a player's hero for the event `event`, unless the same
   event is still on cooldown. */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef int s64 __attribute__((mode(DI))); /* 64 bits no EE e no host */

struct VEnt { s16 delta; s16 index; void *fn; };
struct Db { struct VEnt *vt; };
struct Key { s32 name; s32 hash; s32 pad[2]; };
typedef s32 (*FindStrFn)(void *, struct Key *, struct Key *, struct Key *, char **);

struct Hero { char pad[0x3D4]; s16 cooldown; s16 lastEvent; };
struct PlayerSlot { s32 character; char pad04[8]; f32 health; char pad10[0x5C]; struct Hero *hero; char pad70[0x48]; };
struct Rng { u32 seed; };

extern struct PlayerSlot D_006C2D60[];
extern struct Db *D_003F7540;
extern struct Rng D_003F7278;
extern u32 D_003F736C;
extern char D_003F7D52;
extern char D_003F789E;
extern char *D_003A68A8[];
extern char D_003D77A8[], D_003D77B8[], D_003D77C8[], D_003D77D8[], D_003D77E8[];
extern char D_003D77F8[], D_003D7808[], D_003D7818[], D_003D7828[], D_003D7838[];
extern char D_003F8848[], D_003F8858[];
extern s64 D_003F8850;

extern s32 FUN_00181650(s32);
extern void FUN_00375cc8(char *, char *, s32);
extern void FUN_0015e4c0(void);
extern void FUN_001a74d8(struct Key *, char *);
extern void FUN_003750c0(char *, char *);
extern void FUN_00374ca4(char *, char *);
extern void FUN_001a0ed0(s32, char *, s32);

static inline struct Db *get_db(void)
{
    if (D_003F7540 == 0)
        FUN_0015e4c0();
    return D_003F7540;
}

static inline u32 rand16(void)
{
    D_003F7278.seed = D_003F7278.seed * 0x19660D + 0x3C6EF35F;
    return D_003F7278.seed >> 16;
}

void FUN_001c87a0(s32 player, s16 event)
{
    struct Hero *hero;
    s32 character;
    char name[0x10];

    if (!FUN_00181650(player))
        return;
    if (!D_003F7D52 && D_003F789E)
        return;
    if (D_006C2D60[player].health <= 0.0f)
        return;
    hero = D_006C2D60[player].hero;
    if (hero && event == hero->lastEvent && hero->cooldown > 0)
        return;
    name[0] = 0;
    character = D_006C2D60[player].character;
    switch (event) {
    case 1:
        FUN_00375cc8(name, D_003D77A8, rand16() % 3 + 1);
        break;
    case 2:
        FUN_00375cc8(name, D_003D77B8, rand16() % 6 + 1);
        break;
    case 3:
        FUN_00375cc8(name, D_003D77C8, (D_003F736C & 1) + 1);
        break;
    case 4:
        FUN_00375cc8(name, D_003D77D8, rand16() % 3 + 1);
        break;
    case 5:
        FUN_00375cc8(name, D_003D77E8, (rand16() & 3) + 1);
        break;
    case 8:
        FUN_00375cc8(name, D_003D77F8, (D_003F736C & 1) + 1);
        break;
    case 12:
        FUN_00375cc8(name, D_003D7808, (D_003F736C & 1) + 1);
        break;
    case 13:
        FUN_00375cc8(name, D_003D7818, (D_003F736C & 1) + 1);
        break;
    case 14:
        FUN_00375cc8(name, D_003D7828, (D_003F736C & 1) + 1);
        break;
    case 19:
        FUN_00375cc8(name, D_003F8848, (D_003F736C & 1) + 1);
        break;
    case 20:
        *(s64 *)name = D_003F8850;
        break;
    case 0:
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
    case 15:
    case 16:
    case 17:
    case 18:
    case 21:
    case 22:
        break;
    }
    if (name[0]) {
        char *found = 0;
        struct Db *db = get_db();
        struct VEnt *e = &db->vt[8];
        void *self = (char *)db + e->delta;
        char path[0x20];
        struct Key keys[3];

        FUN_001a74d8(&keys[0], D_003D7838);
        FUN_001a74d8(&keys[1], name);
        FUN_001a74d8(&keys[2], D_003A68A8[character]);
        if (((FindStrFn)e->fn)(self, &keys[0], &keys[1], &keys[2], &found)) {
            FUN_003750c0(path, found);
            FUN_00374ca4(path, D_003F8858);
            FUN_001a0ed0(1, path, 0x24);
            if (hero) {
                hero->lastEvent = event;
                hero->cooldown = event == 12 ? 600 : 240;
            }
        }
    }
}
