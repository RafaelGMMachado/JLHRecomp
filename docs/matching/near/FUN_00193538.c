s32 FUN_00193538(void *arg0) {
    s32 var_a0;
    void *temp_v1;
    void *var_v1;

    temp_v1 = arg0->unk24;
    var_a0 = 0;
    if (temp_v1 != NULL) {
        var_a0 = 1;
        var_v1 = temp_v1->unk18;
loop_2:
        if (var_v1 != NULL) {
            var_a0 += 1;
            if (var_a0 < 0x11) {
                var_v1 = var_v1->unk18;
                goto loop_2;
            }
        }
    }
    return var_a0;
}
