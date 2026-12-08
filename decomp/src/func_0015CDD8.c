/* Maps a kind (0..5) to its name string; any other value gets the fallback. */
extern char D_003F74F8[], D_003F7500[], D_003F7508[], D_003CCB68[];
extern char D_003F7510[], D_003F7518[], D_003CCB78[];

char *func_0015CDD8(void *self, unsigned int kind)
{
    switch (kind) {
    case 0:
        return D_003F74F8;
    case 5:
        return D_003F7500;
    case 1:
        return D_003F7508;
    case 4:
        return D_003CCB68;
    case 2:
        return D_003F7510;
    case 3:
        return D_003F7518;
    }
    return D_003CCB78;
}
