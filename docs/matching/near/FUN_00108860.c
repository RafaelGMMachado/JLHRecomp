asm(".extern D_003F6DE8, 4");
extern int D_003F6DE8;

struct Ent { char pad[0x18]; short mask; unsigned char flags; char pad2; };
struct Slot { struct Ent *list; char pad[0x1C]; };
struct SlotList { char pad[4]; char count; char pad2[3]; struct Slot slot[1]; };

/* Hypothesis: looks up a handle (list index << 16 | one-bit mask) in a slot list; clears (a3 != 0) the bit; returns an error code. */
int FUN_00108860(struct SlotList *l, struct Ent *key, unsigned h, int clear)
{
    unsigned idx = h >> 16;
    int mask = h & 0xFFFF;
    int ok;
    int found;
    int i;
    struct Slot *p;
    if ((int)idx >= 4) {
    fail:
        D_003F6DE8 = 4;
        return 4;
    }
    ok = 0;
    if (mask != 0)
        ok = ((mask - 1) & mask) == 0;
    if (!ok)
        goto fail;
    found = 0;
    for (i = l->count - 1, p = &l->slot[i]; i >= 0; i--, p--) {
        if (p->list == key) {
            struct Ent *e = (struct Ent *)((char *)key + idx * 8);
            found = 1;
            if ((e->flags & 1) && (e->mask & mask)) {
                if (clear)
                    e->mask ^= mask;
                return 0;
            }
        }
    }
    if (found) {
        D_003F6DE8 = 2;
        return 2;
    }
    D_003F6DE8 = 3;
    return 3;
}
