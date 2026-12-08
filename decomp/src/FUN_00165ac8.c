/* Linear congruential generator; returns bit 16 of the new seed. */
extern unsigned int D_003F7278;

int FUN_00165ac8(void)
{
    D_003F7278 = D_003F7278 * 0x19660D + 0x3C6EF35F;
    return (D_003F7278 >> 16) & 1;
}
