/* Local typedefs: the table tests of earlier batches reject include directives in this range. */
typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef float f32;

/* g++ 2.95 virtual table entry: { delta, index, function }. */
struct VEnt { s16 delta; s16 index; void *fn; };
struct Db { struct VEnt *vt; };
struct Key { s32 name; s32 hash; s32 pad[2]; };

typedef s32 (*FindFn)(void *, struct Key *, struct Key *, struct Key *);
typedef f32 (*ValueFn)(void *, struct Key *, struct Key *, struct Key *);

struct Mod { u8 kind; u8 value; };
struct Power { u8 count; struct Mod mods[5]; };
struct CharPowers { struct Power powers[10]; char pad[10]; };
struct PlayerSlot { s32 character; char pad[0xB4]; };

extern struct Db *D_003F7540;
extern struct PlayerSlot D_006C2D60[];
extern struct CharPowers D_003A5CF4[];
extern char *D_003A6400[];
extern char *D_003A6440[];
extern char D_003F8278[];

extern void FUN_0015e4c0(void);
extern void FUN_001a74d8(struct Key *, char *);
extern s32 FUN_001cd0c0(struct PlayerSlot *);
extern char *FUN_001aa628(s32, s32);
extern s32 FUN_00378d18(char *, char *);
extern void FUN_003750c0(char *, char *);
extern void FUN_00374ca4(char *, char *);

static inline struct Db *get_db(void)
{
    if (D_003F7540 == 0)
        FUN_0015e4c0();
    return D_003F7540;
}

/* The lookup is a macro and the read an inline function: that split gives the
   game's stack layout and its caching of the key addresses. */
#define FIND_VALUE(found, name, field, keys)                         \
    {                                                                \
        struct Db *db = get_db();                                    \
        struct VEnt *e = &db->vt[15];                                \
        void *self = (char *)db + e->delta;                          \
                                                                     \
        FUN_001a74d8(&keys[0], name);                                \
        FUN_001a74d8(&keys[1], field);                               \
        FUN_001a74d8(&keys[2], table);                               \
        found = ((FindFn)e->fn)(self, &keys[0], &keys[1], &keys[2]); \
    }

static inline f32 read_value(char *name, char *field, char *table)
{
    struct Db *db = get_db();
    struct VEnt *e = &db->vt[10];
    void *self = (char *)db + e->delta;
    struct Key k[3];

    FUN_001a74d8(&k[0], name);
    FUN_001a74d8(&k[1], field);
    FUN_001a74d8(&k[2], table);
    return ((ValueFn)e->fn)(self, &k[0], &k[1], &k[2]);
}

/* Value of the stat `stat` of the power `power` (read from `table`), plus (or
   times, if `multiply`) the modifiers the character has for that power.
   Returns 0 when the table has no such value. Names are hypotheses. */
f32 FUN_001ac028(u8 multiply, u8 character, char *power, char *stat, char *table)
{
    f32 total = 0.0f;
    f32 bonus = 0.0f;
    s32 count;
    s32 i;

    {
        struct Key first[3];
        s32 found;

        FIND_VALUE(found, power, stat, first)
        /* the braces matter: they set the stack level of read_value's keys */
        if (found) {
            total = read_value(power, stat, table);
        } else {
            return total;
        }
    }
    count = FUN_001cd0c0(character == D_006C2D60[0].character ? &D_006C2D60[0] : &D_006C2D60[1]);
    for (i = 0; i < count; i++) {
        struct CharPowers *own = &D_003A5CF4[character];
        struct Power *entry = &own->powers[i];

        if (entry && FUN_00378d18(power, FUN_001aa628(character, i)) == 0) {
            s32 j;

            for (j = 0; j < entry->count; j++) {
                if (entry->mods[j].kind >= 2) {
                    char key[0x60];
                    char *mod;

                    FUN_003750c0(key, power);
                    FUN_00374ca4(key, D_003A6400[entry->mods[j].kind]);
                    FUN_00374ca4(key, stat);
                    mod = D_003A6440[entry->mods[j].value];
                    {
                        struct Key third[3];
                        s32 found;

                        FIND_VALUE(found, key, mod, third)
                        if (found) {
                            bonus += read_value(key, mod, table);
                        }
                    }
                }
            }
            if (FUN_00378d18(stat, D_003F8278) == 0 && bonus < 0.0f) {
                f32 floor = total * 0.1667f;

                if (total + bonus < floor)
                    return floor;
            }
            if (!multiply)
                total += bonus;
            else
                total *= bonus;
            break;
        }
    }
    return total;
}
