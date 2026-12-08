typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;
s32 FUN_00374af0(s32, s32, s32);
s32 FUN_003751d8(s32);
s32 FUN_003754d8(s32, s32, s32);
s32 FUN_00175228(s32 arg0, s32 arg1)
{
  s32 temp_s0;
  int new_var;
  s32 temp_s1;
  new_var = 1;
  if (FUN_003754d8(arg0, arg1, FUN_003751d8(arg1)) != 0)
  {
    return 0;
  }
  temp_s1 = arg0 + FUN_003751d8(arg1);
  temp_s0 = FUN_003751d8(arg0);
  FUN_00374af0(arg0, temp_s1, temp_s0 - (FUN_003751d8(arg1) - new_var));
  return 1;
}
