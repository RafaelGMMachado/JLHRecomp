extern s32 D_003F7580;
extern s32 D_003F7584;
extern s32 D_003F7588;

s32 FUN_0016d0b8(s32 arg0) {
    s32 var_v0;

    if (arg0 != 1) {
        var_v0 = D_003F7588;
        if (arg0 >= 2) {
            if (arg0 != 2) {
                return D_003F7588;
            }
            var_v0 = D_003F7580;
            /* Duplicate return node #6. Try simplifying control flow for better match */
            return var_v0;
        }
        return var_v0;
    }
    return D_003F7584;
}
