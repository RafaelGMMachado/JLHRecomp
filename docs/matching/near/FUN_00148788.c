u16 *FUN_00148788(u16 *arg0, s32 arg1) {
    u16 *var_v0;
    u16 var_v1;

    var_v0 = arg0;
    var_v1 = *var_v0;
    if (var_v1 != 0) {
loop_1:
        if (var_v1 != (arg1 & 0xFFFF)) {
            var_v0 += 2;
            var_v1 = *var_v0;
            if (var_v1 == 0) {
                goto block_3;
            }
            goto loop_1;
        }
    } else {
block_3:
        var_v0 = NULL;
    }
    return var_v0;
}
