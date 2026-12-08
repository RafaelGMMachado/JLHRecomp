typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef float f32; typedef double f64;
struct S__FUN_00110da8 { char b[24]; };
extern struct S__FUN_00110da8 D_003A63E8; /* unlockables_shop_martian_manhunter_true_form_skin; +0x1 unlockables_shop_flash_jay_garrick_skin; +0x2 unlockables_shop_green_lantern_retro_skin; +0x3 unlockables_shop_zatanna_classic_blue_skin; +0x4 unlockables_shop_aquaman; +0x5 unlockables_shop_martian_manhunter_modern_look_skin; +0x6 unlockables_shop_green_lantern_bald_skin; +0x7 unlockables_shop_superman_recovery_suit_skin; +0x8 unlockables_shop_zatanna_identity_crisis_skin; +0x9 unlockables_shop_wonder_woman_toga_skin; +0xA unlockables_shop_flash_wally_west_skin; +0xB unlockables_shop_huntress; +0xC unlockables_shop_green_lantern_kyle_rayner; +0xD unlockables_shop_batman_classic_blue_skin; +0xE unlockables_shop_wonder_woman_biker_style_skin; +0xF unlockables_shop_superman_earth_2_skin; +0x10 unlockables_shop_hawkgirl; +0x11 unlockables_shop_batman_infiltration_suit_skin; +0x12 unlockables_shop_green_arrow; +0x13 unlockables_shop_green_lantern_hal_jordan; +0x14 unlockables_shop_superman_kandor_skin */
void FUN_001c02c8(int a0, unsigned char a1);
void FUN_00110e08(u8 *arg0) {
    *arg0 |= 0x20;
    D_003A63E8.b[0] = 1;
    FUN_001c02c8(1, 1U);
    D_003A63E8.b[1] = 1;
    FUN_001c02c8(4, 1U);
    D_003A63E8.b[2] = 1;
    FUN_001c02c8(5, 1U);
    D_003A63E8.b[3] = 1;
    FUN_001c02c8(6, 1U);
    D_003A63E8.b[5] = 1;
    FUN_001c02c8(1, 2U);
    D_003A63E8.b[6] = 1;
    FUN_001c02c8(5, 2U);
    D_003A63E8.b[7] = 1;
    FUN_001c02c8(0, 1U);
    D_003A63E8.b[8] = 1;
    FUN_001c02c8(6, 2U);
    D_003A63E8.b[9] = 1;
    FUN_001c02c8(3, 1U);
    D_003A63E8.b[0xA] = 1;
    FUN_001c02c8(4, 2U);
    D_003A63E8.b[0xD] = 1;
    FUN_001c02c8(2, 1U);
    D_003A63E8.b[0xE] = 1;
    FUN_001c02c8(3, 2U);
    D_003A63E8.b[0xF] = 1;
    FUN_001c02c8(0, 2U);
    D_003A63E8.b[0x11] = 1;
    FUN_001c02c8(2, 2U);
    D_003A63E8.b[0x14] = 1;
    FUN_001c02c8(0, 3U);
}