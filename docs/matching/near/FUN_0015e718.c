s32 FUN_0015e718(void *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0_2 = arg0->unk4;
    temp_v0 = (arg0->unk8 + (temp_v0_2 << 6) + (temp_v0_2 << 0x10)) - temp_v0_2;
    return (arg0->unkC + (temp_v0 << 6) + (temp_v0 << 0x10)) - temp_v0;
}
