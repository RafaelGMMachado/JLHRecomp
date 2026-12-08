/* Gerado por decomp/tools/known_prototypes.py. NAO EDITE A MAO.
 * Assinaturas das funcoes ja casadas em decomp/src e tipos dos dados, para o m2c (--context).
 * Nao entra no build: nenhum .c inclui este arquivo. */
typedef unsigned char u8;
typedef char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;

struct Obj__FUN_00100520 { char pad[88]; long f58; };
struct Obj__FUN_001005c0 { int a; };
struct Arg__FUN_001006d0 { int a0; int a4; int a8; };
struct Arg__FUN_00100710 { int a0; int a4; int a8; };
struct Arg__FUN_00100750 { int a0; int a4; int a8; };
struct Args__FUN_00100788 { int a0; int a1; int a2; int a3; int a4; };
struct Args__FUN_001007e0 { int a0; int a1; int a2; int a3; int a4; };
struct Args__FUN_00100858 { int a0; int a1; int a2; int a3; int a4; };
struct Arg__FUN_001008e8 { int a0; int a4; int a8; };
struct Args__FUN_00100a78 { int a0; int a1; int a2; int a3; int a4; };
struct Arg__FUN_00100ac0 { int a0; int a4; int a8; };
struct Arg__FUN_00100d20 { int a0; int a4; int a8; };
struct Arg__FUN_00100d50 { int a0; int a4; int a8; };
struct Arg__FUN_00100e00 { int a0; int a4; int a8; };
struct Arg__FUN_00101448 { int a0; int a4; int a8; };
struct Arg__FUN_00101468 { int a0; int a4; int a8; };
struct Args__FUN_00101620 { int a0; int a1; int a2; int a3; int a4; };
struct Args__FUN_001016f8 { int a0; int a1; int a2; int a3; int a4; };
struct Args__FUN_00101880 { int a0; int a1; int a2; int a3; int a4; };
struct Arg__FUN_00101a18 { int a0; int a4; int a8; };
struct Args__FUN_00101a50 { int a0; int a1; int a2; int a3; int a4; };
struct Arg__FUN_00101aa0 { int a0; int a4; int a8; };
struct Args__FUN_00101ae0 { int a0; int a1; int a2; int a3; int a4; };
struct Args__FUN_00101b28 { int a0; int a1; int a2; int a3; int a4; };
struct Arg__FUN_00101cf0 { int a0; int a4; int a8; };
struct Arg__FUN_00101f88 { int a0; int a4; int a8; };
struct Arg__FUN_00101fc8 { int a0; int a4; int a8; };
struct Arg__FUN_001021e8 { int a0; int a4; int a8; };
struct Args__FUN_00102220 { int a0; int a1; int a2; int a3; int a4; };
struct Args__FUN_00102bb0 { int a0; int a1; };
struct Arg__FUN_00103020 { int a0; int a4; int a8; };
struct Arg__FUN_00103060 { int a0; int a4; int a8; };
struct Arg__FUN_00103498 { int a0; int a4; int a8; int ac; };
struct Arg__FUN_001034c0 { int a0; int a4; int a8; int ac; };
struct Args__FUN_001034f0 { int a0; int a1; int a2; int a3; int a4; };
struct Arg__FUN_00103578 { int a0; int a4; int a8; int ac; };
struct Cmd__FUN_00103828 { unsigned int n; int a1; int a2; };
struct Cmd__FUN_001038a8 { unsigned int n; int a1; int a2; };
struct Cmd__FUN_00103ae8 { unsigned int n; int a1; int a2; };
struct Cmd__FUN_00103c00 { unsigned int n; int a1; int a2; };
struct Cmd__FUN_00103c80 { unsigned int n; int a1; int a2; };
struct Rec__FUN_001044b0 { int a0; int a4; char s8[76]; char s54[4]; };
struct Msg__FUN_001049a0 { unsigned int a0; int a4; };
struct Cmd__FUN_001049e0 { unsigned int n; int a1; int a2; };
struct V3__FUN_00104d68 { int x, y, z; };
struct V4__FUN_00104d68 { int x, y, z, w; };
struct O__FUN_00104d68 { int p0; struct V3__FUN_00104d68 a; struct V3__FUN_00104d68 b; struct V4__FUN_00104d68 c; struct V4__FUN_00104d68 d; };
struct Q__FUN_00104db8 { float x, y, z, w; };
struct Q__FUN_00104e10 { float x, y, z, w; };
struct Ref__FUN_00106570 { char p[20]; void *back; };
struct Slot__FUN_00106570 { struct Ref__FUN_00106570 *ref; char p[28]; };
struct O__FUN_00106570 { int x0; char count; char max; short flags; int x8; struct Slot__FUN_00106570 s[1]; };
struct Ref__FUN_001068b8 { char p[20]; void *back; };
struct Slot__FUN_001068b8 { void *def; struct Ref__FUN_001068b8 *ref; float f8, fC, f10, f14, f18; short x1C; short x1E; };
struct O__FUN_001068b8 { int x0; char count; char max; unsigned short flags; struct Slot__FUN_001068b8 s[1]; };
struct Owner__FUN_00106dc0 { char p[1552]; void *back; };
struct Def__FUN_00106dc0 { int x0; int len; };
struct Slot__FUN_00106dc0 { struct Def__FUN_00106dc0 *def; char p[20]; float t; int x1C; };
struct O__FUN_00106dc0 { struct Owner__FUN_00106dc0 *owner; char count; char max; short flags; struct Slot__FUN_00106dc0 s[1]; };
struct I__FUN_00106ee0 { int k; char pad2[28]; };
struct O__FUN_00106ee0 { char pad[4]; char n; char pad1[3]; struct I__FUN_00106ee0 it[1]; };
struct Owner__FUN_00108588 { char p[1552]; void *back; };
struct Ref__FUN_00108588 { char p[20]; void *back; };
struct Slot__FUN_00108588 { struct Ref__FUN_00108588 *ref; char p[28]; };
struct O__FUN_00108588 { struct Owner__FUN_00108588 *owner; char count; char max; short flags; int x8; struct Slot__FUN_00108588 s[1]; };
struct Obj__FUN_001085f8 { int a0; int a4; };
struct Owner__FUN_00108610 { char p[1552]; void *back; };
struct Ref__FUN_00108610 { char p[20]; void *back; };
struct Slot__FUN_00108610 { struct Ref__FUN_00108610 *ref; char p[28]; };
struct O__FUN_00108610 { struct Owner__FUN_00108610 *owner; char count; char max; short flags; int x8; struct Slot__FUN_00108610 s[1]; };
struct Obj__FUN_00108a68 { int a; };
struct Obj__FUN_001095f0 { int a; };
struct V3__FUN_00109678 { int x, y, z; };
struct V3__FUN_00109bb8 { float x, y, z; };
struct O__FUN_00109bb8 { char p0[312]; short x138, x13A; char p13C[12]; float f148; char b14C, b14D; char p14E[6]; struct V3__FUN_00109bb8 v154; char p160[3049]; unsigned char bD49; };
struct O__FUN_00109c30 { char p0[312]; short x138, x13A; char p13C[12]; float f148; char b14C, b14D; char p14E[6]; float f154, f158, f15C; char p160[70]; };
struct Obj__FUN_00109db0 { char pad[100]; short h; };
struct Obj__FUN_00109db8 { char pad[102]; short h; };
struct Obj__FUN_00109e28 { char pad[148]; float f94; };
struct Obj__FUN_00109e30 { char pad[80]; int cur; char pad2[20]; short h68[8]; };
struct Obj__FUN_00109e68 { char pad[80]; int cur; char pad2[76]; float fa0[8]; };
struct Obj__FUN_00109f38 { char pad[76]; int x4c; };
struct Obj__FUN_0010a5e8 { char pad[100]; short f64; };
struct Obj__FUN_0010a5f0 { char pad[102]; short h66; };
struct Obj__FUN_0010a5f8 { char pad[124]; float f7c; };
struct Obj__FUN_0010a600 { char pad[76]; int x4c; int x50; int x54; char pad2[40]; int x80; char pad3[8]; float f8c; int x90; };
struct Obj__FUN_0010a640 { char pad[80]; int x; };
struct Obj__FUN_0010a648 { char pad[52]; int x; };
struct Obj__FUN_0010a650 { char pad[241]; char f1; };
struct O__FUN_0010c100 { char p[128]; float f80; };
struct Obj__FUN_0010d120 { char pad[184]; float fb8; };
struct Obj__FUN_0010ec48 { char pad[324]; short h144; };
struct Obj__FUN_0010ec50 { char pad[52]; int x34; };
struct Obj__FUN_0010ec68 { char pad[52]; int x34; };
struct Obj__FUN_0010ec78 { int a; };
struct E16__FUN_00110580 { int a, b, c, d; };
struct S__FUN_00110da8 { char b[24]; };
struct Obj__FUN_00111798 { int a; };
struct O__FUN_00112d00 { char p0[924]; void *x39C; char p3A0[48]; void *vt; };
struct Obj__FUN_00112e30 { char pad[972]; int x3cc; };
struct V3__FUN_00112e40 { int x, y, z; };
struct O__FUN_00112e40 { char p0[864]; struct V3__FUN_00112e40 a, b, c, d; };
struct FUN_00112eb0_object__FUN_00112eb0 { char pad[944]; unsigned int count; };
struct V3__FUN_00112ed8 { int x, y, z; };
struct O__FUN_00112ed8 { char p0[768]; char x300[160]; int x3A0; int x3A4; };
struct Obj__FUN_00115220 { int a; };
struct Obj__FUN_001152a8 { int a; };
struct Obj__FUN_001182d0 { int a; };
struct Obj__FUN_001191c8 { int a; };
struct Obj__FUN_001199a0 { int a; };
struct Obj__FUN_0011a1c8 { int a; };
struct Obj__FUN_0011a250 { int a; };
struct Obj__FUN_0011a2e0 { int a; };
struct Obj__FUN_0011b258 { int a; };
struct VEnt__FUN_0011ba08 { short delta; short index; int (*fn)(); };
struct Obj__FUN_0011ba08 { char pad[8]; struct VEnt__FUN_0011ba08 *vt; };
struct VEnt__FUN_0011dcf8 { short delta; short index; int (*fn)(); };
struct Obj__FUN_0011dcf8 { char pad[8]; struct VEnt__FUN_0011dcf8 *vt; };
struct VEnt__FUN_0011e9a0 { short delta; short index; int (*fn)(); };
struct Obj__FUN_0011e9a0 { char pad[8]; struct VEnt__FUN_0011e9a0 *vt; };
struct Self__FUN_0011ef70 { char pad[4]; int ref; char pad2[36]; int value; };
struct VEntry__FUN_0011efc8 { short delta; short index; void (*fn)(void *, int); };
struct Obj__FUN_0011efc8 { char pad[8]; struct VEntry__FUN_0011efc8 *vt; int count; };
struct Obj__FUN_0011f1f0 { int a0; int a4; int a8; int xc; };
struct VEnt__FUN_0011fe08 { short delta; short index; int (*fn)(); };
struct Obj__FUN_0011fe08 { char pad[8]; struct VEnt__FUN_0011fe08 *vt; };
struct VEnt__FUN_00120a40 { short delta; short index; int (*fn)(); };
struct Obj__FUN_00120a40 { char pad[8]; struct VEnt__FUN_00120a40 *vt; };
struct VEnt__FUN_00121dd0 { short delta; short index; int (*fn)(); };
struct Obj__FUN_00121dd0 { char pad[8]; struct VEnt__FUN_00121dd0 *vt; };
struct Obj__FUN_00121ef0 { int a0; int a4; char *vt; };
struct VEntry__FUN_00122cf0 { short delta; short index; void (*fn)(void *, int); };
struct Obj__FUN_00122cf0 { char pad[8]; struct VEntry__FUN_00122cf0 *vt; char pad2[8]; int count; int limit; };
struct VEntry__FUN_0012b760 { short delta; short index; void (*fn)(void *, int); };
struct Child__FUN_0012b760 { char pad[16]; struct VEntry__FUN_0012b760 *vt; };
struct Obj__FUN_0012b760 { char pad[8]; char *vt; struct Child__FUN_0012b760 *child; };
struct Obj__FUN_00131158 { char pad[8]; char *vt; unsigned char flags; };
struct VEnt__FUN_001321f0 { short delta; short index; void (*fn)(); };
struct Obj__FUN_001321f0 { char pad[8]; struct VEnt__FUN_001321f0 *vt; int flags; };
struct Obj__FUN_00132510 { char pad[8]; char *vt; unsigned char flags; };
struct Obj__FUN_001328d8 { char pad[8]; void *vt; unsigned char flags; };
struct VEnt__FUN_00132970 { short delta; short index; void (*fn)(); };
struct Obj__FUN_00132970 { char pad[8]; struct VEnt__FUN_00132970 *vt; int flags; };
struct Obj__FUN_00132bf8 { char pad[8]; void *vt; unsigned char flags; };
struct Obj__FUN_00133328 { char pad[8]; void *vt; unsigned char flags; };
struct Obj__FUN_00134bf8 { int a0; int a4; char *vt; };
struct VEnt__FUN_00136ae8 { short delta; short index; void (*fn)(); };
struct Obj__FUN_00136ae8 { char pad[8]; struct VEnt__FUN_00136ae8 *vt; int flags; int pad2; int limit; int count; };
struct Obj__FUN_00136eb8 { int a0; int a4; char *vt; char xc[4]; };
struct VEnt__FUN_00139980 { short delta; short index; int (*fn)(); };
struct Obj__FUN_00139980 { char pad[8]; struct VEnt__FUN_00139980 *vt; };
struct VEnt__FUN_00139bd8 { short delta; short index; int (*fn)(); };
struct Obj__FUN_00139bd8 { char pad[8]; struct VEnt__FUN_00139bd8 *vt; };
struct Obj__FUN_00139c08 { char pad[12]; char m[12]; int f18; };
struct Obj__FUN_00139d30 { char pad[8]; void *vt; };
struct VEnt__FUN_0013a0b8 { short delta; short index; void (*fn)(); };
struct Obj__FUN_0013a0b8 { char pad[8]; struct VEnt__FUN_0013a0b8 *vt; float time; float step; };
struct Obj__FUN_0013a588 { char pad[8]; void *vt; };
struct Obj__FUN_0013a770 { char pad[8]; void *vt; };
struct VEnt__FUN_0013bc00 { short delta; short index; int (*fn)(); };
struct Obj__FUN_0013bc00 { char pad[8]; struct VEnt__FUN_0013bc00 *vt; };
struct Obj__FUN_0013bd50 { char pad[8]; void *vt; };
struct Obj__FUN_0013bed8 { char pad[8]; void *vt; };
struct Obj__FUN_0013e120 { char pad[8]; void *vt; };
struct Obj__FUN_0013e748 { char pad[8]; void *vt; };
struct VEnt__FUN_0013f770 { short delta; short index; int (*fn)(); };
struct Obj__FUN_0013f770 { char pad[8]; struct VEnt__FUN_0013f770 *vt; };
struct VEnt__FUN_0013faf0 { short delta; short index; int (*fn)(); };
struct Obj__FUN_0013faf0 { char pad[8]; struct VEnt__FUN_0013faf0 *vt; };
struct V3__FUN_001424a8 { float x, y, z; };
typedef struct V3__FUN_001424a8 V3__FUN_001424a8;
struct V3__FUN_00142640 { float x, y, z; };
typedef struct V3__FUN_00142640 V3__FUN_00142640;
struct V3__FUN_001427d0 { float x, y, z; };
typedef struct V3__FUN_001427d0 V3__FUN_001427d0;
struct Vec3__FUN_00142db0 { float x, y, z; };
struct Vec2__FUN_00142df8 { float x, y; };
struct Vec3__FUN_00143018 { float x, y, z; };
struct Vec3__FUN_001430c8 { float x, y, z; };
struct Vec3__FUN_00143508 { float x, y, z; };
struct Obj__FUN_00145c58 { int a; };
struct Vec__FUN_00145c58 { float x, y, z; };
struct Blk__FUN_00147e10 { int a; int b; int c; };
struct E__FUN_00148358 { int a, b; char *name; int c; };
struct Obj__FUN_00148ce8 { int a; };
struct Obj__FUN_00149b08 { int a; };
struct Obj__FUN_0014b6e0 { char pad[22]; short n; };
struct Obj__FUN_0014d338 { int a; };
struct Hdr__FUN_0014d3c0 { int a; int b; int o8; int oC; int o10; };
struct Obj__FUN_0014f840 { int a; };
struct Obj__FUN_001502f8 { int a; };
struct S__FUN_00154f60 { char pad[160]; short a; short b; };
struct V3__FUN_001552b8 { int x, y, z; };
struct Obj__FUN_001552b8 { struct V3__FUN_001552b8 a; struct V3__FUN_001552b8 b; };
struct V3__FUN_00155760 { int x, y, z; };
struct Obj__FUN_00155760 { struct V3__FUN_00155760 a; struct V3__FUN_00155760 b; };
struct V3__FUN_00155c58 { int x, y, z; };
struct Obj__FUN_00155c58 { struct V3__FUN_00155c58 a; struct V3__FUN_00155c58 b; };
struct P__FUN_00158368 { float x, y, z; };
struct Obj__FUN_001594b8 { char pad[88]; int n; };
struct Obj__FUN_0015e478 { void *vt; };
struct Obj__FUN_0015e490 { void *vt; };
struct S__FUN_0015e650 { char *vt; int a, b, c, d; };
struct Key__FUN_0015e6a0 { int x0; int a; int b; int c; int h; };
struct Key__FUN_0015e6d8 { int x0; int a; int b; int c; int h; };
struct Key__FUN_0015e758 { int x0; int a; int b; int c; int h; };
struct Key__FUN_0015e790 { int x0; int a; int b; int c; int h; };
struct Obj__FUN_0015ea48 { int a; };
struct P__FUN_00162bf8 { float x, y; };
struct S__FUN_001663d0 { float a, b, c, d; unsigned char e, f, g; };
struct S__FUN_00166428 { float a, b, c, d; char e, f; unsigned char g; };
struct V3__FUN_00166480 { int x, y, z; };
struct Obj__FUN_00166480 { int a, b, c; struct V3__FUN_00166480 v; };
struct Obj__FUN_00167c88 { int a; };
struct obj__FUN_0016a160 { short s0, s2; char pad4[64]; float f44, f48; int x4c; char pad50[16]; int x60, x64, x68, x6c, x70, x74, x78; };
struct S__FUN_0016b428 { short a; short b; };
struct O__FUN_0016b8a0 { int pad; float x, y; };
struct O__FUN_001712a0 { int a; int n; };
struct O__FUN_001712a8 { int a; unsigned int n; };
struct Obj__FUN_001714e8 { int a; };
struct Obj__FUN_00171c78 { int a; };
struct Obj__FUN_00171d00 { int a; };
struct Obj__FUN_00171f90 { int a; };
struct vec__FUN_00173028 { float x, y, z; };
struct N__FUN_001730a8 { struct N__FUN_001730a8 *next; struct N__FUN_001730a8 *prev; };
struct N__FUN_00173128 { struct N__FUN_00173128 *next; struct N__FUN_00173128 *prev; char pad[40]; float x; float y; };
struct N__FUN_001731d0 { struct N__FUN_001731d0 *next; struct N__FUN_001731d0 *prev; char pad[40]; float x; float y; };
struct N__FUN_00173298 { struct N__FUN_00173298 *next; struct N__FUN_00173298 *prev; char pad[40]; float x; float y; };
struct V3__FUN_00174798 { int x, y, z; };
struct Obj__FUN_00174798 { int a, b, c; struct V3__FUN_00174798 v; struct V3__FUN_00174798 w; };
struct list__FUN_001747d0 { int a, b, c; };
struct N__FUN_00174890 { struct N__FUN_00174890 *next; int pad[3]; };
struct N__FUN_00174928 { struct N__FUN_00174928 *next; struct N__FUN_00174928 *prev; };
struct Node__FUN_00174ae0 { struct Node__FUN_00174ae0 *next; struct Node__FUN_00174ae0 **prev; struct Node__FUN_00174ae0 *sub; int xC; };
struct Node__FUN_00174ce0 { struct Node__FUN_00174ce0 *next; struct Node__FUN_00174ce0 *prev; int x8; int xC; };
struct Iter__FUN_00174ce0 { struct Node__FUN_00174ce0 *head; struct Node__FUN_00174ce0 *cur; int x8; int xC; s64 mask; };
struct node__FUN_00174d78 { struct node__FUN_00174d78 *next; struct node__FUN_00174d78 *prev; };
struct Node__FUN_00174dc8 { struct Node__FUN_00174dc8 *next; struct Node__FUN_00174dc8 *prev; int x8; int xC; };
struct Iter__FUN_00174dc8 { struct Node__FUN_00174dc8 *head; struct Node__FUN_00174dc8 *cur; int x8; int xC; s64 mask; };
struct Obj__FUN_00174e70 { int a; };
struct Obj__FUN_00174ef8 { int a; };
struct E__FUN_00177078 { int id; int a; int b; };
struct Obj__FUN_001772f0 { int a; };
struct O__FUN_00179858 { char pad[108]; int f6c; };
struct P__FUN_001798b0 { int a, b; };
struct O__FUN_001798c0 { int a; };
struct E__FUN_001798c0 { char x[28]; };
struct O__FUN_0017a158 { int a; };
struct E__FUN_0017a158 { int a, b, c; };
struct Obj__FUN_0017b238 { int a; };
struct Obj__FUN_0017b2c0 { int a; };
struct Obj__FUN_0017b640 { int f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28; };
struct Node__FUN_0017be58 { char pad[8]; unsigned f8; struct Node__FUN_0017be58 *fC; };
struct N__FUN_0017bee8 { int a; unsigned int size; unsigned int key; struct N__FUN_0017bee8 *next; };
struct L__FUN_0017bee8 { struct N__FUN_0017bee8 *head; };
struct Node__FUN_0017c138 { char pad[12]; struct Node__FUN_0017c138 *fC; struct Node__FUN_0017c138 *f10; };
struct Node__FUN_0017c160 { char pad[12]; struct Node__FUN_0017c160 *fC; struct Node__FUN_0017c160 *f10; };
struct N__FUN_0017c1a0 { int a, b, c; struct N__FUN_0017c1a0 *next; struct N__FUN_0017c1a0 *prev; };
struct O__FUN_0017cb00 { char pad[68]; void *vt; };
struct O__FUN_0017cb98 { int a, b; int f8; unsigned int fc; };
struct O__FUN_0017cbf8 { int f0; void **f4; char pad[20]; int f1c; int f20; };
struct Obj__FUN_0017cc70 { char pad[4]; int *f4; char pad2[20]; int f1C; };
struct Obj__FUN_0017cff0 { char pad[20]; int f14; };
struct O__FUN_0017d2d0 { char pad[68]; void *vt; int f48, f4c, f50, f54; };
struct O__FUN_0017d480 { char pad[36]; int f24; char pad2[32]; int f48, f4c, f50; };
struct Obj__FUN_0017d4e0 { char pad[72]; int f48; int f4C; int f50; };
struct Obj__FUN_0017d510 { int a; };
struct Obj__FUN_0017d5a0 { int a; };
struct Item__FUN_0017d7f0 { char data[48]; };
struct Obj__FUN_0017d7f0 { char pad[98]; unsigned short base; };
struct Obj__FUN_0017d818 { char pad[74]; char b4A; char pad2[25]; char b64; char pad3[3]; int arr[1]; };
struct Ent__FUN_0017eac8 { long a; int b; void *o; };
struct Obj__FUN_0017eac8 { char pad[96]; unsigned short f60; };
struct V__FUN_0017eb08 { float x, y, z; };
struct O__FUN_00180d48 { char p[96]; unsigned short n; };
struct Obj__FUN_001816f0 { int a; };
struct E__FUN_00181778 { short delta; short index; void (*fn)(void *); };
struct Obj__FUN_00181778 { struct E__FUN_00181778 *vt; };
struct S__FUN_00181778 { struct Obj__FUN_00181778 *o; int v; };
struct O__FUN_00181ce8 { char pad[36]; int f24; char pad2[40]; u64 f50; };
struct O__FUN_00181e88 { char pad[36]; int f24; char pad2[40]; u64 f50; };
struct O__FUN_00181ef8 { char pad[36]; int f24; char pad2[40]; u64 f50; };
struct O__FUN_00182110 { char pad[32]; int f20; int f24; char pad2[40]; u64 f50; };
struct N__FUN_00182690 { struct N__FUN_00182690 *next; struct N__FUN_00182690 **pprev; };
struct B__FUN_00182690 { int a, b; struct N__FUN_00182690 *node; };
struct O__FUN_00182690 { char pad[40]; struct B__FUN_00182690 *f28; };
struct S__FUN_001846f0 { int a, b, c; };
struct S__FUN_00186448 { int a, b; };
struct S__FUN_001864b8 { int a, b; };
struct S__FUN_001865c8 { int a, b; };
struct S__FUN_00186638 { int a, b; };
struct V__FUN_001889a0 { float x, y, z; };
struct Obj__FUN_00188c60 { char pad[52]; unsigned f34; };
struct V3__FUN_00188d68 { float x, y, z; };
typedef struct V3__FUN_00188d68 V3__FUN_00188d68;
struct S__FUN_00188e30 { int a, b, c; };
struct O__FUN_00188e30 { char pad[56]; struct S__FUN_00188e30 s; char pad2[12]; u64 f50; };
struct O__FUN_00188ea8 { char pad[4]; short f4; char pad2[74]; u64 f50; };
struct O__FUN_00188f00 { char pad[8]; float f8; char pad2[68]; u64 f50; };
struct O__FUN_00188f60 { char pad[68]; unsigned short f44; char pad2[10]; u64 f50; };
struct Obj__FUN_00188fc8 { char pad[80]; long f50; };
struct Obj__FUN_00189290 { char pad[20]; float f14; };
struct E__FUN_00189e88 { char pad[56]; };
struct Obj__FUN_0018a868 { int a; };
struct Obj__FUN_0018a970 { int a; };
struct Slot__FUN_0018ad50 { char buf[4144]; int id; int state; };
typedef struct Slot__FUN_0018ad50 Slot__FUN_0018ad50;
struct Slot__FUN_0018ad88 { char buf[4144]; int id; int state; };
typedef struct Slot__FUN_0018ad88 Slot__FUN_0018ad88;
struct Xf__FUN_0018adc8 { int w[12]; };
typedef struct Xf__FUN_0018adc8 Xf__FUN_0018adc8;
struct O__FUN_0018b700 { int pad; int a; int b; };
struct O__FUN_0018b780 { int pad; int a; int b; };
struct H__FUN_0018df00 { char buf[1024]; short id; short pad; unsigned char b[12]; };
typedef struct H__FUN_0018df00 H__FUN_0018df00;
struct S__FUN_0018eaf8 { char pad[1024]; short id; };
struct O__FUN_0018eaf8 { char pad[1824]; struct S__FUN_0018eaf8 *a; struct S__FUN_0018eaf8 *b; int pad1; char used; };
struct K__FUN_00191238 { int a, b, c, d; unsigned char e; };
struct V__FUN_00191f90 { int x, y, z; };
struct E__FUN_00191f90 { char b[28]; };
struct O__FUN_00191f90 { struct E__FUN_00191f90 e[64]; struct V__FUN_00191f90 a; struct V__FUN_00191f90 b; };
struct V__FUN_00192460 { float x, y; };
struct V__FUN_001926a8 { float x, y; };
struct Rec__FUN_001929a8 { char pad[16]; int x10; int x14; char pad1[4]; short x1c; char x1e; char pad2; int x20; int x24; int x28; int x2c; char pad3[4]; int x34; };
struct N__FUN_00192f40 { char pad[28]; struct N__FUN_00192f40 *next; };
struct L__FUN_00192f40 { char pad[36]; struct N__FUN_00192f40 *free; struct N__FUN_00192f40 *used; };
struct N__FUN_00193498 { char pad[16]; int key; char pad1[8]; struct N__FUN_00193498 *next; };
struct N__FUN_001936b8 { int v; struct N__FUN_001936b8 *next; };
struct O__FUN_001936b8 { char pad[52]; struct N__FUN_001936b8 *head; };
struct N__FUN_00193738 { int v; struct N__FUN_00193738 *next; };
struct O__FUN_00193738 { char pad[52]; struct N__FUN_00193738 *head; };
struct O__FUN_001937d8 { char b0; char pad[3]; int sub; void *p; int c; int n; int d; int e; };
struct E__FUN_00193830 { float a; float b; int c; };
struct O__FUN_00193830 { char pad[8]; void *p; int c; int n; int d; int e; struct E__FUN_00193830 v[1]; };
struct O__FUN_001938a0 { char b0; char pad[3]; int sub; void *p; int c; int n; int d; int e; };
struct O__FUN_00193ab0 { char b0; char pad[3]; int sub; void *p; };
struct O__FUN_001947d8 { char *vt; };
struct E__FUN_00196140 { char b[24]; };
struct O__FUN_001961a0 { char pad[240]; int f0; int f4; int f8; };
struct E__FUN_001961b0 { int a[6]; };
struct O__FUN_001961b0 { char pad[240]; int f0; int f4; int f8; };
struct O__FUN_00196698 { char pad[132]; float t; char *vt; };
struct O__FUN_001967e0 { char pad[132]; float t; };
struct O__FUN_00196830 { int a; int b; int c; void *vt; };
struct O__FUN_00196850 { char pad[12]; void *vt; };
struct O__FUN_00196880 { float a; int b; int c; };
struct O__FUN_001968b0 { float a; float b; int c; };
struct O__FUN_00196908 { float a; float b; int c; };
struct Obj__FUN_00196958 { int a; };
struct Obj__FUN_00196d28 { int a; };
struct O__FUN_00197400 { char pad[36]; int x24; };
struct O__FUN_001975d8 { char pad[36]; int x24; char pad1[40]; float x50; float x54; int x58; };
struct O__FUN_001977e8 { char pad[36]; int x24; char pad1[76]; int x74; int x78; int x7c; };
struct V__FUN_00197800 { float x, y, z; };
struct S__FUN_00197800 { char pad[36]; struct V__FUN_00197800 v; };
struct O__FUN_00197800 { int a; int b; float f; };
struct Obj__FUN_00199f38 { int a; };
struct O__FUN_0019a3e0 { int a; int b; int c; int pad; char sub[1]; };
struct O__FUN_0019be08 { char pad[14]; char f; char g; };
struct O__FUN_0019be18 { char pad[14]; char f; char g; };
struct Obj__FUN_0019bee0 { int a; };
struct Obj__FUN_0019c650 { int a; };
struct O__FUN_0019cdf8 { void *vt; };
struct Obj__FUN_0019ce30 { void *vt; };
struct O__FUN_0019d000 { int x0; int x4; void *vt; };
struct S__FUN_0019d028 { int a; int b; };
struct O__FUN_0019d028 { int x0; int x4; char *vt; };
struct O__FUN_0019d070 { int x0; int x4; void *vt; };
struct O__FUN_0019d090 { char pad[8]; void *vt; };
struct E__FUN_0019d620 { char name[32]; int v; };
struct Obj__FUN_0019d728 { int a; };
struct Tbl__FUN_0019db60 { unsigned keys[32]; char ent[8320]; unsigned count; };
typedef struct Tbl__FUN_0019db60 Tbl__FUN_0019db60;
struct Obj__FUN_0019dd08 { int a; };
struct O__FUN_0019dd90 { int x0; int x4; void *vt; };
struct O__FUN_0019ddb0 { char pad[8]; void *vt; };
struct O__FUN_0019dde0 { int x; int h; };
struct O__FUN_0019deb0 { int x0; void *x4; };
struct O__FUN_0019dee8 { int x; int h; };
struct O__FUN_0019e000 { int x0; void *x4; };
struct O__FUN_0019e0d0 { int x; int h; };
struct Obj__FUN_0019e1c8 { int a; };
struct Obj__FUN_0019e3d8 { char s0[256]; char s1[256]; char s2[256]; int f300; int f304; char sub[88]; int f360; int f364; int f368; int f36c; int f370; int f374; char *f378; };
typedef struct Obj__FUN_0019e3d8 Obj__FUN_0019e3d8;
struct O__FUN_0019e4a0 { char pad[256]; char c100; char pad1[515]; int w304; };
struct V__FUN_0019f6b8 { short d; short i; void (*fn)(void *, int); };
struct O__FUN_0019f6b8 { char p0[12]; int id; char p1[28]; struct V__FUN_0019f6b8 *vt; };
struct V__FUN_0019f710 { short d; short i; void (*fn)(void *); };
struct O__FUN_0019f710 { char p0[16]; int x10; char p1[8]; int t; char p2[12]; struct V__FUN_0019f710 *vt; };
struct V3__FUN_001a0538 { float x, y, z; };
struct V__FUN_001a0538 { short d; short i; struct V3__FUN_001a0538 *(*fn)(void *); };
struct O__FUN_001a0538 { struct V__FUN_001a0538 *vt; };
struct Obj__FUN_001a0c08 { int a; };
struct E__FUN_001a0c90 { short a; short b; int c; };
struct O__FUN_001a42e8 { char pad[16]; int x10; };
struct V3__FUN_001a5a38 { float x, y, z; };
struct Obj__FUN_001a5e10 { int a; };
struct Obj__FUN_001a72e0 { int a; };
struct P__FUN_001a74c8 { int a, b; };
struct Out__FUN_001a74d8 { int a; int b; };
struct O__FUN_001a7560 { int a; int b; };
struct O__FUN_001a7930 { int a; int b; };
struct E__FUN_001a8458 { char s[128]; short n; };
struct O__FUN_001a8458 { char p[3860]; struct E__FUN_001a8458 e[4]; };
struct O__FUN_001aa260 { char p0[44]; char *a; char p1[56]; char *b; char p2[56]; char *c; };
struct O__FUN_001aa2e0 { char *vt; };
struct Obj__FUN_001aa2f8 { void *vt; };
struct Obj__FUN_001aa328 { int a; };
struct G__FUN_001abf10 { unsigned char a, b, c, d; int e, f, g; };
struct Obj__FUN_001ad5d8 { int a; };
struct Obj__FUN_001ae7c8 { int a; };
struct Obj__FUN_001aead8 { int a; };
struct Obj__FUN_001b3338 { int a; };
struct E__FUN_001b33e8 { char p[8]; unsigned short n; short q; };
struct E__FUN_001b34b0 { int a, b; };
struct N__FUN_001b3560 { int a; struct N__FUN_001b3560 *next; };
struct O__FUN_001b3560 { char pad[20]; int p; };
struct Vec__FUN_001b3a70 { int a, b, c; };
struct O__FUN_001b3a70 { char *vt; char pad[84]; int x58; };
struct O__FUN_001b42e8 { char pad[92]; int x; };
struct Obj__FUN_001b4330 { int a; };
struct E__FUN_001b4ae0 { int a, b; };
struct O__FUN_001b4ae0 { char pad[88]; int lo, hi; int pad2; struct E__FUN_001b4ae0 *tab; };
struct A__FUN_001bde78 { int x; int y; char c; char d; };
struct B__FUN_001bde78 { int x; int y; int z; };
struct O__FUN_001bde78 { char p0[8]; struct A__FUN_001bde78 a; char p1[36]; struct B__FUN_001bde78 b; };
struct O__FUN_001bdef8 { int a; int b; int c; };
struct O__FUN_001be368 { char p[1448]; int f; };
struct E__FUN_001bf748 { char p[1452]; };
struct Obj__FUN_001c03d8 { int a; };
struct R__FUN_001c0478 { int w; char pad[20]; };
struct O__FUN_001c72f8 { char pad[1016]; int x; };
struct Vec__FUN_001c8b68 { int a, b, c; };
struct V2__FUN_001c8b68 { short delta; short idx; unsigned long (*fn)(void *); };
struct Sub__FUN_001c8b68 { struct V2__FUN_001c8b68 *vt; };
struct O__FUN_001c8b68 { int vt; char pad[84]; struct Sub__FUN_001c8b68 sub; char pad2[780]; int x368; };
struct O__FUN_001c9380 { char pad[1184]; void *x; };
struct M__FUN_001c9380 { int w[12]; };
struct O__FUN_001ca4e8 { char p[1944]; int v; };
struct O__FUN_001ca4f0 { char p[1936]; int v; };
struct O__FUN_001ca4f8 { char p[1936]; int a; int b; int c; };
struct O__FUN_001ca520 { char pad0[168]; int sub[2]; int a; char pad1[28]; int b; char pad2[28]; int c; char pad3[28]; int d; char pad4[332]; char *src; char pad5[376]; int alt; };
struct O__FUN_001ca648 { char pad0[168]; int sub[2]; int a; char pad1[28]; int b; char pad2[28]; int c; char pad3[28]; int d; char pad4[332]; char *src; char pad5[376]; int alt; };
struct O__FUN_001ca6b8 { char pad0[168]; int sub[2]; int a; char pad1[28]; int b; char pad2[28]; int c; char pad3[28]; int d; char pad4[332]; char *src; char pad5[376]; int alt; };
struct E__FUN_001cd0f0 { char p[184]; };
typedef struct { char pad[872]; int index; char pad2[155]; unsigned char flags; } Obj__FUN_001cd760;
typedef struct { char pad[872]; int index; char pad2[155]; unsigned char flags; } Obj__FUN_001cd7e0;
struct V__FUN_001cdf00 { char p[436]; int f1b4; };
struct O__FUN_001cdf00 { struct V__FUN_001cdf00 *v; char p[12]; int f10; };
typedef struct { char pad[172]; char state; } Inner__FUN_001d1d10;
typedef struct { Inner__FUN_001d1d10 *p; } Obj__FUN_001d1d10;
struct Obj__FUN_001d22e8 { int a; };
typedef struct { char pad[12]; char *vt; int x10; int x14; int x18; int x1C; int x20; } Obj__FUN_001d2370;
struct O__FUN_001d2718 { char p[28]; int v; };
struct O__FUN_001d2720 { char p[28]; int v; };
typedef struct { char pad[540]; short x21C; char pad2[330]; int index; } Inner__FUN_001d2728;
typedef struct { Inner__FUN_001d2728 *p; } Obj__FUN_001d2728;
struct Obj__FUN_001d2bd0 { char pad[20]; int f14; };
struct Obj__FUN_001d2c90 { int a; };
struct O__FUN_001d3128 { int *p; };
struct Obj__FUN_001d32c0 { int a; };
struct O__FUN_001d3348 { char p[12]; char *vt; int a; char q[8]; int b; };
struct Obj__FUN_001d3e18 { int a; };
struct Obj__FUN_001d5038 { int a; };
struct Obj__FUN_001d5328 { int a; };
typedef struct { char *p; int x4; int x8; } Obj__FUN_001d54b0;
struct Obj__FUN_001d5530 { int a; };
struct Obj__FUN_001d5838 { int a; };
struct O__FUN_001d6578 { char p[20]; unsigned char b; };
struct Obj__FUN_001d65b8 { int a; };
typedef struct { int x0, x4, x8; char *vt; int x10, x14, x18, x1C, x20, x24, x28, x2C; } Obj__FUN_001d6640;
struct P__FUN_001d6b00 { char p[436]; int f; };
struct O__FUN_001d6b00 { struct P__FUN_001d6b00 *p; };
struct Obj__FUN_001d8760 { int a; };
struct O__FUN_001d87e8 { char p[36]; float a; float b; int c; };
struct Obj__FUN_001d9228 { int a; };
typedef struct { char pad[1836]; int items[22]; int cur; char pad2[4]; int x78C; } Inner__FUN_001d95e0;
typedef struct { Inner__FUN_001d95e0 *p; int x4; int x8; } Obj__FUN_001d95e0;
struct Obj__FUN_001d9970 { int a; };
struct O__FUN_001d99f8 { char p[12]; char *vt; };
struct Obj__FUN_001da0d0 { int a; };
struct O__FUN_001da160 { int *p; };
struct Obj__FUN_001dc5b0 { int a; };
struct O__FUN_001dc640 { int *p; };
struct Obj__FUN_001dda48 { int a; };
struct O__FUN_001ddb58 { int *p; };
struct Obj__FUN_001ddba0 { int a; };
typedef struct { char pad[872]; int index; } Inner__FUN_001defb8;
struct Obj__FUN_001df000 { int a; };
struct P__FUN_001df700 { char p[12]; int a; int b; int c; int d; int e; };
struct O__FUN_001df700 { char p[324]; struct P__FUN_001df700 *q; };
struct O__FUN_001e0228 { char p[352]; int n; };
struct O__FUN_001e12e8 { char p[332]; int f; };
struct O__FUN_001e1390 { char p[328]; int f; };
struct O__FUN_001e3638 { char p[384]; int v; };
struct O__FUN_001e3648 { char p[384]; int v; };
struct Obj__FUN_001e41c8 { int a; };
typedef union { int w; unsigned short h; } U__FUN_001e45b0;
typedef struct { char pad[36]; U__FUN_001e45b0 u; } O__FUN_001e45b0;
typedef union { int w; unsigned short h; } U__FUN_001e4628;
typedef struct { char pad[36]; U__FUN_001e4628 u; } O__FUN_001e4628;
struct Obj__FUN_001e4880 { int a; };
struct Obj__FUN_001e4908 { int a; };
struct Obj__FUN_001e4990 { int a; };
struct Obj__FUN_001e4a18 { int a; };
struct Obj__FUN_001e4aa0 { int a; };
struct O__FUN_001e4b60 { char *p; };
struct Obj__FUN_001e4c48 { int a; };
struct Obj__FUN_001e4cd0 { int a; };
struct Obj__FUN_001e5d70 { int a; };
struct O__FUN_001e5df8 { char c0; char p[67]; int f44; char q[12]; char *vt; };
struct O__FUN_001e5e20 { char p[84]; char *vt; };
struct Obj__FUN_001e60c0 { int a; };
typedef struct { int x0, x4; char *volatile vt; int pad[4]; int x1C; } Obj__FUN_001e6860;
typedef struct { char pad[24]; char x18; int x1C; } Obj__FUN_001e68d8;
struct O__FUN_001e6930 { char p[16]; int f10; };
struct VEnt__FUN_001e6c68 { short delta; short index; int (*fn)(); };
struct B__FUN_001e6c68 { char p[48]; struct VEnt__FUN_001e6c68 *vt; };
struct M__FUN_001e6c68 { char p[2096]; struct B__FUN_001e6c68 *f830; };
struct O__FUN_001e6c68 { char p[60]; struct M__FUN_001e6c68 *f3C; };
struct B__FUN_001ec868 { char p[8]; float f8; };
struct O__FUN_001ec8a8 { char p[908]; float f38C; };
struct O__FUN_001ec8c8 { char p[904]; float f388; };
struct O__FUN_001ec8d0 { char p[908]; float f38C; };
typedef struct { int x0, x4; char *vt; int xC; float x10f; } Obj__FUN_001f2970;
typedef struct { int x0, x4; char *vt; int xC; int x10; float x14; int x18; } Obj__FUN_001f32a0;
struct O__FUN_001f5e78 { char p[20]; char *vt; };
typedef struct { char pad[16]; float x10; } Obj__FUN_001f6260;
typedef struct { int x0; unsigned int x4; char pad[24]; float x20; } Obj__FUN_001f62b0;
struct O__FUN_001f6300 { char p[24]; int f18; };
typedef struct { char pad[864]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj__FUN_001fad90;
typedef struct { char pad[864]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj__FUN_001fce68;
typedef struct { char pad[864]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj__FUN_001ff680;
typedef struct { char pad[864]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj__FUN_001ffa80;
typedef struct { char pad[864]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj__FUN_00203340;
struct Obj__FUN_002034a0 { int a; };
typedef struct { char pad[864]; int x360, x364, x368, x36C, x370, x374; char *vt; } Obj__FUN_00203528;
typedef struct { int a, b, c; } V3__FUN_00203860;
typedef struct { char pad[48]; int mode; } Obj__FUN_00203860;
struct Obj__FUN_002055c8 { int a; };
struct O__FUN_002063c0 { int x; };
struct Obj__FUN_0020d930 { int a; };
struct Obj__FUN_0020e618 { int a; };
struct Obj__FUN_002128a0 { int a; };
struct Obj__FUN_00216e90 { int a; };
struct Obj__FUN_00217a78 { int a; };
struct O__FUN_0021c5a0 { char p[28]; int f1C; };
struct Obj__FUN_0021d1d8 { int a; };
struct Obj__FUN_0021d870 { int a; };
struct Obj__FUN_0021e308 { int a; };
struct Obj__FUN_0021e6b8 { int a; };
struct Obj__FUN_00226718 { int a; };
struct Obj__FUN_00228c68 { int a; };
struct Obj__FUN_0022a340 { int a; };
struct Obj__FUN_00230000 { int a; };
struct Obj__FUN_00234a98 { int a; };
struct O__FUN_00234e78 { char p[60]; int f3C; };
struct Obj__FUN_00235858 { int a; };
struct O__FUN_00235c40 { char p[60]; int f3C; };
struct Obj__FUN_00236678 { int a; };
struct O__FUN_002369f8 { char p[60]; int f3C; };
struct Obj__FUN_002374d8 { int a; };
struct O__FUN_002388d0 { char p[396]; unsigned short h; };
struct Obj__FUN_002389b8 { int a; };
struct O__FUN_00238da8 { char p[60]; int f3C; };
struct Obj__FUN_00239890 { int a; };
struct V__FUN_0023d118 { char p[16]; short d; short i; void (*fn)(void *); };
struct O__FUN_0023d118 { char p[44]; struct V__FUN_0023d118 *v; };
struct O__FUN_0023db68 { char p[48]; int f30; };
struct O__FUN_0023ef30 { char p[988]; int f3DC; };
struct Obj__FUN_00242960 { int a; };
struct Obj__FUN_002434d8 { int a; };
struct Obj__FUN_00244038 { int a; };
struct Obj__FUN_00244d20 { int a; };
struct Obj__FUN_00245bb8 { int a; };
struct Obj__FUN_002467b8 { int a; };
typedef struct { int a, b, c; } V3__FUN_00252090;
typedef struct { char pad[48]; int mode; } Obj__FUN_00252090;
struct O__FUN_002537d8 { char p[144]; int f90; char q[8]; float f9C; int fA0; };
struct O__FUN_002539c0 { char p[164]; short h; };
struct Obj__FUN_00253d18 { int a; };
struct H__FUN_0025a200 { char p[12]; char *w; };
typedef struct H__FUN_0025a200 H__FUN_0025a200;
struct Q__FUN_0025a298 { char p[12]; int fC; };
struct Obj__FUN_0025a2b8 { int a; };
struct A__FUN_00260090 { int p; int f4; };
struct A__FUN_00260640 { int p; int f4; };
struct A__FUN_00263768 { int p; int f4; };
struct A__FUN_00263820 { int p; int f4; };
struct A__FUN_002638c0 { int p; int f4; };
struct Obj__FUN_00265f50 { int a; };
struct Obj__FUN_00266028 { void *vt; };
typedef struct { unsigned int pad; float valor; } FUN_002660c8_obj__FUN_002660c8;
struct V__FUN_00266148 { int a; int b; int c; };
struct O__FUN_00266148 { int p; struct V__FUN_00266148 v; };
struct Obj__FUN_002661d0 { void *vt; };
struct S__FUN_00266930 { char p[8]; char *f8; };
struct O__FUN_00266a60 { char p[8]; int f8; };
struct Obj__FUN_00268f18 { int a; };
struct O__FUN_00268fa8 { int a; int b; int c; };
struct T__FUN_00268fc0 { int a; int b; int c; };
struct O__FUN_00268fc0 { struct T__FUN_00268fc0 t0; struct T__FUN_00268fc0 t1; struct T__FUN_00268fc0 t2; };
struct Obj__FUN_0026a800 { int a; };
struct Obj__FUN_0026f888 { int a; };
struct T__FUN_00271660 { int a; int b; int c; };
struct O__FUN_00271660 { char p[492]; struct T__FUN_00271660 t0; struct T__FUN_00271660 t1; };
struct Obj__FUN_00272550 { int a; };
struct Obj__FUN_00273958 { int a; };
struct Obj__FUN_00273a30 { void *vt; };
struct T__FUN_00275660 { int a; int b; int c; };
struct O__FUN_00275660 { int p; struct T__FUN_00275660 t; };
struct O__FUN_00276a90 { char p[513]; char c; };
struct O__FUN_00278300 { char *vt; };
struct Obj__FUN_00278338 { void *vt; };
struct O__FUN_002783b0 { char *vt; };
struct Obj__FUN_002783e8 { void *vt; };
struct Obj__FUN_002784a0 { void *vt; };
struct Obj__FUN_002784d8 { void *vt; };
struct Obj__FUN_00278558 { void *vt; };
struct Obj__FUN_00278590 { void *vt; };
struct Obj__FUN_00278620 { void *vt; };
struct Obj__FUN_00278658 { void *vt; };
struct Obj__FUN_00278700 { void *vt; };
struct Obj__FUN_00278738 { void *vt; };
struct Obj__FUN_00278848 { void *vt; };
struct Obj__FUN_00278880 { void *vt; };
struct Obj__FUN_00278948 { void *vt; };
struct Obj__FUN_00278980 { void *vt; };
struct Obj__FUN_00278a38 { void *vt; };
struct Obj__FUN_00278a70 { void *vt; };
struct Obj__FUN_00278b00 { void *vt; };
struct Obj__FUN_00278b38 { void *vt; };
struct Obj__FUN_00278c08 { void *vt; };
struct Obj__FUN_00278c40 { void *vt; };
struct Obj__FUN_00278cc8 { void *vt; };
struct Obj__FUN_00278d00 { void *vt; };
struct Obj__FUN_00278dd8 { void *vt; };
struct Obj__FUN_00278e10 { void *vt; };
struct Obj__FUN_00278ed0 { void *vt; };
struct Obj__FUN_00278f08 { void *vt; };
struct Obj__FUN_00278fa0 { void *vt; };
struct Obj__FUN_0027a3b0 { int a; };
struct B__FUN_0027d468 { char pad[8]; float f8; };
struct A__FUN_0027d468 { char pad[4]; struct B__FUN_0027d468 *b; };
struct Obj__FUN_0027d468 { char pad[88]; struct A__FUN_0027d468 *a; };
struct Obj__FUN_0027ddb0 { int a; };
struct Obj__FUN_0027e140 { char pad[16]; void *vt; };
struct In__FUN_0027e190 { char pad[8]; float f8; };
struct Obj__FUN_0027e190 { char pad[4]; struct In__FUN_0027e190 *in; };
struct Obj__FUN_0027e1d0 { char pad[12]; float f; void *vt; };
struct In__FUN_0027e8e8 { char pad[8]; float f8; };
struct Obj__FUN_0027e8e8 { char pad[4]; struct In__FUN_0027e8e8 *in; };
struct Obj__FUN_0027f120 { char pad[16]; void *vt; };
struct In__FUN_0027f860 { char pad[8]; float f8; };
struct Obj__FUN_0027f860 { char pad[4]; struct In__FUN_0027f860 *in; };
struct In__FUN_00280e68 { char pad[8]; float f8; };
struct Obj__FUN_00280e68 { char pad[4]; struct In__FUN_00280e68 *in; };
struct Obj__FUN_00280f38 { char pad[16]; void *vt; };
struct Obj__FUN_00281a70 { char pad[16]; void *vt; };
struct In__FUN_00281e58 { char pad[8]; float f8; };
struct Obj__FUN_00281e58 { char pad[4]; struct In__FUN_00281e58 *in; };
struct In__FUN_00282ff0 { char pad[8]; float f8; };
struct Obj__FUN_00282ff0 { char pad[4]; struct In__FUN_00282ff0 *in; };
struct Obj__FUN_00283030 { char pad[16]; void *vt; };
struct In__FUN_002836a0 { char pad[8]; float f8; };
struct Obj__FUN_002836a0 { char pad[4]; struct In__FUN_002836a0 *in; };
struct Obj__FUN_002836e0 { char pad[16]; void *vt; int x14; };
struct In__FUN_00283ee0 { char pad[8]; float f8; };
struct Obj__FUN_00283ee0 { char pad[4]; struct In__FUN_00283ee0 *in; };
struct In__FUN_00285900 { char pad[8]; float f8; };
struct Obj__FUN_00285900 { char pad[4]; struct In__FUN_00285900 *in; };
struct Obj__FUN_00285940 { char pad[16]; void *vt; };
struct In__FUN_00285be8 { char pad[8]; float f8; };
struct Obj__FUN_00285be8 { char pad[4]; struct In__FUN_00285be8 *in; };
struct Obj__FUN_00287588 { char pad[16]; void *vt; };
struct Obj__FUN_002885e0 { char pad[16]; void *vt; };
struct In__FUN_00288b78 { char pad[8]; float f8; };
struct Obj__FUN_00288b78 { char pad[4]; struct In__FUN_00288b78 *in; };
struct Obj__FUN_00288bb8 { char pad[16]; void *vt; };
struct In__FUN_00289150 { char pad[8]; float f8; };
struct Obj__FUN_00289150 { char pad[4]; struct In__FUN_00289150 *in; };
struct Obj__FUN_00289190 { char pad[16]; void *vt; };
struct Obj__FUN_002894b0 { char pad[16]; void *vt; };
struct In__FUN_0028a0e0 { char pad[8]; float f8; };
struct Obj__FUN_0028a0e0 { char pad[4]; struct In__FUN_0028a0e0 *in; };
struct Obj__FUN_0028a120 { char pad[16]; void *vt; };
struct In__FUN_0028a8e0 { char pad[8]; float f8; };
struct Obj__FUN_0028a8e0 { char pad[4]; struct In__FUN_0028a8e0 *in; };
struct Obj__FUN_0028a920 { char pad[16]; void *vt; };
struct In__FUN_0028b140 { char pad[8]; float f8; };
struct Obj__FUN_0028b140 { char pad[4]; struct In__FUN_0028b140 *in; };
struct In__FUN_0028d5d8 { char pad[8]; float f8; };
struct Obj__FUN_0028d5d8 { char pad[4]; struct In__FUN_0028d5d8 *in; };
struct In__FUN_00292548 { char pad[8]; float f8; };
struct Obj__FUN_00292548 { char pad[4]; struct In__FUN_00292548 *in; };
struct In__FUN_00294640 { char pad[8]; float f8; };
struct Obj__FUN_00294640 { char pad[4]; struct In__FUN_00294640 *in; };
struct Obj__FUN_00294680 { int w[59]; };
struct Obj__FUN_00296c18 { char pad[786]; short s312; };
struct M__FUN_00296c28 { char pad[1324]; int x52c; };
struct Obj__FUN_00296c28 { char pad[780]; struct M__FUN_00296c28 *m; };
struct Obj__FUN_0029d0b0 { char pad[384]; short s180; };
struct Obj__FUN_0029d100 { char pad[386]; unsigned char b182; };
struct Obj__FUN_0029eac8 { char pad[580]; char b244; };
struct Arg__FUN_002a16d8 { char pad[4]; int x4; };
struct Arg__FUN_002a1710 { char pad[4]; int x4; };
struct Arg__FUN_002a1738 { char pad[4]; int x4; };
struct Arg__FUN_002a1760 { int pad; int value; };
struct Arg__FUN_002a1780 { char pad[4]; int value; };
struct Arg__FUN_002a17a0 { char pad[4]; int value; };
struct Arg__FUN_002a17c0 { char pad[4]; int value; };
struct Arg__FUN_002a17e0 { char pad[4]; int value; };
struct Arg__FUN_002a1808 { char pad[4]; int value; };
struct Arg__FUN_002a1828 { int a0; int a4; char a8; };
struct Arg__FUN_002a1850 { char pad[4]; int value; };
struct Arg__FUN_002a1880 { int a0; int a4; int a8; };
struct Arg__FUN_002a18b8 { char pad[4]; int value; };
struct Arg__FUN_002a18d8 { char pad[4]; int x4; int x8; };
struct Arg__FUN_002a1900 { char pad[4]; int value; };
struct Arg__FUN_002a1928 { char pad[4]; int x4; int x8; };
struct VEnt__FUN_002a4608 { short delta; short index; void *(*fn)(); };
struct Obj__FUN_002a4608 { struct VEnt__FUN_002a4608 *vt; };
struct Object__FUN_002a4648 { char pad[320]; long flags; };
struct O__FUN_002a6cd8 { char pad[4]; void *p; };
struct O__FUN_002a7248 { char pad[4]; void *p; };
struct VEnt__FUN_002a7de8 { short delta; short index; void (*fn)(); };
struct P__FUN_002a7de8 { int w0; struct VEnt__FUN_002a7de8 *vt; };
struct O__FUN_002a7de8 { char pad[88]; struct P__FUN_002a7de8 *p; };
struct A__FUN_002ad268 { char pad[280]; int w118; };
struct B__FUN_002ad268 { char pad[16]; int w10; };
struct O__FUN_002b4330 { char pad[92]; int w5c; };
struct Obj__FUN_002b6420 { void *vt; };
struct O__FUN_002b6a98 { char pad[8]; int w8; int wc; int w10; int w14; char pad2[112]; char b88; };
struct Obj__FUN_002b6c10 { void *vt; };
struct V__FUN_002b7a50 { int a; int b; int c; };
struct O__FUN_002b7a50 { int p; struct V__FUN_002b7a50 v; };
struct O__FUN_002b7b08 { char pad[16]; float f; };
struct VEnt__FUN_002b7cd0 { short delta; short index; void (*fn)(); };
struct O__FUN_002b7cd0 { struct VEnt__FUN_002b7cd0 *vt; char pad[8]; int wc; };
struct O__FUN_002b7d10 { char pad[16]; char f; };
struct O__FUN_002b8208 { char pad[12]; int f; };
struct O__FUN_002b8210 { char p[8]; int f8; };
struct O__FUN_002ba000 { char pad[276]; short f; };
struct Obj__FUN_002ba0a8 { void *vt; };
struct S__FUN_002ba138 { char pad[4]; unsigned short s4, s6, s8, sa; };
struct S__FUN_002ba148 { char pad[4]; unsigned short s4, s6, s8, sa; };
struct S__FUN_002ba180 { char pad[4]; unsigned short s4, s6, s8, sa; };
struct S__FUN_002ba268 { char pad[24]; unsigned char b18, b19, b1a, b1b, b1c; };
struct P__FUN_002ba7a0 { char pad[12]; int wc; };
struct O__FUN_002ba7a0 { char pad[4]; struct P__FUN_002ba7a0 *p; char pad2[12]; int w14; };
struct O__FUN_002ba7d8 { char pad[20]; int w14; char b18; };
struct T__FUN_002bb130 { int a; int b; int c; };
struct O__FUN_002bb130 { int p; struct T__FUN_002bb130 t; };
struct Obj__FUN_002bcdb8 { char pad[52]; int x; };
struct Obj__FUN_002bcf58 { void *vt; };
struct Obj__FUN_002bf3d8 { void *vt; };
struct Key__FUN_002bf438 { int x0; int a; int b; int c; int h; };
struct S__FUN_002bf440 { char pad0[8]; long a; int b; };
struct Obj_FUN_002bf480__FUN_002bf480 { char pad[20]; int field; };
struct Obj__FUN_002bf488 { char pad[20]; int f14; };
struct S__FUN_002bf490 { char pad0[8]; long f; };
struct S__FUN_002bf498 { char pad0[8]; long a; char pad1[8]; int b; };
struct S__FUN_002bf4b0 { char pad0[8]; long a; int b; char pad1[4]; int c; };
struct O__FUN_002bf4e8 { char p[28]; int v; };
struct O__FUN_002bf4f0 { char p[28]; int v; };
struct Obj_FUN_002bf508__FUN_002bf508 { char pad[36]; unsigned char field; };
struct S__FUN_002bf510 { char pad0[36]; char f; };
struct S__FUN_002bf518 { char pad0[40]; float f; };
struct S__FUN_002bf520 { char pad0[40]; float f; };
struct S__FUN_002bf530 { char pad0[44]; float f; };
struct Obj__FUN_002c0f08 { int a; };
struct Obj__FUN_002c22f0 { int a; };
struct Obj__FUN_002c3470 { int a; };
struct Obj__FUN_002c41c8 { int a; };
struct S__FUN_002c42d8 { char *vt; };
struct S__FUN_002c5898 { char pad0[1200]; int a; char pad1[4]; int b; };
struct S__FUN_002c58a8 { char pad0[1204]; int a; char pad1[4]; int b; };
struct S__FUN_002cdbd0 { char pad0[1292]; int a; int b; char pad1[4]; int c; };
struct S__FUN_002d1c68 { char pad0[1284]; int a; int b; char pad1[8]; int c; char pad2[208]; int d; };
struct C__FUN_002d8ca8 { char pad0[356]; float f164; char pad1[8]; int f170; };
struct S__FUN_002d8ca8 { char pad0[396]; int a; int b; char pad1[4]; struct C__FUN_002d8ca8 *c; };
struct S__FUN_002da458 { char pad0[1160]; int a; char pad1[4]; int b; char pad2[28]; int c; };
struct S__FUN_002da6a0 { char pad0[1160]; int a; char pad1[4]; int b; };
struct S__FUN_002da700 { char pad0[1160]; int a; char pad1[4]; int b; };
struct S__FUN_002dada0 { char pad0[1168]; int a; };
struct S__FUN_002dae20 { char pad0[1168]; int a; };
struct S__FUN_002dd2d8 { char pad0[1160]; int a; char pad1[4]; int b; };
struct S__FUN_002e29e0 { char pad0[1160]; int a; char pad1[4]; int b; };
struct S__FUN_002e2d68 { char pad0[1164]; int a; };
struct S__FUN_002e3008 { char pad0[1160]; int a; char pad1[4]; int b; };
struct S__FUN_002e4aa8 { char pad0[1160]; int a; char pad1[4]; int b; };
struct S__FUN_002e7ba0 { char pad0[1172]; int a; char pad1[76]; int b; };
struct S__FUN_002e7dc8 { char pad0[1196]; int a; int b; char pad1[8]; int c; };
struct S__FUN_002e8880 { char pad0[1204]; int a; };
struct S__FUN_002e8910 { char pad0[1204]; int a; };
struct S__FUN_002eb8c0 { char pad0[1164]; int a; int b; };
struct S__FUN_002f19f8 { char pad0[1164]; int a; int b; char pad1[40]; int c; };
struct S__FUN_002f1b40 { char pad0[1164]; int a; int b; char pad1[44]; int c; };
struct S__FUN_002f25e8 { char pad0[1164]; int a; int b; };
struct S__FUN_002f3a10 { char pad0[1160]; int a; char pad1[4]; int b; };
struct S__FUN_002f3ae8 { char pad0[1164]; int a; char pad1[4]; int b; char pad2[20]; int c; int d; };
struct S__FUN_002f42a0 { char pad0[1220]; int a; };
struct S__FUN_002f94b0 { char pad0[180]; int a; };
struct T__FUN_002f94b0 { char pad[44]; int f; };
struct S__FUN_002fb410 { char pad0[1280]; int a; };
struct S__FUN_002fb450 { char pad0[89]; char c; char pad1[1190]; int a; };
struct Obj__FUN_002fb578 { int a; };
struct Obj__FUN_002fb6c0 { int a; };
struct Obj__FUN_002fb930 { int a; };
struct S__FUN_002fcb20 { char pad0[72]; int a; };
struct S__FUN_002fcb30 { char pad0[8]; char c; };
struct Obj__FUN_002fcb60 { int a; };
struct O__FUN_002fccc8 { char p[24]; int f18; };
struct S__FUN_002fdb38 { char pad0[12]; int a; };
struct C__FUN_002fe008 { char pad[88]; char f; };
struct S__FUN_002fe008 { struct C__FUN_002fe008 *c; int pad; int a; };
struct S__FUN_002fe1a8 { char pad0[12]; int a; };
struct Obj__FUN_002fe1b8 { int a; };
struct Node__FUN_002fe240 { struct Node__FUN_002fe240 *next; };
struct S__FUN_00300fc8 { char pad0[232]; int a; int b; int c; char pad1[12]; int d; };
struct S__FUN_00301d28 { char pad0[108]; int a; };
struct S__FUN_00303248 { char pad0[28]; int a; };
struct Obj__FUN_003042c0 { int a; };
struct Obj__FUN_00305ca8 { int a; };
struct Obj__FUN_00308730 { int a; };
struct S__FUN_003087c8 { char pad[8]; int a; };
struct Obj__FUN_00309308 { int a; };
struct Obj__FUN_00309618 { int a; };
struct Obj__FUN_00309cd0 { int a; };
struct S__FUN_0030b9c0 { char pad0[732]; int a; };
struct S__FUN_0030b9d0 { char pad0[732]; int a; };
struct S__FUN_0030b9d8 { char pad0[89]; char c; char pad1[640]; int a; };
struct Obj__FUN_0030b9f0 { int a; };
struct S__FUN_0030c530 { char pad0[368]; int a; };
struct Obj__FUN_0030e4f0 { int a; };
struct Obj__FUN_0030e688 { int a; };
struct Obj__FUN_0030e728 { int a; };
struct Obj__FUN_0030ea18 { int a; };
struct S__FUN_0030eaa0 { char pad0[12]; int a; char pad1[16]; int b; };
struct S__FUN_0030eae0 { char pad0[8]; int a; };
struct S__FUN_0030f330 { char pad0[12]; int a; };
struct Obj__FUN_0030f340 { int a; };
struct Obj__FUN_0030f3f0 { int a; };
struct Obj__FUN_0030f710 { int a; };
struct S__FUN_00313a08 { char pad0[1196]; int a; int b; char pad1[4]; int c; };
struct S__FUN_00313ec0 { char pad0[1176]; int a; };
struct S__FUN_00314448 { char pad0[1196]; int a; int b; char pad1[4]; int c; };
struct S__FUN_00315158 { char pad0[1196]; int a; int b; char pad1[4]; int c; };
struct S__FUN_00315480 { char pad0[1196]; int a; int b; char pad1[4]; int c; };
struct S__FUN_00317c10 { char pad0[300]; float a; int b; int c; };
struct Obj__FUN_00319d40 { int a; };
struct Obj__FUN_0031bf28 { int a; };
struct Obj__FUN_0031c208 { int a; };
struct Obj__FUN_0031c778 { int a; };
struct Obj__FUN_0031e0c0 { int a; };
struct O__FUN_003216f8 { char p[96]; float f60; float f64; int f68; char q[4]; int f70; };
struct O__FUN_00326948 { int a; short b; char p1[2]; int c; int d; int e; int f; long g; short h; short i; char j; char k; int l; int m; };
struct Obj__FUN_00326d50 { int a; };
struct Obj__FUN_00326e38 { char pad[44]; void *vt; };
struct Obj__FUN_00327470 { int a; };
struct Obj__FUN_00327560 { char pad[44]; void *vt; };
struct N__FUN_00327810 { unsigned short key; short pad; int val; struct N__FUN_00327810 *next; };
struct O__FUN_00327810 { char p[64]; struct N__FUN_00327810 *head; };
struct O__FUN_00327928 { char p[80]; long a; long b; int c; int d; int e; };
struct Obj__FUN_00327a40 { int a; };
struct O__FUN_00327ac8 { int a; short b; char p0[2]; long c; int d; int e; char p1[16]; int f; char *g; };
struct O__FUN_00327af8 { char p[24]; float a; float b; float c; float d; int e; };
struct Obj__FUN_00327bc0 { int a; };
struct Obj__FUN_00328198 { int a; };
struct P__FUN_00328220 { int a, b; };
struct Obj__FUN_003284c0 { int a; };
struct Obj__FUN_00328f90 { int a; };
struct Obj__FUN_003295b8 { int a; };
struct Obj__FUN_00329938 { int a; };
struct Obj__FUN_0032a590 { int a; };
struct Obj__FUN_0032edf0 { int a; };
struct Obj__FUN_00330470 { int a; };
struct Obj__FUN_00330cd8 { int a; };
struct Obj__FUN_0033b048 { int a; };
struct O__FUN_0033b0d0 { int a, b, c, d, e, f, g; };
struct F__FUN_0033b488 { float v; };
struct O__FUN_0033b488 { char p[16]; struct F__FUN_0033b488 *f; };
struct R__FUN_0033b488 { char p[12]; float v; char q[12]; int z; };
struct Obj__FUN_0033b4b8 { int a; };
struct Obj__FUN_0033b5b0 { int a; };
struct O__FUN_0033b638 { int a; int b; short c; short d; int e; int f; int g; int h; char p[24]; int i; int j; int k; int l; };
struct Obj__FUN_0033b860 { char pad[44]; void *vt; };
struct B__FUN_0033bf60 { int a; char p[20]; int f18; };
struct O__FUN_0033bf60 { char p[124]; struct B__FUN_0033bf60 *b; };
struct Obj__FUN_0033cfb0 { char pad[44]; void *vt; };
struct O__FUN_0033d008 { char p[48]; void *f30; };
struct A__FUN_0033d030 { char p[16]; float *f; };
struct B__FUN_0033d030 { char p[148]; struct A__FUN_0033d030 *a; };
struct O__FUN_0033d030 { char p[48]; struct B__FUN_0033d030 *b; };
struct R__FUN_0033d030 { char p[12]; float v; char q[12]; int z; };
struct O__FUN_0033d0c8 { char p[48]; void *f30; };
struct O__FUN_0033d138 { char p[48]; void *f30; };
struct O__FUN_0033d160 { char p[48]; void *f30; };
struct P__FUN_0033d1d8 { int a, b; };
struct O__FUN_0033d288 { int a; int b2; long b; int c; int d; long e; int f; int g; int h; };
struct Obj__FUN_0033d3f8 { char pad[44]; void *vt; };
struct Obj__FUN_0033d950 { int a; };
struct Obj__FUN_0033da78 { char pad[44]; void *vt; };
struct O__FUN_0033dd48 { char p[98]; char a; char q; short b; short c; short d; short e; };
struct Obj__FUN_0033f6b0 { int a; };
struct Node__FUN_0033f7b0 { char *str; struct Node__FUN_0033f7b0 *next; };
typedef struct Node__FUN_0033f7b0 Node__FUN_0033f7b0;
struct Node__FUN_0033f840 { char *str; struct Node__FUN_0033f840 *next; };
typedef struct Node__FUN_0033f840 Node__FUN_0033f840;
struct Obj__FUN_0033fd58 { int a; };
struct N__FUN_00340050 { int a; int b; };
struct Obj__FUN_00340110 { int a; };
struct P__FUN_003401a8 { float x; float y; };
struct Obj__FUN_003401d0 { int a; };
struct Obj__FUN_00345b48 { void *vt; };
struct O__FUN_00345b78 { char pad[4]; void *p; };
struct Obj__FUN_00346098 { void *vt; };
struct Obj__FUN_00346130 { void *vt; };
struct Obj__FUN_003485e0 { void *vt; };
struct Obj__FUN_00348678 { void *vt; };
struct O__FUN_00381290 { int a; int b; int c; };
struct E__FUN_00381c50 { char p[52]; };
struct O__FUN_003837c8 { int a; float b; };
struct O__FUN_003837e0 { char p[8]; char *f8; };
struct O__FUN_00383808 { char p[8]; char *f8; };
struct T__FUN_00384640 { int a; int b; int c; };
struct O__FUN_00384640 { int p[6]; struct T__FUN_00384640 t; };
struct Obj__FUN_00384e98 { int *p; };
struct Elem__FUN_00384ec8 { char pad[12]; };
struct Obj__FUN_00384ec8 { struct Elem__FUN_00384ec8 *p; };
struct Obj__FUN_00384f00 { int *p; };
struct Elem__FUN_003852e8 { char pad[48]; };
struct Obj__FUN_003852e8 { struct Elem__FUN_003852e8 *p; };
struct Obj__FUN_003860d8 { void *vt; };
struct Elem__FUN_00386610 { char pad[12]; };
struct Obj__FUN_00386610 { struct Elem__FUN_00386610 *p; };
struct VE__FUN_003873e0 { short d; short i; void *(*fn)(void *); };
struct VT1__FUN_003873e0 { char pad[312]; struct VE__FUN_003873e0 e; };
struct Obj1__FUN_003873e0 { struct VT1__FUN_003873e0 *vt; };
struct Obj__FUN_00387a50 { char pad[12]; void *vt; };
struct Obj__FUN_00387a88 { char pad[12]; void *vt; };
struct Obj__FUN_00387dd8 { char pad[12]; void *vt; };
struct Obj__FUN_00387fd8 { char pad[12]; void *vt; };
struct Obj__FUN_00388010 { char pad[12]; void *vt; };
struct Obj__FUN_003881a0 { void *vt; };
struct Obj__FUN_003881b8 { void *vt; };
struct Obj__FUN_00388370 { int a, b, c; void *vt; };
struct Obj__FUN_00388490 { void *vt; };
struct Obj__FUN_003884a8 { void *vt; };
struct Obj__FUN_003884c0 { void *vt; };
struct Obj__FUN_003884d8 { void *vt; };
struct Obj__FUN_003884f0 { void *vt; };
struct Obj__FUN_00388740 { void *vt; };
struct Obj__FUN_00388758 { void *vt; };
struct Obj__FUN_00388848 { void *vt; };
struct Obj__FUN_003888d0 { int a, b, c; };
struct T__FUN_003888e8 { int a; int b; int c; };
struct O__FUN_003888e8 { int a, b, c; struct T__FUN_003888e8 t; };
struct Obj__FUN_00388910 { char pad[4096]; char buf[48]; };
struct T__FUN_00388948 { int a; int b; int c; };
struct O__FUN_00388948 { int a, b, c; struct T__FUN_00388948 t; };
struct Obj__FUN_00388bd0 { int a, b, c; };
struct Obj__FUN_0038aaa8 { char pad[140]; int t[10]; };
struct Obj__FUN_0038abc0 { void *vt; };
struct Obj__FUN_0038acf0 { char pad[776]; char member[112]; void *vt; };
struct U__FUN_0038ad80 { int a, b, c; };
struct T__FUN_0038b020 { int a; int b; int c; };
struct O__FUN_0038b020 { int p; struct T__FUN_0038b020 t; };
struct Obj__FUN_0038b038 { int a, b, c; };
struct Obj__FUN_0038b348 { void *vt; long x; };
struct Obj__FUN_0038b608 { void *vt; int x; };
struct Obj__FUN_0038b8c8 { void *vt; int x; };
struct Obj__FUN_0038c890 { void *vt; };
struct Obj__FUN_0038c8c0 { void *vt; };
struct Obj__FUN_0038c8f0 { void *vt; };
struct O__FUN_0038ca18 { int x0; void *x4; };
struct O__FUN_0038caa0 { int x0; void *x4; };
struct T__FUN_0038d040 { int a; int b; int c; };
struct O__FUN_0038d040 { int x0; struct T__FUN_0038d040 t0; struct T__FUN_0038d040 t1; char p[12]; int x28; };
struct O__FUN_0038d2a8 { char p[12]; char *vt; };
struct O__FUN_0038d2c0 { char p[12]; char *vt; };
struct O__FUN_0038d2f8 { char p[12]; char *vt; };
struct O__FUN_0038d330 { char p[12]; char *vt; };
struct O__FUN_0038d368 { char p[12]; char *vt; };
struct O__FUN_0038d3f0 { char p[12]; char *vt; };
struct O__FUN_0038d470 { char p[12]; char *vt; };
struct O__FUN_0038d4a8 { char p[12]; char *vt; };
struct O__FUN_0038d580 { char p[12]; char *vt; };
struct O__FUN_0038d5b8 { char p[12]; char *vt; };
struct O__FUN_0038de10 { char *vt; };
struct O__FUN_0038de28 { char p[12]; char *vt; int a; int b; int c; };
struct O__FUN_0038de68 { char p[12]; char *vt; int a; int b; int c; };
struct O__FUN_0038dea8 { char p[12]; char *vt; int a; int b; int c; };
struct O__FUN_0038e068 { char pad[12]; void *vt; };
struct O__FUN_0038e0f0 { char pad[12]; void *vt; };
struct O__FUN_0038e1a0 { char pad[12]; void *vt; };
struct O__FUN_0038e230 { char pad[12]; void *vt; };
struct Obj__FUN_0038eba0 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_0038eca8 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_0038edb0 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_0038eeb8 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_0038efc0 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_0038f0c8 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_0038f1d8 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_0038f2e0 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_0038f548 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_0038f6a8 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_0038f7b0 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_0038f8b8 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_0038f9c0 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_0038fac8 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_0038fc90 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_0038fe58 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00390020 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00390128 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00390428 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00390530 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00390678 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00390780 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00390888 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00390990 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00390a98 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00390cf8 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00390e00 { char pad[776]; char member[112]; void *vt; };
struct O__FUN_00390f08 { int a; int b; int c; };
struct O__FUN_00390f20 { int a; int b; int c; };
struct Obj__FUN_00390f38 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_003910e8 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_003911f0 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_003912f8 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00391400 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00391508 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00391610 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00391718 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00391820 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00391980 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00391ae0 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00391be8 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00391cf0 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00391df8 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00391f08 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00392010 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00392118 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00392220 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00392328 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00392430 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00392538 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00392640 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00392748 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00392850 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_003929b0 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00392ab8 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00392bc0 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00392d10 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00392e18 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00392f20 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00393080 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00393188 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00393290 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_00393398 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_003934a0 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_003935a8 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_003936b0 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_003937b8 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_003938c0 { char pad[776]; char member[112]; void *vt; };
struct Obj__FUN_003939c8 { char pad[776]; char member[112]; void *vt; };
struct O__FUN_00393d30 { int v; };
struct O__FUN_003941a8 { char *vt; };
struct O__FUN_003941c0 { char *vt; };
struct O__FUN_003941d8 { char *vt; };
struct O__FUN_003941f0 { char *vt; };
struct O__FUN_00394330 { char p[4]; float v; };
struct O__FUN_00394340 { char p[8]; float v; };
struct O__FUN_00394d90 { char *vt; };
struct O__FUN_00395558 { char *vt; };
struct O__FUN_00395570 { char *vt; };
struct O__FUN_00395588 { char *vt; };
struct O__FUN_003955a0 { char *vt; };
struct O__FUN_003955b8 { char *vt; };
struct O__FUN_003955d0 { char *vt; };
struct O__FUN_003955e8 { char *vt; };
struct O__FUN_00395600 { char *vt; };
struct O__FUN_00395618 { char *vt; };
struct U__FUN_00395668 { int a, b, c; };
struct O__FUN_00399428 { char pad[4]; void *p; };
struct V__FUN_0039a510 { int a, b, c; };
struct Obj__FUN_0039a9e8 { char pad[8]; void *vt; };
struct T__FUN_0039ab58 { int a; int b; int c; };
struct O__FUN_0039ab58 { struct T__FUN_0039ab58 t0; struct T__FUN_0039ab58 t1; struct T__FUN_0039ab58 t2; };
struct Obj__FUN_0039b200 { int pad; void *vt; };
struct Obj__FUN_0039b218 { char pad[4]; void *vt; };
struct Obj__FUN_0039bce8 { char pad[4]; void *vt; };
struct Obj__FUN_0039bd20 { char pad[4]; void *vt; };
struct Obj__FUN_0039bd58 { char pad[4]; void *vt; };
struct Obj__FUN_0039bd90 { char pad[4]; void *vt; };
struct Obj__FUN_0039bdc8 { char pad[4]; void *vt; };
struct Obj__FUN_0039bea8 { int pad; void *vt; };
struct Obj__FUN_0039c6c8 { int pad; void *vt; };
struct Obj__FUN_0039c6e0 { char pad[4]; void *vt; };
struct Obj__FUN_0039c718 { char pad[4]; void *vt; };
struct Obj__FUN_0039c750 { char pad[4]; void *vt; };
struct Obj__FUN_0039c788 { char pad[4]; void *vt; };
struct Obj__FUN_0039c7c0 { char pad[4]; void *vt; };
struct T__FUN_0039eca0 { int a; int b; int c; };
struct O__FUN_0039eca0 { struct T__FUN_0039eca0 t0; struct T__FUN_0039eca0 t1; struct T__FUN_0039eca0 t2; };
struct T__FUN_0039ed68 { int a; int b; int c; };
struct O__FUN_0039ed68 { int a, b, c, d; struct T__FUN_0039ed68 t; };
struct O__FUN_0039fc10 { char pad[44]; void *vt; };
struct Arg__func_00100BB0 { int a0; int a4; int a8; };
struct Args__func_00101540 { int a0; int a1; };
struct Arg__func_001022A8 { int a0; int a4; };
struct Arg__func_00102F20 { int a0; int a4; int a8; int ac; };
struct Arg__func_00103568 { int a0; int a4; int a8; int ac; };
struct Arg__func_00103728 { int a0; int a4; int a8; int ac; };
struct Obj__func_00111AC0 { char pad[136]; char b88; };
struct Vec__func_0011DAB0 { float x; float y; int z; };
struct Obj__func_0011DAB0 { char pad[16]; int flags; struct Vec__func_0011DAB0 v; };
struct A__func_0012BD08 { char pad[12]; float fc; float f10; };
struct B__func_0012BD08 { char pad[8]; float f8; char pad2[4]; int x10; };
struct A__func_0012E1B8 { char pad[12]; float fc; float f10; };
struct B__func_0012E1B8 { char pad[8]; float f8; };
struct Obj__func_0012E2E8 { char pad[24]; short h18; };
struct Obj__func_0013F7A0 { char pad[12]; int flags; };
struct Obj__func_0013F7B0 { char pad[12]; int flags; };
struct Obj__func_0013F7C0 { char pad[12]; int flags; };
struct Obj__func_0013F7D0 { char pad[12]; int flags; };
struct Obj__func_0013F7E0 { char pad[12]; int flags; };
struct Obj__func_0013F7F0 { char pad[12]; int flags; };
struct V3__func_0013F800 { int x, y, z; };
struct Target__func_0013F800 { char pad[16]; unsigned int flags; struct V3__func_0013F800 v; };
struct Obj__func_0015B970 { char pad[112]; int f; };
struct Key__func_0015E750 { int x0; int a; int b; int c; int h; };
struct S__func_00181AC0 { unsigned int key; int a, b; };
struct Obj__func_00188F58 { char pad[68]; unsigned short f44; };
struct Obj__func_00189238 { char pad[64]; unsigned long f40; };
struct Obj__func_00189270 { char pad[71]; unsigned char f47; unsigned char f48; };
struct Obj__func_00189278 { char pad[71]; unsigned char f47; unsigned char f48; };
struct Obj__func_00189280 { char pad[71]; unsigned char f47; unsigned char f48; };
struct Obj__func_00189288 { char pad[71]; unsigned char f47; unsigned char f48; };
struct O__func_0019CA30 { char pad0[220]; unsigned char n; char pad1[3]; int a[4]; int b[4]; int busy; };
struct O__func_0019CD68 { char pad[48]; int x30; char pad1[164]; int xd8; };
struct P__func_001B3AF0 { char p[128]; int v; };
struct O__func_001B3AF0 { char p[88]; struct P__func_001B3AF0 *q; };
struct O__func_001CC720 { char p[872]; int idx; };
struct O__func_001CC740 { char p[872]; int idx; };
struct O__func_001CC790 { char p[872]; int idx; };
typedef struct { char pad[1008]; int x3F0; } Inner__func_001D10E8;
typedef struct { Inner__func_001D10E8 *p; char pad[28]; int x20; } Obj__func_001D10E8;
struct O__func_001DA158 { char p[16]; char b; };
struct O__func_001DC638 { char p[16]; char b; };
struct P__func_001DDC28 { char p[1008]; int f; };
struct O__func_001DDC28 { struct P__func_001DDC28 *p; };
struct O__func_001E31D0 { char p[384]; int v; };
struct O__func_001E3690 { char p[384]; int v; };
struct P__func_001E5D48 { char p[1008]; int f; };
struct O__func_001E5D48 { struct P__func_001E5D48 *p; };
struct A__func_001E6EC0 { char p[52]; float f34; };
struct B__func_001E6EC0 { char p[8]; float f8; };
struct A__func_001EAA68 { char p[400]; float f190; };
struct B__func_001EAA68 { char p[8]; float f8; };
struct A__func_001EC908 { char p[904]; float f388; };
struct B__func_001EC908 { char p[8]; float f8; };
struct A__func_001EE740 { char p[60]; float f3C; };
struct B__func_001EE740 { char p[8]; float f8; };
struct A__func_001F31D8 { char p[16]; float f10; };
struct B__func_001F31D8 { char p[8]; float f8; };
struct A__func_001F38C0 { char p[20]; float f14; };
struct B__func_001F38C0 { char p[8]; float f8; };
struct V__func_00266058 { float x; float y; float z; };
struct O__func_00266058 { int p; struct V__func_00266058 v; };
struct V__func_00266090 { float x; float y; float z; };
struct O__func_00266090 { int p; struct V__func_00266090 v; };
struct O__func_00266200 { char p[8]; int f8; int fC; };
struct O__func_00266920 { char p[8]; int f8; };
struct O__func_00266B30 { int a; int n; };
struct O__func_00266C68 { char p[352]; int f160; int f164; };
struct O__func_002674C0 { char p[352]; int f160; };
struct O__func_002674D0 { char p[352]; int f160; };
struct O__func_00267D78 { char p[568]; int f238; char c23C; };
struct O__func_002682E8 { char p[568]; int f238; };
struct O__func_002682F8 { char p[568]; int f238; };
struct O__func_00273EC8 { char p[8]; int f8; };
struct O__func_00273ED0 { int p; char *f4; };
struct V__func_00275E18 { float x, y, z; };
struct O__func_00276DC8 { char p[600]; float f258; };
struct O__func_00278380 { int a; int b; int c; };
struct Obj__func_00278430 { int a, b, c; };
struct Obj__func_002786C8 { int a, b, c; };
struct P__func_00278EC0 { int a, b; };
struct Obj__func_00290898 { char pad[20]; int x14; };
struct Obj__func_00293740 { char pad[24]; float f18; };
struct Obj__func_002A7D90 { char pad[92]; int w5c; };
struct O__func_002ABA60 { char pad[340]; int f; };
struct O__func_002B5410 { char pad[88]; int w58; };
struct O__func_002B7B00 { char pad[16]; float f; };
struct O__func_002B7B10 { char pad[20]; unsigned char f; };
struct O__func_002B7B18 { char pad[20]; char f; };
struct P__func_002B9630 { char pad[12]; int wc; };
struct O__func_002B9630 { char pad[4]; struct P__func_002B9630 *p; int w8; };
struct Obj__func_002B9660 { int a0; int a4; int a8; int xc; };
struct O__func_002B9668 { char pad[12]; int f; };
struct O__func_002B9F20 { char pad[10]; short s; };
struct O__func_002BA008 { char pad[280]; int f; };
struct O__func_002BA0D8 { char pad[4]; unsigned short s4, s6, s8, sa; char pad2[12]; unsigned char b18, b19, b1a, b1b, b1c; };
struct S__func_002BA120 { char pad[4]; unsigned short s4, s6, s8, sa; };
struct S__func_002BA160 { char pad[4]; unsigned short s4, s6, s8, sa; };
struct O__func_002BA170 { char pad[8]; unsigned short f; };
struct O__func_002BA178 { char pad[8]; short f; };
struct S__func_002BA198 { char pad[4]; unsigned short s4, s6, s8, sa; };
struct S__func_002BA1D0 { char pad[24]; unsigned char b18, b19, b1a, b1b, b1c; };
struct S__func_002BA208 { char pad[24]; unsigned char b18, b19, b1a, b1b, b1c; };
struct S__func_002BA228 { char pad[24]; unsigned char b18, b19, b1a, b1b, b1c; };
struct S__func_002BA248 { char pad[24]; unsigned char b18, b19, b1a, b1b, b1c; };
struct S__func_002BA288 { char pad[24]; unsigned char b18, b19, b1a, b1b, b1c; };
struct O__func_002BA2A8 { char pad[26]; char f; };
struct O__func_002BA2B0 { char pad[26]; char f; };
struct O__func_002BA2B8 { char pad[27]; char f; };
struct O__func_002BA2C0 { char pad[27]; char f; };
struct O__func_002BA9D8 { char pad[32]; int f; };
struct O__func_002BAA28 { char pad[24]; unsigned char f; };
struct O__func_002BAA30 { char pad[26]; short f; };
struct O__func_002BAA38 { char pad[26]; unsigned short f; };
struct O__func_002BAA40 { char pad[28]; unsigned short s1c; };
struct O__func_002BAA70 { char pad[28]; unsigned short f; };
struct O__func_002BCF08 { int a; int n; };
struct O__func_002BD070 { int a; int n; };
struct O__func_002BD798 { char pad[88]; unsigned short f; };
struct O__func_002BD7A0 { char pad[92]; unsigned short f; };
struct O__func_002BD7A8 { char pad[92]; short f; };
struct O__func_002BD7B0 { char pad[62]; short f; };
struct O__func_002BD908 { char pad[528]; int w210; char pad2[192]; char b2d4; char pad3[3]; int w2d8; };
struct O__func_002BF0D0 { char pad[528]; int w210; };
struct O__func_002BF0E0 { char pad[528]; int f; };
struct O__func_002BF0F8 { char pad[724]; signed char b2d4; };
struct O__func_002BF218 { char pad[4]; int f; };
struct O__func_002BF220 { int a; int n; };
struct O__func_002BF408 { char pad[8]; long q8; int w10, w14, w18, w1c, w20; char b24; char pad2[3]; int w28; float f2c; };
struct Obj_func_002BF4A8__func_002BF4A8 { char pad[24]; int field; };
struct Obj_func_002BF4F8__func_002BF4F8 { char pad[32]; int field; };
struct S__func_002BF500 { char pad0[32]; int f; };
struct S__func_002BF528 { char pad0[44]; float f; };
struct S__func_002BF798 { char pad0[32]; int f; };
struct S__func_002BF948 { char pad0[60]; int f; };
struct Obj_func_002BF950__func_002BF950 { char pad[60]; int field; };
struct S__func_002BFA68 { char pad0[8]; float f; };
struct S__func_002C57A8 { char pad0[1256]; int a; int b; int c; int d; };
struct C__func_002E77A8 { char pad[12]; int f; };
struct S__func_002E77A8 { char pad0[1284]; struct C__func_002E77A8 *p; };
struct S__func_002F2F68 { char pad0[1264]; int a; };
struct S__func_002FC948 { char pad0[72]; int a; };
struct C__func_002FD018 { char pad[636]; int f; };
struct S__func_002FD018 { struct C__func_002FD018 *c; char pad0[20]; int a; char pad1[108]; int b; };
struct O__func_0033B9D0 { char p[124]; int *f; };
struct O__func_0033BFA0 { char p[104]; float a; float b; };
struct O__func_003460C8 { char *vt; };
struct O__func_00346160 { char *vt; };
struct O__func_00348610 { char *vt; };
struct O__func_003486A8 { char *vt; };
struct Key__func_00383A20 { int x0; int a; int b; int c; int h; };
struct O__func_00383EB0 { char p[26]; short h; };
struct O__func_00383EB8 { char p[28]; short h; };
struct O__func_00383EC0 { char p[26]; short h; };
struct O__func_00383EC8 { char p[28]; short h; };
struct O__func_00383ED0 { char p[26]; unsigned short a; unsigned short b; };
struct Obj__func_00383EE0 { char pad[20]; float f14; };
struct O__func_00383EE8 { char p[20]; float f; };
struct O__func_00383EF0 { char p[20]; float f; };
struct O__func_00383F00 { char p[42]; short h; };
struct O__func_00383F08 { char p[44]; short h; };
struct O__func_00383F10 { char p[44]; short h; };
struct O__func_00383F18 { char p[42]; short h; };
struct O__func_00383F20 { char p[40]; short h; };
struct O__func_00383F28 { char p[42]; unsigned short a; unsigned short b; };
struct O__func_00383F38 { char p[32]; float f; };
struct O__func_00383F40 { char p[36]; float f; };
struct O__func_00383F48 { char p[36]; float f; };
struct O__func_00383F50 { char p[36]; float f; };
struct Obj__func_003883A0 { int a, b, c; };
struct O__func_00388898 { char p[20]; float f; };
struct O__func_0038AC68 { int a; int n; };
struct Obj__func_0038AD58 { char pad[880]; int v; };
struct Obj__func_0038C970 { int pad[2]; long v; };
struct O__func_0038C988 { char p[8]; long v; };
struct O__func_0038CA40 { int p; int v; };
struct O__func_0038CAC8 { int p; int v; };
struct O__func_0038CAD8 { char p[3856]; int v; };
struct O__func_0038CAE0 { char p[3856]; float v; };
struct O__func_0038CAE8 { char p[3856]; float v; };
struct O__func_0038CB00 { char p[132]; int v; };
struct O__func_0038DFB0 { char p[288]; int v; };
struct O__func_00394250 { char p[4]; float a; short b; char q[6]; long c; int d; int e; };
struct O__func_00394270 { char p[4]; float v; };
struct O__func_00394280 { char p[8]; short v; };
struct O__func_00394288 { char p[8]; short v; };
struct O__func_00394290 { char p[16]; long v; };
struct O__func_00394298 { char p[16]; long v; };
struct O__func_003942A0 { char p[24]; float v; };
struct O__func_003942A8 { char p[24]; float v; };
struct O__func_003942B0 { char p[28]; float v; };
struct O__func_003942B8 { char p[28]; float v; };
struct P__func_003942D8 { int a, b; };
struct O__func_003942E8 { char p[4]; int a; int b; };
struct P__func_00394368 { int a, b; };
struct O__func_003943B0 { char p[4]; char v; };
struct O__func_00394420 { char p[4]; unsigned char v; };
struct O__func_00394428 { char p[4]; unsigned char v; };
struct P__func_00394438 { int a, b; };
struct O__func_00394F78 { char p[120]; float a; char q[40]; short b; char r[296]; long c; };
struct O__func_00394F90 { char p[120]; float v; };
struct O__func_00394FA0 { char p[164]; short h; };
struct P__func_00394FF0 { int a, b; };
struct P__func_00395008 { int a, b; };
struct O__func_00395650 { int a; int b; int c; };
struct V__func_0039A4F0 { int a, b, c; };
struct O__func_0039A6E0 { char p[8]; float v; };
struct O__func_0039FD88 { char p[80]; short h; };
struct O__func_0039FD90 { char p[82]; short h; };
struct T__func_0039FEF0 { char p[192]; int v; };
struct O__func_0039FEF0 { char p[48]; struct T__func_0039FEF0 *t; };

/* Ator (personagem/inimigo), de docs/ram/actor_layout.tsv; tamanho real desconhecido. */
struct Actor {
    u32 class_ptr; /* 0x000: class (vtable-like address; one value identifies enemies) */
    char pad_004[0x28];
    char *type_name; /* 0x02C: pointer to the type name string (Ai_...) */
    char pad_030[0x20];
    u32 flags; /* 0x050: flags (alive and dead patterns differ) */
    char pad_054[0x12C];
    void *ai_script; /* 0x180: pointer to the AI script */
    char pad_184[0x2C0];
    f32 health; /* 0x444: health */
    char pad_448[0x38];
    f32 time_scale; /* 0x480: Time Shift scale (1.0 normal, 0.16 affected) */
    char pad_484[0x320];
    u8 holding_object; /* 0x7A4: hero actor: holding a scenery object (1/0); width is a hypothesis */
    char pad_7A5[0x3];
};
struct Ram_D_003A5450 {
    u32 f0; /* story_progress_word_1: Progresso da historia - bitmask de eventos (ver bits acima). No ep. 11 (e11l3) = 0xFFFFFFFF (32 eventos) | Story progress flags (word 1, bits 0-7). Never cleared in New Game +; all set after the credits; bit0 = New game started (set at boot, before the title); bit1 = City Streets started; bit2 = City Streets complete; bit3 = Above the City complete; bit4 = Lobby reached (before the Enforcer Bot... */
    u32 f4; /* story_progress_flags_word_2 [hipotese]: Progresso da historia - 2a palavra (0 ate o ep. 8; 0xFFFFFFFF ja no inicio do ep. 9) | Story progress flags word 2; 0x00000000 until the Doomsday Clone dies; 0xffffffff from then until Darkseid's defeat (cleared again) */
    u32 f8; /* story_progress_word_3: Progresso da historia - 3a palavra (eps. 9-11): bit0 inicio ep9 ... bits3-5 Brainiac (fim ep9), bits7-10 fim ep10 | Story progress flags (word 3, bits 0-7); bit0 = Episode 9 hero select (set ~6 s after it opens); bit1 = Brainiac's Base (2nd visit) complete; bit2 = Brainiac's Headquarters reached; bit3 = Brainiac fight started (e9l5); bit4 = Brainiac defeated - end of Episode 9; bit5 = Episode 1... */
    char padC[0x4];
};
#pragma pack(1)
struct Ram_D_003A5460 {
    char pad0[0x1];
    u32 f1; /* last_stage_completed_text [hipotese]: Ultima fase concluida? - texto ("", "1l1b", "1l1b", "1l3") */
    char pad5[0xB];
};
#pragma pack()
#pragma pack(1)
struct Ram_D_003A5470 {
    char pad0[0x1];
    u32 f1; /* story_section: Secao da historia - texto 'sNN' (s00 intro ... s37 Darkseid's Fortress, s38 trono, s40 pos-creditos) | Story section ('sNN' + optional letter): advances with every story bit; s00 intro ... s04 Episode 2 ... s08 Ep 3 ... s14 Ep 4 ... s18 Ep 5 ... s22 Ep 6 ... s26 Ep 7 ... s27 Ep 8 ... s29 Ep 9 ... s31 Ep 10 ... s35 Ep 11; s34a = Beast defeated, s38 = throne room, s39 = Darkseid fight, s40 = cred... */
    char pad5[0xB];
};
#pragma pack()
struct Ram_D_003A5CE0 {
    u8 f0; /* superman_locked: Superman - bloqueado (1) / liberado (0) | Hero data: Superman; +0x00 = locked flag; +0x01 = skins owned; +0x03 = level (max 20); +0x04 = power points; +0x08 = XP (float); +0x0c = XP to next level (float); +0x10 = total XP (float); +0x14 + 0x0b*N = power N (0-8): rank (0-5), then 5 Boost slots of (type, quality); Slot type: 2 Damage, 3 Duration, 4 Efficiency, 5 Luck, 6 Range, 7 Speed (0 = empty)... */
    u8 f1; /* superman_skins: Superman - skins (bits 4-7 compradas: b4 padrao b5 skin1 b6 skin2 b7 skin3; bits 0-3 skin em uso: 0 padrao 1-3) */
    u8 f2; /* superman_newest_skin: Superman - ultima skin comprada? (marcador de novo; 255 = nenhuma) */
    u8 f3; /* superman_level: Superman - Nivel | Superman: level (max 20) */
    u8 f4; /* superman_power_points: Superman - Pontos de poder | Superman: power points */
    char pad5[0x3];
    f32 f8; /* superman_xp_current: Superman - XP no nivel atual */
    f32 fC; /* superman_xp_to_next_level: Superman - XP p/ proximo nivel */
    f32 f10; /* superman_xp_total: Superman - XP total */
};
#pragma pack(1)
struct Ram_D_003A611B {
    u8 f0; /* green_arrow_level: Green Arrow - Nivel | Green Arrow: level (max 20) */
    u8 f1; /* green_arrow_power_points: Green Arrow - Pontos de poder | Green Arrow: power points */
    char pad2[0x3];
    f32 f5; /* green_arrow_xp_current: Green Arrow - XP no nivel atual */
    f32 f9; /* green_arrow_xp_to_next_level: Green Arrow - XP p/ proximo nivel */
    f32 fD; /* green_arrow_xp_total: Green Arrow - XP total */
    u8 f11; /* green_arrow_power_0_rank: Green Arrow: power 0: rank (0-5) */
    char pad12[0xA];
    u8 f1C; /* green_arrow_power_1_rank: Green Arrow: power 1: rank (0-5) */
    char pad1D[0xA];
    u8 f27; /* green_arrow_power_2_rank: Green Arrow: power 2: rank (0-5) */
    char pad28[0xA];
    u8 f32; /* green_arrow_power_3_rank: Green Arrow: power 3: rank (0-5) */
    char pad33[0xA];
    u8 f3D; /* green_arrow_power_4_rank: Green Arrow: power 4: rank (0-5) */
    char pad3E[0xA];
    u8 f48; /* green_arrow_power_5_rank: Green Arrow: power 5: rank (0-5) */
    char pad49[0xA];
    u8 f53; /* green_arrow_power_6_rank: Green Arrow: power 6: rank (0-5) */
    char pad54[0xA];
    u8 f5E; /* green_arrow_power_7_rank: Green Arrow: power 7: rank (0-5) */
    char pad5F[0xA];
    u8 f69; /* green_arrow_power_8_rank: Green Arrow: power 8: rank (0-5) */
    char pad6A[0xB];
    u8 f75; /* aquaman_locked: Aquaman - bloqueado (1) / liberado (0) | Hero data: Aquaman; +0x00 = locked flag; +0x01 = skins owned; +0x03 = level (max 20); +0x04 = power points; +0x08 = XP (float); +0x0c = XP to next level (float); +0x10 = total XP (float); +0x14 + 0x0b*N = power N (0-8): rank (0-5), then 5 Boost slots of (type, quality); Slot type: 2 Damage, 3 Duration, 4 Efficiency, 5 Luck, 6 Range, 7 Speed (0 = empty);... */
    u8 f76; /* aquaman_skins: Aquaman - skins (bits 4-7 compradas: b4 padrao b5 skin1 b6 skin2 b7 skin3; bits 0-3 skin em uso: 0 padrao 1-3) */
    u8 f77; /* aquaman_newest_skin: Aquaman - ultima skin comprada? (marcador de novo; 255 = nenhuma) */
    u8 f78; /* aquaman_level: Aquaman - Nivel | Aquaman: level (max 20) */
    u8 f79; /* aquaman_power_points: Aquaman - Pontos de poder | Aquaman: power points */
    char pad7A[0x3];
    f32 f7D; /* aquaman_xp_current: Aquaman - XP no nivel atual */
    f32 f81; /* aquaman_xp_to_next_level: Aquaman - XP p/ proximo nivel */
    f32 f85; /* aquaman_xp_total: Aquaman - XP total */
    u8 f89; /* aquaman_power_0_rank: Aquaman: power 0: rank (0-5) */
    char pad8A[0xA];
    u8 f94; /* aquaman_power_1_rank: Aquaman: power 1: rank (0-5) */
    char pad95[0xA];
    u8 f9F; /* aquaman_power_2_rank: Aquaman: power 2: rank (0-5) */
    char padA0[0xA];
    u8 fAA; /* aquaman_power_3_rank: Aquaman: power 3: rank (0-5) */
    char padAB[0xA];
    u8 fB5; /* aquaman_power_4_rank: Aquaman: power 4: rank (0-5) */
    char padB6[0xA];
    u8 fC0; /* aquaman_power_5_rank: Aquaman: power 5: rank (0-5) */
    char padC1[0xA];
    u8 fCB; /* aquaman_power_6_rank: Aquaman: power 6: rank (0-5) */
    char padCC[0xA];
    u8 fD6; /* aquaman_power_7_rank: Aquaman: power 7: rank (0-5) */
    char padD7[0x16];
    u8 fED; /* hawkgirl_locked: Hawkgirl - bloqueado (1) / liberado (0) | Hero data: Hawkgirl; +0x00 = locked flag; +0x01 = skins owned; +0x03 = level (max 20); +0x04 = power points; +0x08 = XP (float); +0x0c = XP to next level (float); +0x10 = total XP (float); +0x14 + 0x0b*N = power N (0-8): rank (0-5), then 5 Boost slots of (type, quality); Slot type: 2 Damage, 3 Duration, 4 Efficiency, 5 Luck, 6 Range, 7 Speed (0 = empty)... */
    u8 fEE; /* hawkgirl_skins: Hawkgirl - skins (bits 4-7 compradas: b4 padrao b5 skin1 b6 skin2 b7 skin3; bits 0-3 skin em uso: 0 padrao 1-3) */
    u8 fEF; /* hawkgirl_newest_skin: Hawkgirl - ultima skin comprada? (marcador de novo; 255 = nenhuma) */
    u8 fF0; /* hawkgirl_level: Hawkgirl - Nivel | Hawkgirl: level (max 20) */
    u8 fF1; /* hawkgirl_power_points: Hawkgirl - Pontos de poder | Hawkgirl: power points */
    char padF2[0x3];
    f32 fF5; /* hawkgirl_xp_current: Hawkgirl - XP no nivel atual */
    f32 fF9; /* hawkgirl_xp_to_next_level: Hawkgirl - XP p/ proximo nivel */
    f32 fFD; /* hawkgirl_xp_total: Hawkgirl - XP total */
    u8 f101; /* hawkgirl_power_0_rank: Hawkgirl: power 0: rank (0-5) */
    char pad102[0xA];
    u8 f10C; /* hawkgirl_power_1_rank: Hawkgirl: power 1: rank (0-5) */
    char pad10D[0xA];
    u8 f117; /* hawkgirl_power_2_rank: Hawkgirl: power 2: rank (0-5) */
    char pad118[0xA];
    u8 f122; /* hawkgirl_power_3_rank: Hawkgirl: power 3: rank (0-5) */
    char pad123[0xA];
    u8 f12D; /* hawkgirl_power_4_rank: Hawkgirl: power 4: rank (0-5) */
    char pad12E[0xA];
    u8 f138; /* hawkgirl_power_5_rank: Hawkgirl: power 5: rank (0-5) */
    char pad139[0xA];
    u8 f143; /* hawkgirl_power_6_rank: Hawkgirl: power 6: rank (0-5) */
    char pad144[0xA];
    u8 f14E; /* hawkgirl_power_7_rank: Hawkgirl: power 7: rank (0-5) */
    char pad14F[0x16];
    u8 f165; /* huntress_locked: Huntress - bloqueado (1) / liberado (0) | Hero data: Huntress; +0x00 = locked flag; +0x01 = skins owned; +0x03 = level (max 20); +0x04 = power points; +0x08 = XP (float); +0x0c = XP to next level (float); +0x10 = total XP (float); +0x14 + 0x0b*N = power N (0-8): rank (0-5), then 5 Boost slots of (type, quality); Slot type: 2 Damage, 3 Duration, 4 Efficiency, 5 Luck, 6 Range, 7 Speed (0 = empty)... */
    u8 f166; /* huntress_skins: Huntress - skins (bits 4-7 compradas: b4 padrao b5 skin1 b6 skin2 b7 skin3; bits 0-3 skin em uso: 0 padrao 1-3) */
    u8 f167; /* huntress_newest_skin: Huntress - ultima skin comprada? (marcador de novo; 255 = nenhuma) */
    u8 f168; /* huntress_level: Huntress - Nivel | Huntress: level (max 20) */
    u8 f169; /* huntress_power_points: Huntress - Pontos de poder | Huntress: power points */
    char pad16A[0x3];
    f32 f16D; /* huntress_xp_current: Huntress - XP no nivel atual */
    f32 f171; /* huntress_xp_to_next_level: Huntress - XP p/ proximo nivel */
    f32 f175; /* huntress_xp_total: Huntress - XP total */
    u8 f179; /* huntress_power_0_rank: Huntress: power 0: rank (0-5) */
    char pad17A[0xA];
    u8 f184; /* huntress_power_1_rank: Huntress: power 1: rank (0-5) */
    char pad185[0xA];
    u8 f18F; /* huntress_power_2_rank: Huntress: power 2: rank (0-5) */
    char pad190[0xA];
    u8 f19A; /* huntress_power_3_rank: Huntress: power 3: rank (0-5) */
    char pad19B[0xA];
    u8 f1A5; /* huntress_power_4_rank: Huntress: power 4: rank (0-5) */
    char pad1A6[0xA];
    u8 f1B0; /* huntress_power_5_rank: Huntress: power 5: rank (0-5) */
    char pad1B1[0xA];
    u8 f1BB; /* huntress_power_6_rank: Huntress: power 6: rank (0-5) */
    char pad1BC[0xA];
    u8 f1C6; /* huntress_power_7_rank: Huntress: power 7: rank (0-5) */
    char pad1C7[0x16];
    u8 f1DD; /* hero_13_locked [hipotese]: Heroi 13 - bloqueado (1) / liberado (0) */
    u8 f1DE; /* hero_13_skins [hipotese]: Heroi 13 - skins (bits 4-7 compradas: b4 padrao b5 skin1 b6 skin2 b7 skin3; bits 0-3 skin em uso: 0 padrao 1-3) */
    u8 f1DF; /* hero_13_newest_skin [hipotese]: Heroi 13 - ultima skin comprada? (marcador de novo; 255 = nenhuma) */
    u8 f1E0; /* hero_13_level [hipotese]: Heroi 13 - Nivel */
    u8 f1E1; /* hero_13_power_points [hipotese]: Heroi 13 - Pontos de poder */
    char pad1E2[0x3];
    f32 f1E5; /* hero_13_xp_current [hipotese]: Heroi 13 - XP no nivel atual */
    f32 f1E9; /* hero_13_xp_to_next_level [hipotese]: Heroi 13 - XP p/ proximo nivel */
    f32 f1ED; /* hero_13_xp_total [hipotese]: Heroi 13 - XP total */
    char pad1F1[0x64];
    u8 f255; /* hero_14_locked [hipotese]: Heroi 14 - bloqueado (1) / liberado (0) */
    u8 f256; /* hero_14_skins [hipotese]: Heroi 14 - skins (bits 4-7 compradas: b4 padrao b5 skin1 b6 skin2 b7 skin3; bits 0-3 skin em uso: 0 padrao 1-3) */
    u8 f257; /* hero_14_newest_skin [hipotese]: Heroi 14 - ultima skin comprada? (marcador de novo; 255 = nenhuma) */
    u8 f258; /* hero_14_level [hipotese]: Heroi 14 - Nivel */
    u8 f259; /* hero_14_power_points [hipotese]: Heroi 14 - Pontos de poder */
    char pad25A[0x3];
    f32 f25D; /* hero_14_xp_current [hipotese]: Heroi 14 - XP no nivel atual */
    f32 f261; /* hero_14_xp_to_next_level [hipotese]: Heroi 14 - XP p/ proximo nivel */
    f32 f265; /* hero_14_xp_total [hipotese]: Heroi 14 - XP total */
    char pad269[0x64];
};
#pragma pack()
struct Ram_D_003F6F50 {
    u32 f0; /* stage_load_counter: Contador de CARREGAMENTOS DE FASE (sobe 1 a cada fase carregada, inclusive a recarga do game over | Stage load counter (+1 on every stage load, including the reload after a game over) */
    char pad4[0x4];
};
struct Ram_D_003FACB8 {
    u32 f0; /* left_hero_down: Heroi da ESQUERDA caido (1 = sim; PISCA 1 em derrubadas sem morte (visto ao vivo) - usar vida 0 ou 0x3FABCC) */
    u32 f4; /* right_hero_down: Heroi da DIREITA caido (1 = sim; PISCA 1 em derrubadas sem morte (visto ao vivo) - usar vida 0 ou 0x3FABCC) */
};
struct Ram_D_003FAD40 {
    u32 f0; /* hud_target_health_bar_node: Ponteiro -> no de lista; [no+0xC] = ATOR do inimigo atingido (10/10 capturas em estados/alvo) | HUD target health bar node; [this + 0xc] = enemy actor shown in the bar; Enemy actor (class 0x3c2ca0): +0x444 = health (float), +0x180 = AI script, +0x480 = Time Shift scale */
    char pad4[0x4];
};
struct Ram_D_003FB1C9 {
    u8 f0; /* controlling_left_hero: Controlando o heroi da ESQUERDA (1 = sim) */
    char pad1[0x6];
};
struct Ram_D_005ADA50 {
    char pad0[0x2F8];
    u32 f2F8; /* current_stage_file: Fase carregada - 4 primeiros chars (e1l1 = 0x316C3165, e1l2 = 0x326C3165, e1l3 = 0x336C3165, e1l4 = 0x346C3165, e1l6 = 0x366C3165, e1l7 = 0x376C3165, e2l1 = 0x316C3265) | Current stage file (first 4 ASCII chars of the .lmp name); 0x00000000 = Booting (before the title); 0x72746e69 = Title screen / main menu (intro.lmp); 0x72747461 = Title screen demo (attract.lmp); 0x72616863 = Hero select (cha... */
    u8 f2FC; /* stage_file_5th_char: Fase carregada - sub-fase (0x61 'a', 0x62 'b', 0x2E '.' = sem letra) | Stage file 5th char; Episodes 1-9: sub-stage letter (0x61 'a', 0x62 'b', 0x63 'c', 0x2e '.' = none); Episodes 10-11: stage number (ASCII '1'-'5') */
    char pad2FD[0x703];
};
struct Ram_D_00667AF8 {
    char pad0[0x84];
    u8 f84; /* hero_table_snapshot [hipotese]: Snapshot da tabela de herois (inicio da fase/checkpoint?) - mesmo formato de 0x3A5CE0 */
    char pad85[0x3D33];
};
#pragma pack(1)
struct Ram_D_00696E75 {
    char pad0[0x56B];
    f32 f56B; /* effect_intensity [hipotese]: Efeito - abertura/intensidade (sobe 2 -> 59 em ~1 s ao ativar) */
    char pad56F[0x18];
    u32 f587; /* continuous_effect_active: Efeito continuo ativo (1 = algum efeito; NAO separa Time Shift de Protect quando os dois estao ativos) */
    char pad58B[0x10];
};
#pragma pack()
struct Ram_D_006C2D60 {
    u8 f0; /* hero_on_the_field_left_side: Jogador Esq - Heroi em campo (indice 0-14 da tabela de herois: 0 Superman, 1 MM, 2 Batman, 6 Zatanna...) | Hero on the field (left side); 0x00 = Superman; 0x01 = Martian Manhunter; 0x02 = Batman; 0x03 = Wonder Woman; 0x04 = Flash; 0x05 = Green Lantern (John Stewart); 0x06 = Zatanna; 0x07 = Green Lantern (Kyle Rayner); 0x08 = Green Lantern (Hal Jordan); 0x09 = Green Arrow; 0x0a = Aquaman; 0x0b =... */
    char pad1[0x3];
    u8 f4; /* left_player_hero_level: Jogador Esq - Nivel REAL do heroi em campo (copia em 0x6C2D65); o jogo usa este ao subir de nivel */
    char pad5[0x1];
    u8 f6; /* left_player_super_meter: Jogador Esq - Barra de super (0..100) */
    char pad7[0x5];
    f32 fC; /* left_player_health: Jogador Esq - Vida */
    f32 f10; /* left_player_max_health [hipotese]: Jogador Esq - Vida maxima (sobe com boosts no poder Health) */
    f32 f14; /* left_player_shown_health [hipotese]: Jogador Esq - Vida exibida na barra (anima ate a vida atual) */
    char pad18[0x2C];
    f32 f44; /* left_player_energy: Jogador Esq - Energia */
    f32 f48; /* left_player_max_energy [hipotese]: Jogador Esq - Energia maxima */
    char pad4C[0x20];
};
struct Ram_D_006C2DCC {
    struct Actor *f0; /* hero_actor_of_the_left_player: Hero actor of the left player (class 0x3b67d8); +0x7a4 = holding an object from the scenery (1 = holding, 0 = empty hands) */
    u32 f4; /* left_player_ai_pointer [hipotese]: Jogador Esq - ponteiro de IA (0 = controlado pelo jogador) */
    char pad8[0x18];
};
struct Ram_D_006C2DEC {
    char pad0[0x2C];
    u8 f2C; /* hero_on_the_field_right_side: Jogador Dir - Heroi em campo (indice 0-14 da tabela de herois) | Hero on the field (right side); 0x00 = Superman; 0x01 = Martian Manhunter; 0x02 = Batman; 0x03 = Wonder Woman; 0x04 = Flash; 0x05 = Green Lantern (John Stewart); 0x06 = Zatanna; 0x07 = Green Lantern (Kyle Rayner); 0x08 = Green Lantern (Hal Jordan); 0x09 = Green Arrow; 0x0a = Aquaman; 0x0b = Hawkgirl; 0x0c = Huntress */
    char pad2D[0x3];
    u8 f30; /* right_player_hero_level: Jogador Dir - Nivel REAL do heroi em campo (copia em 0x6C2E1D); o jogo usa este ao subir de nivel */
    char pad31[0x1];
    u8 f32; /* right_player_super_meter: Jogador Dir - Barra de super (0..100) */
    char pad33[0x5];
    f32 f38; /* right_player_health: Jogador Dir - Vida */
    f32 f3C; /* right_player_max_health [hipotese]: Jogador Dir - Vida maxima */
    f32 f40; /* right_player_shown_health [hipotese]: Jogador Dir - Vida exibida na barra */
    char pad44[0x2C];
    f32 f70; /* right_player_energy: Jogador Dir - Energia */
    f32 f74; /* right_player_max_energy [hipotese]: Jogador Dir - Energia maxima */
    char pad78[0x20];
};
#pragma pack(1)
struct Ram_D_006C3465 {
    char pad0[0x37];
    f32 f37; /* left_hero_ai_range: IA do heroi da esquerda - distancia/alcance do modo (72 neutro, 96 atacar, 48 seguir) */
    u32 f3B; /* left_hero_ai_mode: IA do heroi da esquerda - modo (0 = neutro, 1 = atacar, 2 = seguir) */
    char pad3F[0xC1];
};
#pragma pack()
#pragma pack(1)
struct Ram_D_006C3665 {
    char pad0[0x33];
    f32 f33; /* right_hero_ai_range: IA do heroi da direita - distancia/alcance do modo (72 neutro, 96 atacar, 48 seguir) */
    u32 f37; /* right_hero_ai_mode: IA do heroi da direita - modo (0 = neutro, 1 = atacar, 2 = seguir) */
    char pad3B[0xC5];
};
#pragma pack()
extern char D_0039FFE0[];
extern void *D_003A4D00[4]; /* deduzido */
extern char D_003A51E8[];
extern void *D_003A51F8[6]; /* deduzido */
extern void *D_003A5390[48]; /* deduzido */
extern struct Ram_D_003A5450 D_003A5450; /* story_progress_word_1 e mais 2 campo(s) */
extern struct Ram_D_003A5460 D_003A5460; /* last_stage_completed_text */
extern struct Ram_D_003A5470 D_003A5470; /* story_section */
extern char D_003A5480[];
extern void *D_003A5490[6]; /* deduzido */
extern void *D_003A54A8[4]; /* deduzido */
extern void *D_003A54B8[4]; /* deduzido */
extern void *D_003A54C8[4]; /* deduzido */
extern void *D_003A54D8[4]; /* deduzido */
extern void *D_003A55A8[76]; /* deduzido */
extern void *D_003A56D8[10]; /* deduzido */
extern void *D_003A5700[10]; /* deduzido */
extern void *D_003A5728[10]; /* deduzido */
extern f32 D_003A5750[8]; /* deduzido */
extern char D_003A5770[];
extern f32 D_003A59F0[12]; /* deduzido */
extern s16 D_003A5A88[68]; /* deduzido */
extern s16 D_003A5B10[8]; /* deduzido */
extern int D_003A5B20[];
extern f32 D_003A5CD0[4]; /* deduzido */
extern struct Ram_D_003A5CE0 D_003A5CE0; /* superman_locked e mais 7 campo(s) */
extern unsigned char D_003A5CF4[]; /* superman_power_0_rank; +0x2 superman_power_0_boost_slot_1_quality; +0x4 superman_power_0_boost_slot_2_quality; +0x6 superman_power_0_boost_slot_3_quality; +0x8 superman_power_0_boost_slot_4_quality; +0xA superman_power_0_boost_slot_5_quality; +0xB superman_power_1_rank; +0xD superman_power_1_boost_slot_1_quality; +0xF superman_power_1_boost_slot_2_quality; +0x11 superman_power_1_boost_slot_3_quality; +0x13 superman_power_1_boost_slot_4_quality; +0x15 superman_power_1_boost_slot_5_quality; +0x16 superman_power_2_rank; +0x18 superman_power_2_boost_slot_1_quality; +0x1A superman_power_2_boost_slot_2_quality; +0x1C superman_power_2_boost_slot_3_quality; +0x1E superman_power_2_boost_slot_4_quality; +0x20 superman_power_2_boost_slot_5_quality; +0x21 superman_power_3_rank; +0x23 superman_power_3_boost_slot_1_quality; +0x25 superman_power_3_boost_slot_2_quality; +0x27 superman_power_3_boost_slot_3_quality; +0x29 superman_power_3_boost_slot_4_quality; +0x2B superman_power_3_boost_slot_5_quality; +0x2C superman_power_4_rank; +0x2E superman_power_4_boost_slot_1_quality; +0x30 superman_power_4_boost_slot_2_quality; +0x32 superman_power_4_boost_slot_3_quality; +0x34 superman_power_4_boost_slot_4_quality; +0x36 superman_power_4_boost_slot_5_quality; +0x37 superman_power_5_rank; +0x39 superman_power_5_boost_slot_1_quality; +0x3B superman_power_5_boost_slot_2_quality; +0x3D superman_power_5_boost_slot_3_quality; +0x3F superman_power_5_boost_slot_4_quality; +0x41 superman_power_5_boost_slot_5_quality; +0x42 superman_power_6_rank; +0x44 superman_power_6_boost_slot_1_quality; +0x46 superman_power_6_boost_slot_2_quality; +0x48 superman_power_6_boost_slot_3_quality; +0x4A superman_power_6_boost_slot_4_quality; +0x4C superman_power_6_boost_slot_5_quality; +0x4D superman_power_7_rank; +0x4F superman_power_7_boost_slot_1_quality; +0x51 superman_power_7_boost_slot_2_quality; +0x53 superman_power_7_boost_slot_3_quality; +0x55 superman_power_7_boost_slot_4_quality; +0x57 superman_power_7_boost_slot_5_quality; +0x58 superman_power_8_rank; +0x5A superman_power_8_boost_slot_1_quality; +0x5C superman_power_8_boost_slot_2_quality; +0x5E superman_power_8_boost_slot_3_quality; +0x60 superman_power_8_boost_slot_4_quality; +0x62 superman_power_8_boost_slot_5_quality; +0x64 martian_manhunter_locked; +0x65 martian_manhunter_skins; +0x66 martian_manhunter_newest_skin; +0x67 martian_manhunter_level; +0x68 martian_manhunter_power_points; +0x6C martian_manhunter_xp_current; +0x70 martian_manhunter_xp_to_next_level; +0x74 martian_manhunter_xp_total; +0x78 martian_manhunter_power_0_rank; +0x83 martian_manhunter_power_1_rank; +0x8E martian_manhunter_power_2_rank; +0x99 martian_manhunter_power_3_rank; +0xA4 martian_manhunter_power_4_rank; +0xAF martian_manhunter_power_5_rank; +0xBA martian_manhunter_power_6_rank; +0xC5 martian_manhunter_power_7_rank; +0xD0 martian_manhunter_power_8_rank; +0xDC batman_locked; +0xDD batman_skins; +0xDE batman_newest_skin; +0xDF batman_level; +0xE0 batman_power_points; +0xE4 batman_xp_current; +0xE8 batman_xp_to_next_level; +0xEC batman_xp_total; +0xF0 batman_power_0_rank; +0xFB batman_power_1_rank; +0x106 batman_power_2_rank; +0x111 batman_power_3_rank; +0x11C batman_power_4_rank; +0x127 batman_power_5_rank; +0x132 batman_power_6_rank; +0x13D batman_power_7_rank; +0x148 batman_power_8_rank; +0x154 wonder_woman_locked; +0x155 wonder_woman_skins; +0x156 wonder_woman_newest_skin; +0x157 wonder_woman_level; +0x158 wonder_woman_power_points; +0x15C wonder_woman_xp_current; +0x160 wonder_woman_xp_to_next_level; +0x164 wonder_woman_xp_total; +0x168 wonder_woman_power_0_rank; +0x173 wonder_woman_power_1_rank; +0x17E wonder_woman_power_2_rank; +0x189 wonder_woman_power_3_rank; +0x194 wonder_woman_power_4_rank; +0x19F wonder_woman_power_5_rank; +0x1AA wonder_woman_power_6_rank; +0x1B5 wonder_woman_power_7_rank; +0x1C0 wonder_woman_power_8_rank; +0x1CC flash_locked; +0x1CD flash_skins; +0x1CE flash_newest_skin; +0x1CF flash_level; +0x1D0 flash_power_points; +0x1D4 flash_xp_current; +0x1D8 flash_xp_to_next_level; +0x1DC flash_xp_total; +0x1E0 flash_power_0_rank; +0x1EB flash_power_1_rank; +0x1F6 flash_power_2_rank; +0x201 flash_power_3_rank; +0x20C flash_power_4_rank; +0x217 flash_power_5_rank; +0x222 flash_power_6_rank; +0x22D flash_power_7_rank; +0x238 flash_power_8_rank; +0x244 green_lantern_locked; +0x245 green_lantern_skins; +0x246 green_lantern_newest_skin; +0x247 green_lantern_john_stewart_level; +0x248 green_lantern_john_stewart_power_points; +0x24C green_lantern_xp_current; +0x250 green_lantern_xp_to_next_level; +0x254 green_lantern_xp_total; +0x258 green_lantern_john_stewart_power_0_rank; +0x263 green_lantern_john_stewart_power_1_rank; +0x26E green_lantern_john_stewart_power_2_rank; +0x279 green_lantern_john_stewart_power_3_rank; +0x284 green_lantern_john_stewart_power_4_rank; +0x28F green_lantern_john_stewart_power_5_rank; +0x29A green_lantern_john_stewart_power_6_rank; +0x2A5 green_lantern_john_stewart_power_7_rank; +0x2B0 green_lantern_john_stewart_power_8_rank; +0x2BC zatanna_locked; +0x2BD zatanna_skins; +0x2BE zatanna_newest_skin; +0x2BF zatanna_level; +0x2C0 zatanna_power_points; +0x2C4 zatanna_xp_current; +0x2C8 zatanna_xp_to_next_level; +0x2CC zatanna_xp_total; +0x2D0 zatanna_power_0_rank; +0x2DB zatanna_power_1_rank; +0x2E6 zatanna_power_2_rank; +0x2F1 zatanna_power_3_rank; +0x2FC zatanna_power_4_rank; +0x307 zatanna_power_5_rank; +0x312 zatanna_power_6_rank; +0x31D zatanna_power_7_rank; +0x328 zatanna_power_8_rank; +0x334 green_lantern_kyle_rayner_locked; +0x335 green_lantern_kyle_rayner_skins; +0x336 green_lantern_kyle_rayner_newest_skin; +0x337 green_lantern_kyle_rayner_level; +0x338 green_lantern_kyle_rayner_power_points; +0x33C green_lantern_kyle_rayner_xp_current; +0x340 green_lantern_kyle_rayner_xp_to_next_level; +0x344 green_lantern_kyle_rayner_xp_total; +0x348 green_lantern_kyle_rayner_power_0_rank [hipotese]; +0x353 green_lantern_kyle_rayner_power_1_rank [hipotese]; +0x35E green_lantern_kyle_rayner_power_2_rank [hipotese]; +0x369 green_lantern_kyle_rayner_power_3_rank [hipotese]; +0x374 green_lantern_kyle_rayner_power_4_rank [hipotese]; +0x37F green_lantern_kyle_rayner_power_5_rank; +0x38A green_lantern_kyle_rayner_power_6_rank; +0x395 green_lantern_kyle_rayner_power_7_rank; +0x3A0 green_lantern_kyle_rayner_power_8_rank; +0x3AC green_lantern_hal_jordan_locked; +0x3AD green_lantern_hal_jordan_skins; +0x3AE green_lantern_hal_jordan_newest_skin; +0x3AF green_lantern_hal_jordan_level; +0x3B0 green_lantern_hal_jordan_power_points; +0x3B4 green_lantern_hal_jordan_xp_current; +0x3B8 green_lantern_hal_jordan_xp_to_next_level; +0x3BC green_lantern_hal_jordan_xp_total; +0x3C0 green_lantern_hal_jordan_power_0_rank [hipotese]; +0x3CB green_lantern_hal_jordan_power_1_rank [hipotese]; +0x3D6 green_lantern_hal_jordan_power_2_rank [hipotese]; +0x3E1 green_lantern_hal_jordan_power_3_rank [hipotese]; +0x3EC green_lantern_hal_jordan_power_4_rank [hipotese]; +0x3F7 green_lantern_hal_jordan_power_5_rank; +0x402 green_lantern_hal_jordan_power_6_rank; +0x40D green_lantern_hal_jordan_power_7_rank; +0x418 green_lantern_hal_jordan_power_8_rank; +0x424 green_arrow_locked; +0x425 green_arrow_skins; +0x426 green_arrow_newest_skin */
extern struct Ram_D_003A611B D_003A611B; /* green_arrow_level e mais 77 campo(s) */
extern struct S__FUN_00110da8 D_003A63E8; /* unlockables_shop_martian_manhunter_true_form_skin; +0x1 unlockables_shop_flash_jay_garrick_skin; +0x2 unlockables_shop_green_lantern_retro_skin; +0x3 unlockables_shop_zatanna_classic_blue_skin; +0x4 unlockables_shop_aquaman; +0x5 unlockables_shop_martian_manhunter_modern_look_skin; +0x6 unlockables_shop_green_lantern_bald_skin; +0x7 unlockables_shop_superman_recovery_suit_skin; +0x8 unlockables_shop_zatanna_identity_crisis_skin; +0x9 unlockables_shop_wonder_woman_toga_skin; +0xA unlockables_shop_flash_wally_west_skin; +0xB unlockables_shop_huntress; +0xC unlockables_shop_green_lantern_kyle_rayner; +0xD unlockables_shop_batman_classic_blue_skin; +0xE unlockables_shop_wonder_woman_biker_style_skin; +0xF unlockables_shop_superman_earth_2_skin; +0x10 unlockables_shop_hawkgirl; +0x11 unlockables_shop_batman_infiltration_suit_skin; +0x12 unlockables_shop_green_arrow; +0x13 unlockables_shop_green_lantern_hal_jordan; +0x14 unlockables_shop_superman_kandor_skin */
extern void *D_003A6400[8]; /* deduzido */
extern void *D_003A6420[8]; /* deduzido */
extern void *D_003A6440[8]; /* deduzido */
extern void *D_003A65C0[18]; /* deduzido */
extern s16 D_003A6628[8]; /* deduzido */
extern void *D_003A6638[108]; /* deduzido */
extern void *D_003A67E8[16]; /* deduzido */
extern void *D_003A6828[9]; /* deduzido */
extern void *D_003A684C[7]; /* deduzido */
extern void *D_003A6868[16]; /* deduzido */
extern void *D_003A68A8[16]; /* deduzido */
extern void *D_003A68E8[22]; /* deduzido */
extern int *D_003A9BE0[];
extern struct R__FUN_001c0478 D_003A9C20[];
extern void *D_003A9D88[8]; /* deduzido */
extern void *D_003A9DA8[16]; /* deduzido */
extern void *D_003A9DE8[6]; /* deduzido */
extern f32 D_003A9E10[4]; /* deduzido */
extern void *D_003A9E20[6]; /* deduzido */
extern void *D_003A9E38[4]; /* deduzido */
extern void *D_003A9E58[6]; /* deduzido */
extern void *D_003A9E70[6]; /* deduzido */
extern void *D_003A9E88[6]; /* deduzido */
extern void *D_003A9EA0[6]; /* deduzido */
extern void *D_003A9EC8[10]; /* deduzido */
extern void *D_003A9EF0[4]; /* deduzido */
extern s16 D_003A9F48[12]; /* deduzido */
extern void *D_003A9F60[16]; /* deduzido */
extern char D_003AA428[];
extern f32 D_003AA4B0[8]; /* deduzido */
extern void *D_003AA670[4]; /* deduzido */
extern void *D_003AED80[16]; /* deduzido */
extern void *D_003B0AE8[2]; /* deduzido */
extern void *D_003B0AF0[2]; /* deduzido */
extern void *D_003B0AF8[2]; /* deduzido */
extern void *D_003B0B00[2]; /* deduzido */
extern void *D_003B0B08[2]; /* deduzido */
extern void *D_003B0B10[2]; /* deduzido */
extern void *D_003B0B18[2]; /* deduzido */
extern void *D_003B0B20[2]; /* deduzido */
extern void *D_003B0B28[2]; /* deduzido */
extern void *D_003B0B30[2]; /* deduzido */
extern void *D_003B0B38[2]; /* deduzido */
extern void *D_003B0B40[2]; /* deduzido */
extern void *D_003B0B48[2]; /* deduzido */
extern void *D_003B0B50[2]; /* deduzido */
extern void *D_003B0B58[2]; /* deduzido */
extern void *D_003B0B60[2]; /* deduzido */
extern void *D_003B0B68[2]; /* deduzido */
extern void *D_003B0B70[2]; /* deduzido */
extern void *D_003B0B78[2]; /* deduzido */
extern void *D_003B0B80[2]; /* deduzido */
extern void *D_003B0B88[2]; /* deduzido */
extern void *D_003B0B90[2]; /* deduzido */
extern void *D_003B0B98[2]; /* deduzido */
extern void *D_003B0BA0[2]; /* deduzido */
extern void *D_003B0BA8[2]; /* deduzido */
extern void *D_003B0BB0[2]; /* deduzido */
extern void *D_003B0BB8[2]; /* deduzido */
extern void *D_003B0BC0[2]; /* deduzido */
extern void *D_003B0BC8[2]; /* deduzido */
extern void *D_003B0BD0[2]; /* deduzido */
extern void *D_003B0BD8[2]; /* deduzido */
extern void *D_003B0BE0[2]; /* deduzido */
extern void *D_003B0BE8[2]; /* deduzido */
extern void *D_003B0BF0[2]; /* deduzido */
extern void *D_003B0BF8[2]; /* deduzido */
extern void *D_003B0C00[2]; /* deduzido */
extern void *D_003B0C08[2]; /* deduzido */
extern void *D_003B0C10[2]; /* deduzido */
extern void *D_003B0C18[2]; /* deduzido */
extern void *D_003B0C20[2]; /* deduzido */
extern void *D_003B0C28[2]; /* deduzido */
extern void *D_003B0C30[2]; /* deduzido */
extern void *D_003B0C38[2]; /* deduzido */
extern void *D_003B0C40[2]; /* deduzido */
extern void *D_003B0C48[2]; /* deduzido */
extern void *D_003B0C50[2]; /* deduzido */
extern void *D_003B0C58[2]; /* deduzido */
extern void *D_003B0C60[2]; /* deduzido */
extern void *D_003B0C68[2]; /* deduzido */
extern void *D_003B0C70[2]; /* deduzido */
extern void *D_003B0C78[2]; /* deduzido */
extern void *D_003B0C80[2]; /* deduzido */
extern void *D_003B0C88[2]; /* deduzido */
extern void *D_003B0C90[2]; /* deduzido */
extern void *D_003B0C98[2]; /* deduzido */
extern void *D_003B0CA0[2]; /* deduzido */
extern void *D_003B0CA8[2]; /* deduzido */
extern void *D_003B0CB0[2]; /* deduzido */
extern void *D_003B0CB8[2]; /* deduzido */
extern void *D_003B0CC0[2]; /* deduzido */
extern void *D_003B0CC8[2]; /* deduzido */
extern void *D_003B0CD0[2]; /* deduzido */
extern void *D_003B0CD8[2]; /* deduzido */
extern void *D_003B0CE0[2]; /* deduzido */
extern void *D_003B0CE8[2]; /* deduzido */
extern void *D_003B0CF0[2]; /* deduzido */
extern void *D_003B0CF8[2]; /* deduzido */
extern void *D_003B0D00[2]; /* deduzido */
extern void *D_003B0D08[2]; /* deduzido */
extern void *D_003B0D10[2]; /* deduzido */
extern void *D_003B0D18[2]; /* deduzido */
extern void *D_003B0D20[2]; /* deduzido */
extern void *D_003B0D28[2]; /* deduzido */
extern void *D_003B0D30[2]; /* deduzido */
extern void *D_003B0D38[2]; /* deduzido */
extern void *D_003B0D40[2]; /* deduzido */
extern void *D_003B0D48[2]; /* deduzido */
extern void *D_003B0D50[2]; /* deduzido */
extern void *D_003B0D58[2]; /* deduzido */
extern void *D_003B0D60[2]; /* deduzido */
extern void *D_003B0D68[2]; /* deduzido */
extern void *D_003B0D70[2]; /* deduzido */
extern void *D_003B0D78[2]; /* deduzido */
extern void *D_003B0D80[2]; /* deduzido */
extern void *D_003B0D88[2]; /* deduzido */
extern void *D_003B0D90[2]; /* deduzido */
extern void *D_003B0D98[2]; /* deduzido */
extern void *D_003B0DA0[2]; /* deduzido */
extern void *D_003B0DA8[2]; /* deduzido */
extern void *D_003B0DB0[2]; /* deduzido */
extern void *D_003B0DB8[2]; /* deduzido */
extern void *D_003B0DC0[2]; /* deduzido */
extern void *D_003B0DC8[2]; /* deduzido */
extern void *D_003B0DD0[2]; /* deduzido */
extern void *D_003B0DD8[2]; /* deduzido */
extern void *D_003B0DE0[2]; /* deduzido */
extern void *D_003B0DE8[2]; /* deduzido */
extern void *D_003B0DF0[2]; /* deduzido */
extern void *D_003B0DF8[2]; /* deduzido */
extern void *D_003B0E00[2]; /* deduzido */
extern void *D_003B0E08[2]; /* deduzido */
extern void *D_003B0E10[2]; /* deduzido */
extern void *D_003B0E18[2]; /* deduzido */
extern void *D_003B0E20[2]; /* deduzido */
extern void *D_003B0E28[2]; /* deduzido */
extern void *D_003B0E30[2]; /* deduzido */
extern void *D_003B0E38[2]; /* deduzido */
extern void *D_003B0E40[2]; /* deduzido */
extern void *D_003B0E48[2]; /* deduzido */
extern void *D_003B0E50[2]; /* deduzido */
extern void *D_003B0E58[2]; /* deduzido */
extern void *D_003B0E60[2]; /* deduzido */
extern void *D_003B0E68[2]; /* deduzido */
extern void *D_003B0E70[2]; /* deduzido */
extern void *D_003B0E78[2]; /* deduzido */
extern void *D_003B0E80[2]; /* deduzido */
extern void *D_003B0E88[2]; /* deduzido */
extern void *D_003B0E90[2]; /* deduzido */
extern void *D_003B0E98[2]; /* deduzido */
extern void *D_003B0EA0[2]; /* deduzido */
extern void *D_003B0EA8[2]; /* deduzido */
extern void *D_003B0EB0[2]; /* deduzido */
extern void *D_003B0EB8[2]; /* deduzido */
extern void *D_003B0EC0[2]; /* deduzido */
extern void *D_003B0EC8[2]; /* deduzido */
extern void *D_003B0ED0[2]; /* deduzido */
extern void *D_003B0ED8[4]; /* deduzido */
extern void *D_003B17BC[7]; /* deduzido */
extern void (*D_003B1948[6])(); /* deduzido */
extern char D_003B1AD0[];
extern void (*D_003B1B00[14])(); /* deduzido */
extern char D_003B1B38[];
extern char D_003B1BF0[];
extern char D_003B1CA8[];
extern char D_003B1D60[];
extern char D_003B1E18[];
extern char D_003B1ED0[];
extern char D_003B1F88[];
extern char D_003B2040[];
extern char D_003B20F8[];
extern void (*D_003B21B0[46])(); /* deduzido */
extern char D_003B2268[];
extern char D_003B2320[];
extern void (*D_003B23D8[46])(); /* deduzido */
extern char D_003B2490[];
extern char D_003B2548[];
extern char D_003B2600[];
extern char D_003B26B8[];
extern char D_003B2770[];
extern char D_003B2828[];
extern char D_003B28E0[];
extern void (*D_003B2998[46])(); /* deduzido */
extern char D_003B2A50[];
extern void (*D_003B2B08[46])(); /* deduzido */
extern char D_003B2BC0[];
extern char D_003B2C78[];
extern void (*D_003B2D30[46])(); /* deduzido */
extern char D_003B2DE8[];
extern char D_003B2EA0[];
extern void (*D_003B2F58[6])(); /* deduzido */
extern char D_003B2F70[];
extern char D_003B3028[];
extern char D_003B30E0[];
extern char D_003B3198[];
extern char D_003B3250[];
extern char D_003B3308[];
extern char D_003B33C0[];
extern char D_003B3478[];
extern char D_003B3530[];
extern char D_003B35E8[];
extern char D_003B36A0[];
extern char D_003B3758[];
extern char D_003B3810[];
extern char D_003B38C8[];
extern char D_003B3980[];
extern char D_003B3A38[];
extern char D_003B3AF0[];
extern char D_003B3BA8[];
extern char D_003B3C60[];
extern char D_003B3D18[];
extern char D_003B3DD0[];
extern char D_003B3E88[];
extern char D_003B3FD0[];
extern char D_003B4180[];
extern char D_003B4238[];
extern char D_003B42F0[];
extern char D_003B43A8[];
extern char D_003B4460[];
extern char D_003B4518[];
extern char D_003B45D0[];
extern char D_003B4688[];
extern char D_003B4740[];
extern char D_003B47F8[];
extern char D_003B48B0[];
extern char D_003B4968[];
extern char D_003B4A20[];
extern void (*D_003B4AD8[46])(); /* deduzido */
extern char D_003B4B90[];
extern void (*D_003B4C48[46])(); /* deduzido */
extern char D_003B4D00[];
extern char D_003B4DB8[];
extern char D_003B4E70[];
extern char D_003B4F38[];
extern void (*D_003B4FF0[46])(); /* deduzido */
extern void (*D_003B50A8[46])(); /* deduzido */
extern void (*D_003B5160[46])(); /* deduzido */
extern void (*D_003B5218[46])(); /* deduzido */
extern char D_003B52D0[];
extern void (*D_003B5388[46])(); /* deduzido */
extern char D_003B5440[];
extern char D_003B54F8[];
extern char D_003B55B0[];
extern char D_003B5668[];
extern char D_003B5720[];
extern char D_003B57D8[];
extern char D_003B57F0[];
extern char D_003B5808[];
extern char D_003B5F38[];
extern void (*D_003B6078[6])(); /* deduzido */
extern void (*D_003B6090[6])(); /* deduzido */
extern void (*D_003B60A8[6])(); /* deduzido */
extern void (*D_003B60C0[6])(); /* deduzido */
extern void (*D_003B60D8[6])(); /* deduzido */
extern char D_003B60F0[];
extern char D_003B6118[];
extern char D_003B6250[];
extern char D_003B6278[];
extern void (*D_003B6290[6])(); /* deduzido */
extern char D_003B62A8[];
extern char D_003B6348[];
extern char D_003B6408[];
extern char D_003B64C8[];
extern char D_003B6580[];
extern char D_003B6620[];
extern char D_003B66C0[];
extern void (*D_003B66E0[8])(); /* deduzido */
extern char D_003B6700[];
extern char D_003B6728[];
extern char D_003B69C0[];
extern char D_003B69F8[];
extern char D_003B6A30[];
extern char D_003B6AB8[];
extern char D_003B6B38[];
extern char D_003B6BA8[];
extern char D_003B6C28[];
extern char D_003B6CD0[];
extern char D_003B6D48[];
extern char D_003B6DF8[];
extern char D_003B6E60[];
extern char D_003B6EB0[];
extern char D_003B7020[];
extern char D_003B7038[];
extern char D_003B7050[];
extern char D_003B7068[];
extern char D_003B70B8[];
extern char D_003B7108[];
extern char D_003B7150[];
extern char D_003B71C0[];
extern char D_003B7200[];
extern void (*D_003B74A0[6])(); /* deduzido */
extern void (*D_003B74B8[6])(); /* deduzido */
extern void (*D_003B74D0[6])(); /* deduzido */
extern char D_003B74E8[];
extern char D_003B7518[];
extern char D_003B7548[];
extern char D_003B7578[];
extern char D_003B7938[];
extern void (*D_003B7C18[16])(); /* deduzido */
extern char D_003B7C58[];
extern char D_003B7C90[];
extern char D_003B7CC8[];
extern char D_003B7D00[];
extern char D_003B7D38[];
extern char D_003B7D70[];
extern char D_003B7DA8[];
extern char D_003B7DE0[];
extern char D_003B7E58[];
extern void (*D_003B7E90[14])(); /* deduzido */
extern char D_003B7EC8[];
extern char D_003B7F00[];
extern void (*D_003B7F38[16])(); /* deduzido */
extern void (*D_003B7F78[16])(); /* deduzido */
extern char D_003B7FB8[];
extern void (*D_003B7FF0[14])(); /* deduzido */
extern char D_003B80C0[];
extern char D_003B8100[];
extern char D_003B8190[];
extern char D_003B81D0[];
extern char D_003B8210[];
extern char D_003B8250[];
extern char D_003B8268[];
extern char D_003B8320[];
extern char D_003B83D8[];
extern void (*D_003B8490[46])(); /* deduzido */
extern char D_003B8548[];
extern void (*D_003B8608[46])(); /* deduzido */
extern char D_003B86C0[];
extern char D_003B8778[];
extern void (*D_003B89A0[46])(); /* deduzido */
extern char D_003B8A58[];
extern void (*D_003B8B10[46])(); /* deduzido */
extern char D_003B8BC8[];
extern char D_003B8C80[];
extern char D_003B8D38[];
extern char D_003B8EA8[];
extern char D_003B8EC8[];
extern char D_003B8EE8[];
extern void (*D_003B8F00[20])(); /* deduzido */
extern char D_003B8F50[];
extern void (*D_003B8FA8[18])(); /* deduzido */
extern char D_003B8FF0[];
extern char D_003B9048[];
extern char D_003B9088[];
extern void (*D_003B90E0[16])(); /* deduzido */
extern char D_003B9120[];
extern char D_003B9178[];
extern char D_003B91B8[];
extern void (*D_003B9210[16])(); /* deduzido */
extern char D_003B9250[];
extern void (*D_003B92A8[16])(); /* deduzido */
extern void (*D_003B94B0[18])(); /* deduzido */
extern void (*D_003B9550[16])(); /* deduzido */
extern void (*D_003B95E8[16])(); /* deduzido */
extern void (*D_003B9680[16])(); /* deduzido */
extern void (*D_003B9718[16])(); /* deduzido */
extern void (*D_003B97B0[16])(); /* deduzido */
extern void (*D_003B9848[16])(); /* deduzido */
extern void (*D_003B98E0[16])(); /* deduzido */
extern void (*D_003B9978[16])(); /* deduzido */
extern char D_003B9A10[];
extern void (*D_003B9C18[16])(); /* deduzido */
extern char D_003B9CB0[];
extern char D_003B9D48[];
extern void (*D_003B9DE0[16])(); /* deduzido */
extern void (*D_003B9E78[16])(); /* deduzido */
extern char D_003B9F10[];
extern char D_003B9FA8[];
extern void (*D_003BA1B0[16])(); /* deduzido */
extern void (*D_003BA248[16])(); /* deduzido */
extern void (*D_003BA2E0[16])(); /* deduzido */
extern void (*D_003BA378[16])(); /* deduzido */
extern void (*D_003BA410[16])(); /* deduzido */
extern char D_003BA4A8[];
extern void (*D_003BA540[16])(); /* deduzido */
extern void (*D_003BA5D8[16])(); /* deduzido */
extern void (*D_003BA670[16])(); /* deduzido */
extern char D_003BA708[];
extern void (*D_003BA7A0[16])(); /* deduzido */
extern void (*D_003BA838[16])(); /* deduzido */
extern void (*D_003BAA48[16])(); /* deduzido */
extern char D_003BAAE0[];
extern char D_003BAB78[];
extern void (*D_003BAC10[16])(); /* deduzido */
extern void (*D_003BACA8[18])(); /* deduzido */
extern char D_003BAD48[];
extern void (*D_003BADE0[16])(); /* deduzido */
extern void (*D_003BAE78[16])(); /* deduzido */
extern void (*D_003BAF10[16])(); /* deduzido */
extern void (*D_003BAFA8[16])(); /* deduzido */
extern void (*D_003BB040[16])(); /* deduzido */
extern char D_003BB0D8[];
extern void (*D_003BB170[16])(); /* deduzido */
extern void (*D_003BB208[16])(); /* deduzido */
extern char D_003BB2A0[];
extern void (*D_003BB338[16])(); /* deduzido */
extern char D_003BB3D0[];
extern char D_003BB468[];
extern void (*D_003BB500[16])(); /* deduzido */
extern void (*D_003BB598[16])(); /* deduzido */
extern void (*D_003BB630[16])(); /* deduzido */
extern void (*D_003BB6C8[16])(); /* deduzido */
extern void (*D_003BB760[16])(); /* deduzido */
extern void (*D_003BB7F8[16])(); /* deduzido */
extern char D_003BB890[];
extern void (*D_003BB928[16])(); /* deduzido */
extern char D_003BB9C0[];
extern void (*D_003BBA58[18])(); /* deduzido */
extern void (*D_003BBAA0[22])(); /* deduzido */
extern char D_003BBAF8[];
extern void (*D_003BBB38[22])(); /* deduzido */
extern void (*D_003BBB90[16])(); /* deduzido */
extern void (*D_003BBBD0[22])(); /* deduzido */
extern void (*D_003BBC28[16])(); /* deduzido */
extern void (*D_003BBC68[22])(); /* deduzido */
extern void (*D_003BBFA8[46])(); /* deduzido */
extern char D_003BC060[];
extern void (*D_003BC3F8[32])(); /* deduzido */
extern void (*D_003BC5E8[34])(); /* deduzido */
extern void (*D_003BC670[32])(); /* deduzido */
extern char D_003BC6F0[];
extern char D_003BC780[];
extern void (*D_003BC7D8[34])(); /* deduzido */
extern void (*D_003BC860[34])(); /* deduzido */
extern char D_003BC8E8[];
extern void (*D_003BD5F8[32])(); /* deduzido */
extern char D_003BD678[];
extern char D_003BD6E8[];
extern char D_003BD858[];
extern char D_003BD8E0[];
extern char D_003BD970[];
extern char D_003BDA20[];
extern char D_003BDAA0[];
extern char D_003BDB20[];
extern char D_003BDB90[];
extern char D_003BDC20[];
extern char D_003BDCC0[];
extern char D_003BDD88[];
extern char D_003BDDF8[];
extern char D_003BDE80[];
extern char D_003BDEE8[];
extern char D_003BDF60[];
extern char D_003BDFB8[];
extern char D_003BE030[];
extern char D_003BE098[];
extern char D_003BE130[];
extern char D_003BE1F0[];
extern void (*D_003BEC68[16])(); /* deduzido */
extern void (*D_003BECA8[16])(); /* deduzido */
extern void (*D_003BECE8[16])(); /* deduzido */
extern void (*D_003BED28[16])(); /* deduzido */
extern void (*D_003BED68[16])(); /* deduzido */
extern void (*D_003BEDA8[16])(); /* deduzido */
extern void (*D_003BEDE8[16])(); /* deduzido */
extern void (*D_003BEE28[16])(); /* deduzido */
extern void (*D_003BEE68[16])(); /* deduzido */
extern void (*D_003BEEA8[16])(); /* deduzido */
extern void (*D_003BEEE8[16])(); /* deduzido */
extern void (*D_003BEF28[16])(); /* deduzido */
extern void (*D_003BEF68[16])(); /* deduzido */
extern void (*D_003BEFA8[16])(); /* deduzido */
extern void (*D_003BEFE8[16])(); /* deduzido */
extern char D_003BF028[];
extern void (*D_003BF068[16])(); /* deduzido */
extern void (*D_003BF0A8[16])(); /* deduzido */
extern void (*D_003BF0E8[16])(); /* deduzido */
extern void (*D_003BF128[16])(); /* deduzido */
extern char D_003BF168[];
extern void (*D_003BF1A8[16])(); /* deduzido */
extern char D_003BF1E8[];
extern char D_003BF228[];
extern char D_003BF268[];
extern char D_003BF2A8[];
extern char D_003BF2E8[];
extern void (*D_003BF328[16])(); /* deduzido */
extern void (*D_003BF368[16])(); /* deduzido */
extern void (*D_003BF3A8[16])(); /* deduzido */
extern char D_003BF3E8[];
extern void (*D_003BF428[16])(); /* deduzido */
extern void (*D_003BF468[16])(); /* deduzido */
extern void (*D_003BF4A8[16])(); /* deduzido */
extern char D_003BF4E8[];
extern char D_003BF528[];
extern void (*D_003BF568[16])(); /* deduzido */
extern char D_003BF5A8[];
extern char D_003BF5E8[];
extern void (*D_003BF628[16])(); /* deduzido */
extern char D_003BF668[];
extern void (*D_003BF6A8[16])(); /* deduzido */
extern char D_003BF6E8[];
extern char D_003BF728[];
extern void (*D_003BF768[16])(); /* deduzido */
extern void (*D_003C04C0[94])(); /* deduzido */
extern void (*D_003C2068[10])(); /* deduzido */
extern void (*D_003C2090[10])(); /* deduzido */
extern char D_003C20B8[];
extern void (*D_003C2B08[10])(); /* deduzido */
extern char D_003C2CA0[];
extern void (*D_003C2F80[34])(); /* deduzido */
extern void (*D_003C3008[32])(); /* deduzido */
extern char D_003C3088[];
extern void (*D_003C3138[32])(); /* deduzido */
extern void (*D_003C31B8[32])(); /* deduzido */
extern void (*D_003C3238[32])(); /* deduzido */
extern void (*D_003C32B8[28])(); /* deduzido */
extern char D_003C3328[];
extern void (*D_003C33B8[36])(); /* deduzido */
extern char D_003C3448[];
extern char D_003C34E8[];
extern void (*D_003C35B0[28])(); /* deduzido */
extern char D_003C3620[];
extern char D_003C36A8[];
extern char D_003C3710[];
extern char D_003C3788[];
extern char D_003C3DA0[];
extern char D_003C3E20[];
extern char D_003C5320[];
extern char D_003C5358[];
extern void (*D_003C5390[14])(); /* deduzido */
extern void (*D_003C5538[14])(); /* deduzido */
extern void (*D_003C5570[14])(); /* deduzido */
extern void (*D_003C55A8[14])(); /* deduzido */
extern void (*D_003C5750[16])(); /* deduzido */
extern void (*D_003C5790[14])(); /* deduzido */
extern void (*D_003C57C8[14])(); /* deduzido */
extern void (*D_003C5800[14])(); /* deduzido */
extern void (*D_003C5838[14])(); /* deduzido */
extern void (*D_003C5870[14])(); /* deduzido */
extern void (*D_003C58A8[14])(); /* deduzido */
extern char D_003C5A88[];
extern void (*D_003C5AC0[16])(); /* deduzido */
extern void (*D_003C5B00[12])(); /* deduzido */
extern void (*D_003C5B30[12])(); /* deduzido */
extern void (*D_003C5B60[12])(); /* deduzido */
extern void (*D_003C5B90[12])(); /* deduzido */
extern void (*D_003C5BC0[12])(); /* deduzido */
extern char D_003C5BF0[];
extern char D_003C5C28[];
extern char D_003C5C60[];
extern char D_003C5C98[];
extern char D_003C5CD0[];
extern char D_003C5FE8[];
extern void (*D_003C6530[46])(); /* deduzido */
extern void (*D_003C65E8[16])(); /* deduzido */
extern void (*D_003C6628[12])(); /* deduzido */
extern void (*D_003C6658[12])(); /* deduzido */
extern void (*D_003C6688[12])(); /* deduzido */
extern void (*D_003C66B8[12])(); /* deduzido */
extern void (*D_003C66E8[12])(); /* deduzido */
extern void (*D_003C6718[12])(); /* deduzido */
extern void (*D_003C6748[12])(); /* deduzido */
extern void (*D_003C6778[46])(); /* deduzido */
extern char D_003C6830[];
extern char D_003C6868[];
extern char D_003C68A0[];
extern void (*D_003C68D8[14])(); /* deduzido */
extern char D_003C6910[];
extern char D_003C6948[];
extern void (*D_003C6F48[14])(); /* deduzido */
extern char D_003C7990[];
extern char D_003C7A98[];
extern char D_003C7BA0[];
extern void (*D_003C7CA8[66])(); /* deduzido */
extern char D_003C7DB0[];
extern char D_003C7EB8[];
extern char D_003C7FC0[];
extern char D_003C80C8[];
extern char D_003C8238[]; /* deduzido */
extern char D_003C8278[];
extern char D_003C82A8[];
extern char D_003C82B8[];
extern char D_003C82D0[]; /* deduzido */
extern char D_003C8308[]; /* deduzido */
extern char D_003C8378[]; /* deduzido */
extern char D_003C8430[];
extern char D_003C8498[];
extern char D_003C84D0[];
extern char D_003C8540[]; /* deduzido */
extern char D_003C8550[]; /* deduzido */
extern char D_003C8560[]; /* deduzido */
extern char D_003C85D8[]; /* deduzido */
extern char D_003C8630[]; /* deduzido */
extern char D_003C8678[]; /* deduzido */
extern char D_003C8720[]; /* deduzido */
extern char D_003C8770[]; /* deduzido */
extern char D_003C8800[]; /* deduzido */
extern char D_003C88F8[]; /* deduzido */
extern char D_003C8928[]; /* deduzido */
extern char D_003C8988[];
extern char D_003C89F0[]; /* deduzido */
extern char D_003C8B80[]; /* deduzido */
extern char D_003C8C88[]; /* deduzido */
extern char D_003C8C98[]; /* deduzido */
extern char D_003C8CB8[]; /* deduzido */
extern char D_003C8CD8[]; /* deduzido */
extern char D_003C8CE8[]; /* deduzido */
extern char D_003C8CF8[]; /* deduzido */
extern char D_003C8D08[]; /* deduzido */
extern char D_003C8D18[]; /* deduzido */
extern char D_003C8D60[]; /* deduzido */
extern char D_003C8D90[]; /* deduzido */
extern char D_003C8DD0[]; /* deduzido */
extern char D_003C8DE0[]; /* deduzido */
extern char D_003C8DF0[]; /* deduzido */
extern char D_003C8E18[]; /* deduzido */
extern char D_003C8E58[]; /* deduzido */
extern char D_003C8E98[]; /* deduzido */
extern char D_003C8EA8[]; /* deduzido */
extern char D_003C8EB8[]; /* deduzido */
extern char D_003C8EC8[]; /* deduzido */
extern char D_003C8F08[]; /* deduzido */
extern char D_003C8FA8[]; /* deduzido */
extern char D_003C8FC8[]; /* deduzido */
extern char D_003C8FE8[]; /* deduzido */
extern char D_003C9020[]; /* deduzido */
extern char D_003C9058[]; /* deduzido */
extern char D_003C9088[]; /* deduzido */
extern char D_003C9120[]; /* deduzido */
extern char D_003C9168[]; /* deduzido */
extern char D_003C91A8[]; /* deduzido */
extern char D_003C91B8[]; /* deduzido */
extern char D_003C91F0[]; /* deduzido */
extern char D_003C9200[]; /* deduzido */
extern char D_003C9210[]; /* deduzido */
extern char D_003C9220[]; /* deduzido */
extern char D_003C9248[]; /* deduzido */
extern char D_003C9280[]; /* deduzido */
extern char D_003C92B8[]; /* deduzido */
extern char D_003C92E8[]; /* deduzido */
extern char D_003C92F8[]; /* deduzido */
extern char D_003C9308[]; /* deduzido */
extern char D_003C9318[]; /* deduzido */
extern char D_003C9328[]; /* deduzido */
extern char D_003C9338[]; /* deduzido */
extern char D_003C9348[]; /* deduzido */
extern char D_003C9358[]; /* deduzido */
extern char D_003C9368[]; /* deduzido */
extern char D_003C93C8[]; /* deduzido */
extern char D_003C93D8[]; /* deduzido */
extern char D_003C9418[]; /* deduzido */
extern char D_003C9478[]; /* deduzido */
extern char D_003C9498[]; /* deduzido */
extern char D_003C94C0[]; /* deduzido */
extern char D_003C94D0[]; /* deduzido */
extern char D_003C9520[]; /* deduzido */
extern char D_003C9560[]; /* deduzido */
extern char D_003C9570[]; /* deduzido */
extern char D_003C9598[]; /* deduzido */
extern char D_003C95C0[]; /* deduzido */
extern char D_003C95F8[]; /* deduzido */
extern char D_003C9638[]; /* deduzido */
extern char D_003C9648[]; /* deduzido */
extern char D_003C9668[]; /* deduzido */
extern char D_003C9678[]; /* deduzido */
extern char D_003C96E8[]; /* deduzido */
extern char D_003C9710[]; /* deduzido */
extern char D_003C9728[]; /* deduzido */
extern char D_003C9740[]; /* deduzido */
extern char D_003C9750[];
extern char D_003C9830[]; /* deduzido */
extern char D_003C9870[]; /* deduzido */
extern char D_003C9988[]; /* deduzido */
extern char D_003C99B8[]; /* deduzido */
extern char D_003C9A08[]; /* deduzido */
extern char D_003C9A60[]; /* deduzido */
extern char D_003C9AE8[]; /* deduzido */
extern char D_003C9AF8[]; /* deduzido */
extern char D_003C9BC0[]; /* deduzido */
extern char D_003C9C08[]; /* deduzido */
extern char D_003C9C18[]; /* deduzido */
extern char D_003C9C28[]; /* deduzido */
extern char D_003C9D90[]; /* deduzido */
extern char D_003C9DE8[]; /* deduzido */
extern char D_003C9DF8[]; /* deduzido */
extern char D_003C9E28[];
extern char D_003C9EE8[]; /* deduzido */
extern char D_003C9EF8[]; /* deduzido */
extern char D_003C9F30[]; /* deduzido */
extern char D_003C9FF0[]; /* deduzido */
extern char D_003CA000[]; /* deduzido */
extern char D_003CA020[]; /* deduzido */
extern char D_003CA030[]; /* deduzido */
extern char D_003CA0E0[]; /* deduzido */
extern char D_003CA0F0[]; /* deduzido */
extern char D_003CA100[]; /* deduzido */
extern char D_003CA120[]; /* deduzido */
extern char D_003CA190[]; /* deduzido */
extern char D_003CA1D8[]; /* deduzido */
extern char D_003CA2E8[]; /* deduzido */
extern char D_003CA310[]; /* deduzido */
extern char D_003CA330[]; /* deduzido */
extern char D_003CA360[]; /* deduzido */
extern char D_003CA380[]; /* deduzido */
extern char D_003CA3C0[]; /* deduzido */
extern char D_003CA3F0[]; /* deduzido */
extern char D_003CA440[]; /* deduzido */
extern char D_003CA4A8[];
extern char D_003CA4D0[]; /* deduzido */
extern char D_003CA5A0[]; /* deduzido */
extern char D_003CA5B0[]; /* deduzido */
extern char D_003CA648[]; /* deduzido */
extern char D_003CA658[]; /* deduzido */
extern char D_003CA668[]; /* deduzido */
extern char D_003CA678[]; /* deduzido */
extern char D_003CA690[]; /* deduzido */
extern char D_003CA6B8[]; /* deduzido */
extern char D_003CA6C8[]; /* deduzido */
extern char D_003CA6D8[]; /* deduzido */
extern char D_003CA758[]; /* deduzido */
extern char D_003CA770[]; /* deduzido */
extern char D_003CA798[]; /* deduzido */
extern char D_003CA7C0[]; /* deduzido */
extern char D_003CA7E8[]; /* deduzido */
extern char D_003CA810[]; /* deduzido */
extern char D_003CA848[]; /* deduzido */
extern char D_003CA868[]; /* deduzido */
extern char D_003CA888[]; /* deduzido */
extern char D_003CA8C0[]; /* deduzido */
extern char D_003CA8E0[]; /* deduzido */
extern char D_003CAA88[];
extern char D_003CAB50[]; /* deduzido */
extern char D_003CABD8[]; /* deduzido */
extern char D_003CAC30[]; /* deduzido */
extern char D_003CAC40[]; /* deduzido */
extern char D_003CAC50[]; /* deduzido */
extern char D_003CACE0[]; /* deduzido */
extern char D_003CAD10[]; /* deduzido */
extern char D_003CAD30[]; /* deduzido */
extern char D_003CAD60[]; /* deduzido */
extern char D_003CADC0[]; /* deduzido */
extern char D_003CADF0[]; /* deduzido */
extern char D_003CAE98[]; /* deduzido */
extern char D_003CAEC0[]; /* deduzido */
extern char D_003CAED0[]; /* deduzido */
extern char D_003CAEE0[]; /* deduzido */
extern char D_003CAEF0[]; /* deduzido */
extern char D_003CAF00[]; /* deduzido */
extern char D_003CAF20[]; /* deduzido */
extern char D_003CAF30[]; /* deduzido */
extern char D_003CAF40[]; /* deduzido */
extern char D_003CAF90[]; /* deduzido */
extern char D_003CAFC0[]; /* deduzido */
extern char D_003CAFD0[]; /* deduzido */
extern char D_003CB030[]; /* deduzido */
extern char D_003CB088[]; /* deduzido */
extern char D_003CB0B8[]; /* deduzido */
extern char D_003CB140[]; /* deduzido */
extern char D_003CB158[]; /* deduzido */
extern char D_003CB1B8[]; /* deduzido */
extern char D_003CB1C8[]; /* deduzido */
extern char D_003CB1F8[]; /* deduzido */
extern char D_003CB208[]; /* deduzido */
extern char D_003CB218[]; /* deduzido */
extern char D_003CB288[]; /* deduzido */
extern char D_003CB2D0[]; /* deduzido */
extern char D_003CB2E8[]; /* deduzido */
extern char D_003CB308[]; /* deduzido */
extern char D_003CB368[]; /* deduzido */
extern char D_003CB380[]; /* deduzido */
extern char D_003CB398[]; /* deduzido */
extern char D_003CB3B8[]; /* deduzido */
extern char D_003CB3E0[]; /* deduzido */
extern char D_003CB408[]; /* deduzido */
extern char D_003CB418[]; /* deduzido */
extern char D_003CB4B0[]; /* deduzido */
extern char D_003CB4C8[]; /* deduzido */
extern char D_003CB4F8[]; /* deduzido */
extern char D_003CB510[]; /* deduzido */
extern char D_003CB528[]; /* deduzido */
extern char D_003CB580[]; /* deduzido */
extern char D_003CB5B8[]; /* deduzido */
extern char D_003CB5E8[]; /* deduzido */
extern char D_003CB608[]; /* deduzido */
extern char D_003CB640[]; /* deduzido */
extern char D_003CB678[];
extern char D_003CB6F8[]; /* deduzido */
extern char D_003CB708[]; /* deduzido */
extern char D_003CB768[]; /* deduzido */
extern char D_003CB780[]; /* deduzido */
extern char D_003CB798[]; /* deduzido */
extern char D_003CB7A8[]; /* deduzido */
extern char D_003CB7F0[]; /* deduzido */
extern char D_003CB800[]; /* deduzido */
extern char D_003CB818[]; /* deduzido */
extern char D_003CB840[]; /* deduzido */
extern char D_003CB850[]; /* deduzido */
extern char D_003CB8C0[]; /* deduzido */
extern char D_003CB8F0[]; /* deduzido */
extern char D_003CB9B0[]; /* deduzido */
extern char D_003CB9C8[];
extern char D_003CB9D8[]; /* deduzido */
extern char D_003CBA88[]; /* deduzido */
extern char D_003CBAE8[]; /* deduzido */
extern char D_003CBB28[]; /* deduzido */
extern char D_003CBBE8[]; /* deduzido */
extern char D_003CBBF8[];
extern char D_003CBCC8[]; /* deduzido */
extern char D_003CBCD8[]; /* deduzido */
extern char D_003CBF28[]; /* deduzido */
extern char D_003CBF38[]; /* deduzido */
extern char D_003CBF48[]; /* deduzido */
extern char D_003CC8A0[]; /* deduzido */
extern char D_003CCB38[]; /* deduzido */
extern char D_003CCB78[]; /* deduzido */
extern char D_003CCC18[];
extern char D_003CCC58[];
extern char D_003CCCE8[]; /* deduzido */
extern char D_003CCD78[]; /* deduzido */
extern char D_003CCDC8[]; /* deduzido */
extern char D_003CCEE0[]; /* deduzido */
extern char D_003CCF28[]; /* deduzido */
extern char D_003CD378[];
extern char D_003CD7C8[]; /* deduzido */
extern char D_003CD888[]; /* deduzido */
extern char D_003CD8B0[]; /* deduzido */
extern char D_003CD8E8[]; /* deduzido */
extern char D_003CD990[];
extern char D_003CD9A0[]; /* deduzido */
extern char D_003CD9B0[];
extern char D_003CD9D0[];
extern char D_003CD9F0[];
extern char D_003CDA08[];
extern char D_003CDA38[];
extern char D_003CDA78[];
extern char D_003CDBE0[]; /* deduzido */
extern char D_003CDC60[]; /* deduzido */
extern char D_003CDC78[];
extern char D_003CDD48[]; /* deduzido */
extern char D_003CDE18[]; /* deduzido */
extern char D_003CDE30[]; /* deduzido */
extern char D_003CDE48[]; /* deduzido */
extern char D_003CDE60[]; /* deduzido */
extern char D_003CDE78[]; /* deduzido */
extern char D_003CDEA8[]; /* deduzido */
extern char D_003CDF00[]; /* deduzido */
extern char D_003CDF58[]; /* deduzido */
extern char D_003CDF78[]; /* deduzido */
extern char D_003CE008[]; /* deduzido */
extern char D_003CE028[]; /* deduzido */
extern char D_003CE038[]; /* deduzido */
extern char D_003CE140[]; /* deduzido */
extern char D_003CE180[]; /* deduzido */
extern char D_003CE190[]; /* deduzido */
extern char D_003CE1A0[]; /* deduzido */
extern char D_003CE1B0[]; /* deduzido */
extern char D_003CE358[]; /* deduzido */
extern char D_003CE380[]; /* deduzido */
extern char D_003CE390[]; /* deduzido */
extern char D_003CE3B8[];
extern char D_003CE448[]; /* deduzido */
extern char D_003CE4D0[]; /* deduzido */
extern float D_003CE7B8[];
extern f32 D_003CE7E8[6]; /* deduzido */
extern f32 D_003CE800[4]; /* deduzido */
extern f32 D_003CE810[4]; /* deduzido */
extern f32 D_003CE820[4]; /* deduzido */
extern char D_003CE870[]; /* deduzido */
extern char D_003CE8E0[];
extern char D_003CEA40[]; /* deduzido */
extern char D_003CEA70[]; /* deduzido */
extern char D_003CEA80[]; /* deduzido */
extern char D_003CEA98[]; /* deduzido */
extern char D_003CEAD8[]; /* deduzido */
extern char D_003CEB08[]; /* deduzido */
extern char D_003CEB20[]; /* deduzido */
extern char D_003CEB30[]; /* deduzido */
extern char D_003CEB40[]; /* deduzido */
extern char D_003CEBB0[]; /* deduzido */
extern char D_003CEBF0[]; /* deduzido */
extern char D_003CEC08[]; /* deduzido */
extern char D_003CEC20[]; /* deduzido */
extern char D_003CEC60[]; /* deduzido */
extern char D_003CEC70[]; /* deduzido */
extern char D_003CECB0[]; /* deduzido */
extern char D_003CED20[]; /* deduzido */
extern char D_003CED38[]; /* deduzido */
extern char D_003CED50[]; /* deduzido */
extern char D_003CEDF8[]; /* deduzido */
extern char D_003CEE58[]; /* deduzido */
extern char D_003CEEB8[]; /* deduzido */
extern char D_003CEF00[]; /* deduzido */
extern char D_003CEF30[]; /* deduzido */
extern char D_003CEF40[]; /* deduzido */
extern char D_003CEF58[]; /* deduzido */
extern char D_003CEF88[]; /* deduzido */
extern char D_003CEFB0[]; /* deduzido */
extern char D_003CEFF0[]; /* deduzido */
extern char D_003CF008[]; /* deduzido */
extern char D_003CF030[]; /* deduzido */
extern char D_003CF048[]; /* deduzido */
extern char D_003CF0A8[]; /* deduzido */
extern char D_003CF178[]; /* deduzido */
extern char D_003CF188[]; /* deduzido */
extern char D_003CF198[]; /* deduzido */
extern char D_003CF1A8[]; /* deduzido */
extern char D_003CF1B8[];
extern char D_003CF228[]; /* deduzido */
extern char D_003CF2B0[];
extern char D_003CF2C0[];
extern char D_003CF2D0[];
extern char D_003CF2E0[];
extern char D_003CF8D8[]; /* deduzido */
extern char D_003CF900[]; /* deduzido */
extern char D_003CF920[];
extern char D_003CF978[];
extern char D_003CF9E0[]; /* deduzido */
extern char D_003CFA20[];
extern char D_003CFA38[];
extern char D_003CFA88[];
extern char D_003CFAD8[]; /* deduzido */
extern char D_003CFB30[]; /* deduzido */
extern char D_003CFB78[]; /* deduzido */
extern char D_003CFBA0[]; /* deduzido */
extern char D_003CFBC8[]; /* deduzido */
extern char D_003CFBD8[]; /* deduzido */
extern char D_003CFC08[]; /* deduzido */
extern char D_003CFC18[]; /* deduzido */
extern char D_003CFC28[]; /* deduzido */
extern char D_003CFC38[]; /* deduzido */
extern char D_003CFC48[]; /* deduzido */
extern char D_003CFC68[]; /* deduzido */
extern char D_003CFC98[]; /* deduzido */
extern char D_003CFCE0[]; /* deduzido */
extern char D_003CFD30[]; /* deduzido */
extern char D_003CFD40[]; /* deduzido */
extern char D_003CFD50[]; /* deduzido */
extern char D_003CFD60[]; /* deduzido */
extern char D_003CFDA0[]; /* deduzido */
extern char D_003CFDC8[]; /* deduzido */
extern char D_003CFE70[]; /* deduzido */
extern char D_003CFE88[]; /* deduzido */
extern char D_003CFEA0[]; /* deduzido */
extern char D_003CFEB8[]; /* deduzido */
extern char D_003CFF18[]; /* deduzido */
extern char D_003CFF28[];
extern char D_003CFF80[]; /* deduzido */
extern char D_003CFFA8[];
extern char D_003CFFD0[];
extern char D_003D0070[];
extern char D_003D0088[]; /* deduzido */
extern char D_003D00A0[]; /* deduzido */
extern char D_003D00C8[]; /* deduzido */
extern char D_003D0148[];
extern char D_003D0180[];
extern char D_003D01D8[];
extern char D_003D02A8[]; /* deduzido */
extern char D_003D0318[]; /* deduzido */
extern char D_003D0330[]; /* deduzido */
extern char D_003D0348[]; /* deduzido */
extern char D_003D0360[]; /* deduzido */
extern char D_003D03B8[]; /* deduzido */
extern char D_003D0400[]; /* deduzido */
extern char D_003D0468[];
extern char D_003D0490[]; /* deduzido */
extern char D_003D04C0[]; /* deduzido */
extern char D_003D04F0[]; /* deduzido */
extern char D_003D0560[];
extern char D_003D0738[]; /* deduzido */
extern char D_003D0748[]; /* deduzido */
extern char D_003D0758[]; /* deduzido */
extern char D_003D08B0[];
extern char D_003D0940[]; /* deduzido */
extern char D_003D0968[]; /* deduzido */
extern char D_003D0978[]; /* deduzido */
extern char D_003D09C0[]; /* deduzido */
extern char D_003D0A08[]; /* deduzido */
extern char D_003D0A18[]; /* deduzido */
extern char D_003D0A38[]; /* deduzido */
extern char D_003D0B08[]; /* deduzido */
extern char D_003D0B18[]; /* deduzido */
extern char D_003D0B38[]; /* deduzido */
extern char D_003D0BC0[]; /* deduzido */
extern char D_003D0BD8[]; /* deduzido */
extern char D_003D0C38[]; /* deduzido */
extern char D_003D0C98[]; /* deduzido */
extern char D_003D0D70[]; /* deduzido */
extern char D_003D0DB0[]; /* deduzido */
extern char D_003D0E60[]; /* deduzido */
extern char D_003D0E80[]; /* deduzido */
extern char D_003D0F60[]; /* deduzido */
extern char D_003D1030[];
extern char D_003D1058[]; /* deduzido */
extern char D_003D1068[]; /* deduzido */
extern char D_003D1148[]; /* deduzido */
extern char D_003D1180[]; /* deduzido */
extern char D_003D11B8[]; /* deduzido */
extern char D_003D1230[]; /* deduzido */
extern char D_003D15B0[]; /* deduzido */
extern char D_003D15C0[]; /* deduzido */
extern char D_003D15D0[]; /* deduzido */
extern char D_003D15E0[]; /* deduzido */
extern char D_003D15F0[]; /* deduzido */
extern char D_003D1600[]; /* deduzido */
extern char D_003D1610[]; /* deduzido */
extern char D_003D1620[]; /* deduzido */
extern char D_003D1630[]; /* deduzido */
extern char D_003D1640[]; /* deduzido */
extern char D_003D1708[]; /* deduzido */
extern char D_003D17D0[]; /* deduzido */
extern char D_003D17F0[]; /* deduzido */
extern char D_003D1810[]; /* deduzido */
extern char D_003D18B0[]; /* deduzido */
extern char D_003D1950[]; /* deduzido */
extern char D_003D1990[];
extern char D_003D1A18[];
extern char D_003D1A28[];
extern char D_003D1A38[];
extern char D_003D1AE8[];
extern char D_003D1AF8[];
extern char D_003D1B08[];
extern char D_003D1B18[];
extern char D_003D1B28[];
extern char D_003D1B38[];
extern char D_003D1B50[];
extern char D_003D1B60[];
extern char D_003D1BB8[]; /* deduzido */
extern char D_003D1C38[]; /* deduzido */
extern char D_003D1C80[]; /* deduzido */
extern char D_003D1E68[]; /* deduzido */
extern char D_003D1E78[]; /* deduzido */
extern char D_003D1E88[]; /* deduzido */
extern char D_003D1EC8[]; /* deduzido */
extern char D_003D1EE8[]; /* deduzido */
extern char D_003D1F20[]; /* deduzido */
extern char D_003D1F40[]; /* deduzido */
extern char D_003D1F80[]; /* deduzido */
extern char D_003D1FD8[]; /* deduzido */
extern char D_003D1FF0[];
extern char D_003D2028[]; /* deduzido */
extern char D_003D2070[]; /* deduzido */
extern char D_003D2090[]; /* deduzido */
extern f32 D_003D20B0[12]; /* deduzido */
extern f32 D_003D20E0[12]; /* deduzido */
extern char D_003D2230[]; /* deduzido */
extern char D_003D2290[];
extern char D_003D22A0[];
extern char D_003D2400[];
extern char D_003D2410[];
extern char D_003D2440[]; /* deduzido */
extern char D_003D2470[];
extern char D_003D2488[];
extern char D_003D24D0[]; /* deduzido */
extern char D_003D24F0[]; /* deduzido */
extern char D_003D2508[]; /* deduzido */
extern char D_003D2520[]; /* deduzido */
extern char D_003D2588[]; /* deduzido */
extern char D_003D25A0[]; /* deduzido */
extern char D_003D2690[]; /* deduzido */
extern char D_003D26A0[]; /* deduzido */
extern char D_003D26B0[]; /* deduzido */
extern char D_003D26D8[]; /* deduzido */
extern char D_003D2730[]; /* deduzido */
extern char D_003D2758[]; /* deduzido */
extern char D_003D2768[]; /* deduzido */
extern char D_003D2778[]; /* deduzido */
extern char D_003D2788[]; /* deduzido */
extern char D_003D27C0[]; /* deduzido */
extern char D_003D2898[]; /* deduzido */
extern char D_003D2980[]; /* deduzido */
extern char D_003D29B8[]; /* deduzido */
extern char D_003D29F0[];
extern char D_003D2A18[];
extern char D_003D2A40[];
extern char D_003D2A68[];
extern char D_003D2A88[];
extern char D_003D2AB0[];
extern char D_003D2AC8[]; /* deduzido */
extern char D_003D2AE0[];
extern char D_003D2AF8[]; /* deduzido */
extern char D_003D2B08[]; /* deduzido */
extern char D_003D2B18[];
extern char D_003D2B30[];
extern char D_003D2B70[]; /* deduzido */
extern char D_003D2C40[];
extern char D_003D2C98[];
extern char D_003D2CD0[]; /* deduzido */
extern char D_003D2D88[];
extern char D_003D2E48[];
extern char D_003D2F30[]; /* deduzido */
extern char D_003D2FA8[];
extern char D_003D3020[]; /* deduzido */
extern char D_003D3058[];
extern char D_003D3068[]; /* deduzido */
extern char D_003D30E8[]; /* deduzido */
extern char D_003D3118[];
extern char D_003D3128[]; /* deduzido */
extern char D_003D3150[]; /* deduzido */
extern char D_003D31C8[]; /* deduzido */
extern char D_003D3258[]; /* deduzido */
extern char D_003D32F8[]; /* deduzido */
extern char D_003D3330[]; /* deduzido */
extern char D_003D3390[]; /* deduzido */
extern char D_003D33C0[]; /* deduzido */
extern char D_003D33D8[]; /* deduzido */
extern char D_003D33F0[]; /* deduzido */
extern char D_003D3410[]; /* deduzido */
extern char D_003D3458[]; /* deduzido */
extern char D_003D3548[]; /* deduzido */
extern char D_003D3658[];
extern char D_003D36C8[]; /* deduzido */
extern char D_003D37C8[]; /* deduzido */
extern char D_003D3980[]; /* deduzido */
extern char D_003D39C0[]; /* deduzido */
extern char D_003D3A30[]; /* deduzido */
extern char D_003D3A40[]; /* deduzido */
extern char D_003D3A98[]; /* deduzido */
extern char D_003D3C20[]; /* deduzido */
extern char D_003D3C78[]; /* deduzido */
extern char D_003D3CB0[]; /* deduzido */
extern char D_003D3CE8[];
extern char D_003D3D10[];
extern char D_003D3D68[]; /* deduzido */
extern char D_003D3D78[]; /* deduzido */
extern char D_003D3DB0[]; /* deduzido */
extern char D_003D3F10[]; /* deduzido */
extern char D_003D3FA0[]; /* deduzido */
extern char D_003D3FC0[]; /* deduzido */
extern char D_003D4020[]; /* deduzido */
extern char D_003D40C0[]; /* deduzido */
extern char D_003D4110[]; /* deduzido */
extern char D_003D41A8[]; /* deduzido */
extern char D_003D41B8[]; /* deduzido */
extern void *D_003D4428[6]; /* deduzido */
extern char D_003D4440[]; /* deduzido */
extern char D_003D4700[]; /* deduzido */
extern char D_003D4718[]; /* deduzido */
extern char D_003D4730[]; /* deduzido */
extern char D_003D4780[]; /* deduzido */
extern char D_003D4808[];
extern char D_003D48C8[];
extern char D_003D48D8[]; /* deduzido */
extern char D_003D48E8[]; /* deduzido */
extern char D_003D4910[];
extern char D_003D4940[];
extern char D_003D4970[];
extern char D_003D4B10[]; /* deduzido */
extern char D_003D4B30[]; /* deduzido */
extern char D_003D4B68[]; /* deduzido */
extern char D_003D4B78[]; /* deduzido */
extern char D_003D4B88[]; /* deduzido */
extern char D_003D4BA8[]; /* deduzido */
extern char D_003D4BE0[]; /* deduzido */
extern char D_003D4C98[]; /* deduzido */
extern char D_003D4D08[]; /* deduzido */
extern char D_003D4D98[]; /* deduzido */
extern char D_003D4DF8[]; /* deduzido */
extern char D_003D4E68[]; /* deduzido */
extern char D_003D4EC8[]; /* deduzido */
extern char D_003D4F38[]; /* deduzido */
extern char D_003D4FB8[]; /* deduzido */
extern char D_003D5008[]; /* deduzido */
extern char D_003D5078[]; /* deduzido */
extern char D_003D50B8[]; /* deduzido */
extern char D_003D5128[]; /* deduzido */
extern char D_003D5198[]; /* deduzido */
extern int D_003D51A8[][10];
extern char D_003D5460[]; /* deduzido */
extern char D_003D5468[]; /* deduzido */
extern char D_003D5530[]; /* deduzido */
extern char D_003D5628[];
extern char D_003D5678[]; /* deduzido */
extern char D_003D56A0[]; /* deduzido */
extern char D_003D56C8[]; /* deduzido */
extern char D_003D56D8[]; /* deduzido */
extern char D_003D5728[]; /* deduzido */
extern char D_003D57C8[]; /* deduzido */
extern char D_003D58B8[]; /* deduzido */
extern char D_003D5908[]; /* deduzido */
extern char D_003D5A50[]; /* deduzido */
extern char D_003D5A60[]; /* deduzido */
extern char D_003D5AA0[]; /* deduzido */
extern char D_003D5AB8[]; /* deduzido */
extern char D_003D5AD0[]; /* deduzido */
extern char D_003D5B18[]; /* deduzido */
extern char D_003D5B30[]; /* deduzido */
extern char D_003D5B60[]; /* deduzido */
extern char D_003D5B80[]; /* deduzido */
extern char D_003D5BE8[]; /* deduzido */
extern char D_003D5CA0[];
extern char D_003D5CE0[]; /* deduzido */
extern char D_003D5D28[]; /* deduzido */
extern void *D_003D5E20[4]; /* deduzido */
extern char D_003D5E30[]; /* deduzido */
extern char D_003D5E48[]; /* deduzido */
extern char D_003D5E60[]; /* deduzido */
extern char D_003D5E78[]; /* deduzido */
extern char D_003D5EA0[]; /* deduzido */
extern void *D_003D5EC0[4]; /* deduzido */
extern void *D_003D5F00[4]; /* deduzido */
extern char D_003D5F38[]; /* deduzido */
extern char D_003D5F50[]; /* deduzido */
extern char D_003D5FD0[]; /* deduzido */
extern void *D_003D5FF0[8]; /* deduzido */
extern char D_003D6168[]; /* deduzido */
extern char D_003D6178[]; /* deduzido */
extern char D_003D6188[]; /* deduzido */
extern char D_003D6198[]; /* deduzido */
extern char D_003D61B8[]; /* deduzido */
extern char D_003D61C8[]; /* deduzido */
extern char D_003D61D8[]; /* deduzido */
extern char D_003D61E8[]; /* deduzido */
extern char D_003D61F8[]; /* deduzido */
extern char D_003D6208[]; /* deduzido */
extern char D_003D6218[]; /* deduzido */
extern char D_003D6248[]; /* deduzido */
extern char D_003D6258[]; /* deduzido */
extern char D_003D6268[]; /* deduzido */
extern char D_003D6278[]; /* deduzido */
extern char D_003D6288[]; /* deduzido */
extern char D_003D6298[]; /* deduzido */
extern char D_003D62A8[]; /* deduzido */
extern char D_003D62B8[]; /* deduzido */
extern char D_003D62C8[]; /* deduzido */
extern char D_003D62D8[]; /* deduzido */
extern char D_003D6308[]; /* deduzido */
extern char D_003D6318[]; /* deduzido */
extern char D_003D6328[]; /* deduzido */
extern char D_003D6338[]; /* deduzido */
extern char D_003D6348[]; /* deduzido */
extern char D_003D6358[]; /* deduzido */
extern char D_003D6368[]; /* deduzido */
extern char D_003D6378[]; /* deduzido */
extern char D_003D6388[]; /* deduzido */
extern char D_003D6398[]; /* deduzido */
extern char D_003D63A8[]; /* deduzido */
extern char D_003D63B8[]; /* deduzido */
extern char D_003D63C8[]; /* deduzido */
extern char D_003D63D8[]; /* deduzido */
extern char D_003D63E8[]; /* deduzido */
extern char D_003D63F8[]; /* deduzido */
extern char D_003D6408[]; /* deduzido */
extern char D_003D6428[]; /* deduzido */
extern char D_003D6438[]; /* deduzido */
extern char D_003D6448[]; /* deduzido */
extern char D_003D6688[]; /* deduzido */
extern char D_003D66A8[]; /* deduzido */
extern char D_003D6718[]; /* deduzido */
extern char D_003D6728[]; /* deduzido */
extern char D_003D6738[]; /* deduzido */
extern char D_003D6748[]; /* deduzido */
extern char D_003D6758[]; /* deduzido */
extern char D_003D6770[]; /* deduzido */
extern char D_003D6788[]; /* deduzido */
extern char D_003D67C8[]; /* deduzido */
extern char D_003D6840[]; /* deduzido */
extern char D_003D6850[]; /* deduzido */
extern char D_003D6868[]; /* deduzido */
extern char D_003D6878[]; /* deduzido */
extern char D_003D68B8[]; /* deduzido */
extern char D_003D68C8[]; /* deduzido */
extern char D_003D68D8[]; /* deduzido */
extern char D_003D6900[]; /* deduzido */
extern char D_003D6928[]; /* deduzido */
extern char D_003D6938[]; /* deduzido */
extern char D_003D6948[]; /* deduzido */
extern char D_003D6958[]; /* deduzido */
extern char D_003D69B0[]; /* deduzido */
extern char D_003D69C0[]; /* deduzido */
extern char D_003D69E8[]; /* deduzido */
extern char D_003D69F8[]; /* deduzido */
extern char D_003D6A10[]; /* deduzido */
extern char D_003D6A20[]; /* deduzido */
extern char D_003D6A30[]; /* deduzido */
extern char D_003D6A40[]; /* deduzido */
extern char D_003D6A50[]; /* deduzido */
extern char D_003D6A60[]; /* deduzido */
extern char D_003D6A70[]; /* deduzido */
extern char D_003D6A80[]; /* deduzido */
extern char D_003D6A90[]; /* deduzido */
extern char D_003D6AA0[]; /* deduzido */
extern char D_003D6AB0[]; /* deduzido */
extern char D_003D6AC0[]; /* deduzido */
extern char D_003D6B30[]; /* deduzido */
extern char D_003D6B40[]; /* deduzido */
extern char D_003D6B50[]; /* deduzido */
extern char D_003D6BD8[]; /* deduzido */
extern char D_003D6BE8[]; /* deduzido */
extern char D_003D6C00[]; /* deduzido */
extern char D_003D6C18[]; /* deduzido */
extern char D_003D6C30[]; /* deduzido */
extern char D_003D6CA0[]; /* deduzido */
extern char D_003D6CE8[]; /* deduzido */
extern char D_003D6D20[]; /* deduzido */
extern char D_003D6D38[]; /* deduzido */
extern char D_003D6D50[]; /* deduzido */
extern char D_003D6E70[]; /* deduzido */
extern char D_003D6E88[]; /* deduzido */
extern char D_003D6ED0[]; /* deduzido */
extern char D_003D7080[]; /* deduzido */
extern char D_003D7090[]; /* deduzido */
extern char D_003D70D0[]; /* deduzido */
extern char D_003D7130[]; /* deduzido */
extern char D_003D7140[]; /* deduzido */
extern char D_003D7150[]; /* deduzido */
extern char D_003D7170[]; /* deduzido */
extern char D_003D7290[]; /* deduzido */
extern char D_003D72A0[]; /* deduzido */
extern char D_003D72B0[]; /* deduzido */
extern char D_003D72C0[]; /* deduzido */
extern char D_003D74F8[]; /* deduzido */
extern char D_003D7518[]; /* deduzido */
extern void *D_003D7620[16]; /* deduzido */
extern char D_003D76B0[]; /* deduzido */
extern char D_003D76C0[]; /* deduzido */
extern char D_003D7700[]; /* deduzido */
extern char D_003D7748[]; /* deduzido */
extern char D_003D7758[]; /* deduzido */
extern char D_003D7768[]; /* deduzido */
extern char D_003D7778[]; /* deduzido */
extern char D_003D7788[]; /* deduzido */
extern char D_003D7798[]; /* deduzido */
extern char D_003D77D8[]; /* deduzido */
extern char D_003D77F8[]; /* deduzido */
extern char D_003D79D8[];
extern char D_003D79F0[]; /* deduzido */
extern char D_003D7A00[]; /* deduzido */
extern char D_003D7C78[]; /* deduzido */
extern char D_003D7C88[]; /* deduzido */
extern char D_003D7CD0[]; /* deduzido */
extern char D_003D7D30[]; /* deduzido */
extern char D_003D7D58[];
extern char D_003D7E20[]; /* deduzido */
extern char D_003D7E40[];
extern char D_003D7E60[];
extern char D_003D7FC8[]; /* deduzido */
extern char D_003D82E8[]; /* deduzido */
extern char D_003D83A0[]; /* deduzido */
extern char D_003D83F0[]; /* deduzido */
extern char D_003D85A8[]; /* deduzido */
extern char D_003D85B8[]; /* deduzido */
extern char D_003D85C8[]; /* deduzido */
extern char D_003D85F8[]; /* deduzido */
extern char D_003D8608[]; /* deduzido */
extern char D_003D8630[]; /* deduzido */
extern char D_003D8640[]; /* deduzido */
extern char D_003D8650[]; /* deduzido */
extern char D_003D86D0[]; /* deduzido */
extern char D_003D86E0[]; /* deduzido */
extern char D_003D8790[]; /* deduzido */
extern char D_003D8868[]; /* deduzido */
extern char D_003D88F0[]; /* deduzido */
extern char D_003D8918[]; /* deduzido */
extern char D_003D8948[];
extern char D_003D8E20[]; /* deduzido */
extern char D_003D8E30[]; /* deduzido */
extern char D_003D8E60[]; /* deduzido */
extern char D_003D8EA0[]; /* deduzido */
extern char D_003D9570[]; /* deduzido */
extern char D_003D9580[]; /* deduzido */
extern char D_003D9590[];
extern char D_003D9718[]; /* deduzido */
extern char D_003D9780[];
extern char D_003D97A0[];
extern char D_003D9950[]; /* deduzido */
extern char D_003D99D8[]; /* deduzido */
extern char D_003D99E8[]; /* deduzido */
extern char D_003D9AA0[]; /* deduzido */
extern char D_003D9BE8[]; /* deduzido */
extern char D_003D9C38[]; /* deduzido */
extern char D_003D9C50[]; /* deduzido */
extern char D_003D9C88[]; /* deduzido */
extern char D_003D9CE0[]; /* deduzido */
extern char D_003D9D38[]; /* deduzido */
extern char D_003D9D78[]; /* deduzido */
extern char D_003D9E38[]; /* deduzido */
extern char D_003D9E68[]; /* deduzido */
extern char D_003D9E98[]; /* deduzido */
extern char D_003DA1F8[]; /* deduzido */
extern char D_003DA290[];
extern char D_003DA498[]; /* deduzido */
extern char D_003DA4E0[];
extern char D_003DA5D0[]; /* deduzido */
extern char D_003DA600[]; /* deduzido */
extern char D_003DA638[]; /* deduzido */
extern char D_003DA678[]; /* deduzido */
extern char D_003DA938[];
extern char D_003DA950[];
extern char D_003DAA88[]; /* deduzido */
extern char D_003DAB30[];
extern char D_003DAB48[];
extern char D_003DAB90[]; /* deduzido */
extern char D_003DABA8[]; /* deduzido */
extern char D_003DABC0[]; /* deduzido */
extern char D_003DABD8[]; /* deduzido */
extern char D_003DACD8[]; /* deduzido */
extern char D_003DAD18[]; /* deduzido */
extern char D_003DAD58[];
extern char D_003DAD70[];
extern char D_003DADE8[]; /* deduzido */
extern char D_003DAE00[]; /* deduzido */
extern char D_003DAEC8[]; /* deduzido */
extern char D_003DAEF8[]; /* deduzido */
extern char D_003DAF30[];
extern char D_003DAF90[]; /* deduzido */
extern char D_003DB010[]; /* deduzido */
extern char D_003DB050[]; /* deduzido */
extern char D_003DB0D0[]; /* deduzido */
extern char D_003DB180[]; /* deduzido */
extern char D_003DB1D0[]; /* deduzido */
extern char D_003DB288[]; /* deduzido */
extern char D_003DB2D0[];
extern char D_003DB2E0[];
extern char D_003DB2F8[];
extern char D_003DB380[]; /* deduzido */
extern char D_003DB398[]; /* deduzido */
extern char D_003DB3B0[]; /* deduzido */
extern char D_003DB560[];
extern char D_003DB578[];
extern char D_003DB650[]; /* deduzido */
extern char D_003DB678[];
extern char D_003DB688[];
extern char D_003DB698[];
extern char D_003DB6E0[]; /* deduzido */
extern char D_003DB6F8[]; /* deduzido */
extern char D_003DB830[];
extern char D_003DB840[];
extern char D_003DB858[];
extern char D_003DB928[]; /* deduzido */
extern char D_003DB938[]; /* deduzido */
extern char D_003DB948[]; /* deduzido */
extern char D_003DB988[]; /* deduzido */
extern char D_003DB9C0[]; /* deduzido */
extern char D_003DBA78[]; /* deduzido */
extern char D_003DBAB0[]; /* deduzido */
extern char D_003DBAC0[]; /* deduzido */
extern char D_003DBAD0[]; /* deduzido */
extern char D_003DBB40[]; /* deduzido */
extern char D_003DBB50[]; /* deduzido */
extern char D_003DBBE8[]; /* deduzido */
extern char D_003DBC08[]; /* deduzido */
extern char D_003DBC30[]; /* deduzido */
extern char D_003DBD60[]; /* deduzido */
extern char D_003DBD70[]; /* deduzido */
extern char D_003DBE70[]; /* deduzido */
extern char D_003DBE80[]; /* deduzido */
extern char D_003DBE90[]; /* deduzido */
extern char D_003DBEA0[]; /* deduzido */
extern char D_003DBEB0[]; /* deduzido */
extern char D_003DBF00[]; /* deduzido */
extern char D_003DBF10[]; /* deduzido */
extern char D_003DBF30[]; /* deduzido */
extern char D_003DBF70[]; /* deduzido */
extern char D_003DC0F8[]; /* deduzido */
extern char D_003DC130[]; /* deduzido */
extern char D_003DC200[]; /* deduzido */
extern char D_003DC238[]; /* deduzido */
extern char D_003DC250[]; /* deduzido */
extern char D_003DC418[]; /* deduzido */
extern char D_003DC690[]; /* deduzido */
extern char D_003DC7B0[]; /* deduzido */
extern char D_003DC830[]; /* deduzido */
extern char D_003DC860[]; /* deduzido */
extern char D_003DC878[]; /* deduzido */
extern char D_003DC9F0[]; /* deduzido */
extern char D_003DCA30[]; /* deduzido */
extern char D_003DCA40[]; /* deduzido */
extern char D_003DCA60[]; /* deduzido */
extern char D_003DCA90[]; /* deduzido */
extern char D_003DCB48[]; /* deduzido */
extern char D_003DCBD0[]; /* deduzido */
extern char D_003DCC00[]; /* deduzido */
extern char D_003DCC48[]; /* deduzido */
extern char D_003DCC90[]; /* deduzido */
extern char D_003DCD60[]; /* deduzido */
extern char D_003DCDD8[];
extern char D_003DD220[]; /* deduzido */
extern char D_003DD288[]; /* deduzido */
extern char D_003DD2B0[]; /* deduzido */
extern char D_003DD2C0[]; /* deduzido */
extern char D_003DD2D0[]; /* deduzido */
extern char D_003DD2E0[]; /* deduzido */
extern char D_003DD308[]; /* deduzido */
extern char D_003DD3F8[]; /* deduzido */
extern char D_003DD420[]; /* deduzido */
extern char D_003DD6E8[]; /* deduzido */
extern char D_003DD858[]; /* deduzido */
extern char D_003DD888[]; /* deduzido */
extern char D_003DD8F8[]; /* deduzido */
extern char D_003DD958[]; /* deduzido */
extern char D_003DD9E8[]; /* deduzido */
extern char D_003DDAA8[]; /* deduzido */
extern char D_003DDBC0[]; /* deduzido */
extern char D_003DDBD0[]; /* deduzido */
extern char D_003DDBE0[]; /* deduzido */
extern char D_003DDBF0[]; /* deduzido */
extern char D_003DDC48[]; /* deduzido */
extern char D_003DDC98[]; /* deduzido */
extern s32 D_003DDD30;
extern char D_003DDFA0[]; /* deduzido */
extern char D_003DDFB8[]; /* deduzido */
extern char D_003DE010[]; /* deduzido */
extern char D_003DE080[]; /* deduzido */
extern char D_003DE148[]; /* deduzido */
extern char D_003DE270[]; /* deduzido */
extern char D_003DE2D0[]; /* deduzido */
extern char D_003DE358[]; /* deduzido */
extern char D_003DE380[]; /* deduzido */
extern char D_003DE428[]; /* deduzido */
extern char D_003DE468[]; /* deduzido */
extern char D_003DE480[]; /* deduzido */
extern char D_003DE498[]; /* deduzido */
extern char D_003DE628[]; /* deduzido */
extern char D_003DE638[]; /* deduzido */
extern char D_003DE6D0[]; /* deduzido */
extern char D_003DE780[]; /* deduzido */
extern char D_003DE790[]; /* deduzido */
extern char D_003DEA10[]; /* deduzido */
extern char D_003DEB88[]; /* deduzido */
extern char D_003DEBF0[]; /* deduzido */
extern char D_003DED80[]; /* deduzido */
extern char D_003DEE00[]; /* deduzido */
extern char D_003DEFB0[]; /* deduzido */
extern char D_003DEFD0[]; /* deduzido */
extern char D_003DF150[]; /* deduzido */
extern char D_003DF160[]; /* deduzido */
extern char D_003DF190[]; /* deduzido */
extern char D_003DF270[]; /* deduzido */
extern char D_003DF3F8[]; /* deduzido */
extern char D_003DF418[]; /* deduzido */
extern char D_003DF588[]; /* deduzido */
extern char D_003DF658[]; /* deduzido */
extern char D_003DF6C0[]; /* deduzido */
extern char D_003DFAB0[]; /* deduzido */
extern char D_003DFD58[]; /* deduzido */
extern char D_003DFE80[]; /* deduzido */
extern char D_003DFFF0[]; /* deduzido */
extern char D_003E0000[]; /* deduzido */
extern char D_003E0038[]; /* deduzido */
extern char D_003E0098[]; /* deduzido */
extern char D_003E00A8[]; /* deduzido */
extern char D_003E00B8[]; /* deduzido */
extern char D_003E00C8[]; /* deduzido */
extern char D_003E0278[]; /* deduzido */
extern char D_003E0288[]; /* deduzido */
extern char D_003E04E0[]; /* deduzido */
extern char D_003E04F8[]; /* deduzido */
extern char D_003E0528[]; /* deduzido */
extern char D_003E0540[]; /* deduzido */
extern char D_003E0690[]; /* deduzido */
extern char D_003E0700[]; /* deduzido */
extern char D_003E0710[]; /* deduzido */
extern char D_003E0728[]; /* deduzido */
extern char D_003E0760[]; /* deduzido */
extern char D_003E07A8[]; /* deduzido */
extern char D_003E0818[]; /* deduzido */
extern char D_003E08E0[]; /* deduzido */
extern char D_003E0920[]; /* deduzido */
extern char D_003E0930[]; /* deduzido */
extern char D_003E09F0[]; /* deduzido */
extern char D_003E0A08[]; /* deduzido */
extern char D_003E0AD8[]; /* deduzido */
extern char D_003E0B08[]; /* deduzido */
extern char D_003E0B40[];
extern char D_003E0BA0[]; /* deduzido */
extern char D_003E0C20[]; /* deduzido */
extern char D_003E0C60[]; /* deduzido */
extern char D_003E0CE0[]; /* deduzido */
extern char D_003E0D90[]; /* deduzido */
extern char D_003E0DE0[]; /* deduzido */
extern char D_003E0E98[]; /* deduzido */
extern char D_003E0F30[]; /* deduzido */
extern char D_003E0F48[]; /* deduzido */
extern char D_003E0F90[]; /* deduzido */
extern char D_003E0FA8[]; /* deduzido */
extern char D_003E0FC0[]; /* deduzido */
extern char D_003E1198[]; /* deduzido */
extern char D_003E13F8[]; /* deduzido */
extern char D_003E1408[]; /* deduzido */
extern char D_003E1418[]; /* deduzido */
extern char D_003E1460[]; /* deduzido */
extern char D_003E1488[]; /* deduzido */
extern char D_003E14B8[]; /* deduzido */
extern char D_003E1548[]; /* deduzido */
extern char D_003E1578[]; /* deduzido */
extern char D_003E1588[]; /* deduzido */
extern char D_003E1598[]; /* deduzido */
extern char D_003E15A8[]; /* deduzido */
extern char D_003E15D8[]; /* deduzido */
extern char D_003E1620[]; /* deduzido */
extern char D_003E1838[]; /* deduzido */
extern char D_003E18B8[]; /* deduzido */
extern char D_003E18F8[]; /* deduzido */
extern char D_003E1988[]; /* deduzido */
extern char D_003E1A58[]; /* deduzido */
extern char D_003E1AD8[]; /* deduzido */
extern char D_003E1B10[]; /* deduzido */
extern char D_003E1B5C[]; /* deduzido */
extern char D_003E1C48[]; /* deduzido */
extern char D_003E1CA8[]; /* deduzido */
extern char D_003E1CE8[]; /* deduzido */
extern char D_003E1DB0[]; /* deduzido */
extern char D_003E1DD0[]; /* deduzido */
extern char D_003E1E10[]; /* deduzido */
extern char D_003E1ED8[];
extern char D_003E1EF0[]; /* deduzido */
extern char D_003E1F00[]; /* deduzido */
extern char D_003E1F10[]; /* deduzido */
extern char D_003E1F40[]; /* deduzido */
extern char D_003E1F90[]; /* deduzido */
extern char D_003E20A0[]; /* deduzido */
extern char D_003E2108[]; /* deduzido */
extern char D_003E2160[]; /* deduzido */
extern char D_003E2178[]; /* deduzido */
extern char D_003E21A8[]; /* deduzido */
extern char D_003E21B8[]; /* deduzido */
extern char D_003E21F8[]; /* deduzido */
extern char D_003E2218[]; /* deduzido */
extern char D_003E2230[]; /* deduzido */
extern char D_003E2278[]; /* deduzido */
extern char D_003E22B8[]; /* deduzido */
extern char D_003E22E8[]; /* deduzido */
extern char D_003E22F8[]; /* deduzido */
extern char D_003E2360[]; /* deduzido */
extern char D_003E2380[]; /* deduzido */
extern char D_003E23C0[]; /* deduzido */
extern char D_003E2450[]; /* deduzido */
extern char D_003E2468[]; /* deduzido */
extern char D_003E2480[]; /* deduzido */
extern char D_003E2498[]; /* deduzido */
extern char D_003E2510[]; /* deduzido */
extern char D_003E2528[]; /* deduzido */
extern char D_003E2540[]; /* deduzido */
extern char D_003E2558[]; /* deduzido */
extern char D_003E2568[]; /* deduzido */
extern char D_003E25A0[]; /* deduzido */
extern char D_003E25E0[]; /* deduzido */
extern char D_003E2618[]; /* deduzido */
extern char D_003E2630[]; /* deduzido */
extern char D_003E2648[]; /* deduzido */
extern char D_003E2660[]; /* deduzido */
extern char D_003E26D8[]; /* deduzido */
extern char D_003E2708[]; /* deduzido */
extern char D_003E2740[]; /* deduzido */
extern char D_003E2770[]; /* deduzido */
extern char D_003E2788[]; /* deduzido */
extern char D_003E27B8[]; /* deduzido */
extern char D_003E27C8[]; /* deduzido */
extern char D_003E2890[]; /* deduzido */
extern char D_003E2908[]; /* deduzido */
extern char D_003E2918[]; /* deduzido */
extern char D_003E2968[]; /* deduzido */
extern char D_003E2980[]; /* deduzido */
extern char D_003E29B8[]; /* deduzido */
extern char D_003E29D0[]; /* deduzido */
extern char D_003E29E8[]; /* deduzido */
extern char D_003E2A00[]; /* deduzido */
extern char D_003E2A38[]; /* deduzido */
extern char D_003E2A48[]; /* deduzido */
extern char D_003E2A58[]; /* deduzido */
extern char D_003E2A68[]; /* deduzido */
extern char D_003E2A80[]; /* deduzido */
extern char D_003E2A98[]; /* deduzido */
extern char D_003E2AB0[]; /* deduzido */
extern char D_003E2AD0[]; /* deduzido */
extern char D_003E2AF0[]; /* deduzido */
extern char D_003E2B00[]; /* deduzido */
extern char D_003E2B18[]; /* deduzido */
extern char D_003E2B30[]; /* deduzido */
extern char D_003E2B48[]; /* deduzido */
extern char D_003E2B60[]; /* deduzido */
extern char D_003E2B98[]; /* deduzido */
extern char D_003E2BD0[]; /* deduzido */
extern char D_003E2C08[]; /* deduzido */
extern char D_003E2C58[]; /* deduzido */
extern char D_003E2C68[]; /* deduzido */
extern char D_003E2CC8[]; /* deduzido */
extern char D_003E2D70[]; /* deduzido */
extern char D_003E2DC0[]; /* deduzido */
extern char D_003E2EC0[]; /* deduzido */
extern char D_003E2F38[]; /* deduzido */
extern char D_003E2F98[];
extern char D_003E3298[]; /* deduzido */
extern char D_003E32C0[]; /* deduzido */
extern char D_003E32E0[]; /* deduzido */
extern char D_003E3320[]; /* deduzido */
extern char D_003E3330[]; /* deduzido */
extern char D_003E33A8[]; /* deduzido */
extern char D_003E33D0[]; /* deduzido */
extern char D_003E34A0[]; /* deduzido */
extern char D_003E34C0[]; /* deduzido */
extern char D_003E34D0[]; /* deduzido */
extern char D_003E3508[]; /* deduzido */
extern char D_003E3528[]; /* deduzido */
extern char D_003E3538[]; /* deduzido */
extern char D_003E36E8[]; /* deduzido */
extern char D_003E3708[]; /* deduzido */
extern char D_003E3738[]; /* deduzido */
extern char D_003E3788[]; /* deduzido */
extern char D_003E3798[]; /* deduzido */
extern char D_003E37A8[]; /* deduzido */
extern char D_003E3828[]; /* deduzido */
extern char D_003E3868[]; /* deduzido */
extern char D_003E3888[]; /* deduzido */
extern char D_003E3B48[]; /* deduzido */
extern char D_003E3B88[]; /* deduzido */
extern char D_003E3BA8[]; /* deduzido */
extern char D_003E3C90[]; /* deduzido */
extern char D_003E3CD0[]; /* deduzido */
extern char D_003E3D30[]; /* deduzido */
extern char D_003E3D58[]; /* deduzido */
extern char D_003E3E30[]; /* deduzido */
extern char D_003E3E40[]; /* deduzido */
extern char D_003E3E58[]; /* deduzido */
extern char D_003E3E68[]; /* deduzido */
extern char D_003E3E90[]; /* deduzido */
extern char D_003E3EA8[]; /* deduzido */
extern char D_003E3EB8[]; /* deduzido */
extern char D_003E3EC8[]; /* deduzido */
extern char D_003E3EE0[]; /* deduzido */
extern char D_003E3F08[]; /* deduzido */
extern char D_003E3F18[]; /* deduzido */
extern char D_003E3F28[]; /* deduzido */
extern char D_003E3F90[];
extern char D_003E3FA8[];
extern char D_003E3FF8[];
extern char D_003E4020[];
extern char D_003E41E0[]; /* deduzido */
extern char D_003E42D8[]; /* deduzido */
extern char D_003E44A8[]; /* deduzido */
extern char D_003E44D8[]; /* deduzido */
extern char D_003E44E8[]; /* deduzido */
extern char D_003E44F8[]; /* deduzido */
extern char D_003E4508[]; /* deduzido */
extern char D_003E4548[]; /* deduzido */
extern char D_003E45A8[]; /* deduzido */
extern char D_003E45B8[]; /* deduzido */
extern char D_003E4628[]; /* deduzido */
extern char D_003E4638[]; /* deduzido */
extern char D_003E4648[]; /* deduzido */
extern char D_003E4658[]; /* deduzido */
extern char D_003E4668[]; /* deduzido */
extern char D_003E4678[]; /* deduzido */
extern char D_003E47B8[]; /* deduzido */
extern char D_003E4828[]; /* deduzido */
extern char D_003E4950[]; /* deduzido */
extern char D_003E49B8[]; /* deduzido */
extern char D_003E4AE8[]; /* deduzido */
extern char D_003E4B68[]; /* deduzido */
extern char D_003E4B80[]; /* deduzido */
extern char D_003E4BE0[]; /* deduzido */
extern char D_003E4C18[]; /* deduzido */
extern char D_003E4C38[]; /* deduzido */
extern char D_003E4D20[]; /* deduzido */
extern char D_003E4D38[]; /* deduzido */
extern char D_003E4D88[]; /* deduzido */
extern char D_003E4DA0[]; /* deduzido */
extern char D_003E4E00[]; /* deduzido */
extern char D_003E4EC8[]; /* deduzido */
extern char D_003E4EE0[]; /* deduzido */
extern char D_003E5028[]; /* deduzido */
extern char D_003E5080[]; /* deduzido */
extern char D_003E5090[]; /* deduzido */
extern char D_003E50A0[]; /* deduzido */
extern char D_003E50B8[]; /* deduzido */
extern char D_003E5108[]; /* deduzido */
extern char D_003E5118[]; /* deduzido */
extern char D_003E5128[]; /* deduzido */
extern char D_003E5148[]; /* deduzido */
extern char D_003E5178[]; /* deduzido */
extern char D_003E52E0[]; /* deduzido */
extern char D_003E5370[]; /* deduzido */
extern char D_003E53B8[]; /* deduzido */
extern char D_003E53E8[]; /* deduzido */
extern char D_003E5400[]; /* deduzido */
extern char D_003E5418[]; /* deduzido */
extern char D_003E5460[]; /* deduzido */
extern char D_003E5478[]; /* deduzido */
extern char D_003E5620[]; /* deduzido */
extern char D_003E5630[]; /* deduzido */
extern char D_003E5658[]; /* deduzido */
extern char D_003E5680[]; /* deduzido */
extern char D_003E56A0[]; /* deduzido */
extern char D_003E5740[]; /* deduzido */
extern char D_003E57B8[]; /* deduzido */
extern char D_003E58D8[]; /* deduzido */
extern char D_003E58E8[]; /* deduzido */
extern char D_003E58F8[]; /* deduzido */
extern char D_003E59D8[]; /* deduzido */
extern char D_003E59E8[]; /* deduzido */
extern char D_003E5A08[]; /* deduzido */
extern char D_003E5A18[]; /* deduzido */
extern char D_003E5A28[]; /* deduzido */
extern char D_003E5A38[]; /* deduzido */
extern char D_003E5A48[]; /* deduzido */
extern char D_003E5AD0[]; /* deduzido */
extern char D_003E5AE0[]; /* deduzido */
extern char D_003E5AF0[]; /* deduzido */
extern char D_003E5B98[]; /* deduzido */
extern char D_003E5BF8[];
extern char D_003E5C28[]; /* deduzido */
extern char D_003E5C50[]; /* deduzido */
extern char D_003E5C80[]; /* deduzido */
extern char D_003E5CB0[];
extern char D_003E5CC8[]; /* deduzido */
extern char D_003E5D00[]; /* deduzido */
extern char D_003E5DA8[]; /* deduzido */
extern char D_003E5DB8[]; /* deduzido */
extern char D_003E5DC8[]; /* deduzido */
extern char D_003E5DE8[]; /* deduzido */
extern char D_003E5E10[]; /* deduzido */
extern char D_003E5E20[]; /* deduzido */
extern char D_003E5E40[]; /* deduzido */
extern char D_003E5E50[]; /* deduzido */
extern char D_003E5E60[]; /* deduzido */
extern char D_003E5F50[]; /* deduzido */
extern char D_003E5F60[]; /* deduzido */
extern char D_003E5FF0[]; /* deduzido */
extern char D_003E61B0[]; /* deduzido */
extern char D_003E61C0[]; /* deduzido */
extern char D_003E61E0[]; /* deduzido */
extern char D_003E61F0[]; /* deduzido */
extern char D_003E6200[]; /* deduzido */
extern char D_003E6210[]; /* deduzido */
extern char D_003E6250[]; /* deduzido */
extern char D_003E6260[]; /* deduzido */
extern char D_003E6290[]; /* deduzido */
extern char D_003E62B8[]; /* deduzido */
extern char D_003E62C8[]; /* deduzido */
extern char D_003E62D8[]; /* deduzido */
extern char D_003E6458[]; /* deduzido */
extern char D_003E6470[]; /* deduzido */
extern char D_003E6500[]; /* deduzido */
extern char D_003E6568[]; /* deduzido */
extern char D_003E6730[]; /* deduzido */
extern char D_003E6BF8[]; /* deduzido */
extern char D_003E6C98[]; /* deduzido */
extern char D_003E6CA8[];
extern char D_003E6CB8[];
extern char D_003E6D10[]; /* deduzido */
extern char D_003E6D88[]; /* deduzido */
extern char D_003E6EE8[]; /* deduzido */
extern char D_003E6EF8[]; /* deduzido */
extern char D_003E6F08[]; /* deduzido */
extern char D_003E6F18[]; /* deduzido */
extern char D_003E6F28[]; /* deduzido */
extern char D_003E7190[]; /* deduzido */
extern char D_003E71B0[]; /* deduzido */
extern char D_003E71C0[]; /* deduzido */
extern char D_003E71F0[]; /* deduzido */
extern char D_003E7298[]; /* deduzido */
extern char D_003E72E8[]; /* deduzido */
extern char D_003E7310[]; /* deduzido */
extern char D_003E7328[]; /* deduzido */
extern char D_003E7338[]; /* deduzido */
extern char D_003E7360[]; /* deduzido */
extern char D_003E73A8[]; /* deduzido */
extern char D_003E73B8[]; /* deduzido */
extern char D_003E73C8[]; /* deduzido */
extern char D_003E73F8[]; /* deduzido */
extern char D_003E7418[]; /* deduzido */
extern char D_003E7440[]; /* deduzido */
extern char D_003E7460[]; /* deduzido */
extern char D_003E7470[]; /* deduzido */
extern char D_003E7480[]; /* deduzido */
extern char D_003E74A8[]; /* deduzido */
extern char D_003E7860[]; /* deduzido */
extern char D_003E7870[]; /* deduzido */
extern char D_003E7880[];
extern char D_003E7890[];
extern char D_003E78C0[]; /* deduzido */
extern char D_003E78F0[]; /* deduzido */
extern char D_003E7900[]; /* deduzido */
extern char D_003E7910[]; /* deduzido */
extern char D_003E7970[];
extern char D_003E7980[]; /* deduzido */
extern char D_003E79C0[]; /* deduzido */
extern void *D_003E7B58[4]; /* deduzido */
extern char D_003E7DA8[]; /* deduzido */
extern void *D_003E7EA0[4]; /* deduzido */
extern char D_003E7EB0[]; /* deduzido */
extern char D_003E7F60[]; /* deduzido */
extern char D_003E80D0[]; /* deduzido */
extern char D_003E80E0[]; /* deduzido */
extern char D_003E80F0[]; /* deduzido */
extern char D_003E8100[]; /* deduzido */
extern char D_003E8110[]; /* deduzido */
extern char D_003E8148[]; /* deduzido */
extern char D_003E8160[]; /* deduzido */
extern char D_003E8378[]; /* deduzido */
extern char D_003E8390[]; /* deduzido */
extern char D_003E83A0[]; /* deduzido */
extern char D_003E83B0[]; /* deduzido */
extern char D_003E83F0[]; /* deduzido */
extern char D_003E8430[]; /* deduzido */
extern char D_003E8440[]; /* deduzido */
extern char D_003E84B0[]; /* deduzido */
extern char D_003E84F0[]; /* deduzido */
extern char D_003E8500[]; /* deduzido */
extern char D_003E87A0[]; /* deduzido */
extern char D_003E87B0[]; /* deduzido */
extern char D_003E87C0[]; /* deduzido */
extern char D_003E8838[]; /* deduzido */
extern char D_003E8848[]; /* deduzido */
extern char D_003E88C0[];
extern char D_003E88D8[]; /* deduzido */
extern char D_003E8900[]; /* deduzido */
extern char D_003E8910[]; /* deduzido */
extern char D_003E8920[]; /* deduzido */
extern char D_003E8970[]; /* deduzido */
extern char D_003E8980[]; /* deduzido */
extern char D_003E8990[]; /* deduzido */
extern char D_003E89A8[]; /* deduzido */
extern char D_003E89E8[]; /* deduzido */
extern char D_003E89F8[]; /* deduzido */
extern char D_003E8A08[]; /* deduzido */
extern char D_003E8A18[]; /* deduzido */
extern char D_003E8A28[]; /* deduzido */
extern char D_003E8A40[]; /* deduzido */
extern char D_003E8C48[]; /* deduzido */
extern char D_003E8C70[]; /* deduzido */
extern char D_003E8CA0[]; /* deduzido */
extern void *D_003E8CB0[4]; /* deduzido */
extern char D_003E8CC0[]; /* deduzido */
extern char D_003E8CD0[]; /* deduzido */
extern char D_003E8CE0[]; /* deduzido */
extern char D_003E8D20[]; /* deduzido */
extern char D_003E8D78[]; /* deduzido */
extern char D_003E8E68[]; /* deduzido */
extern char D_003E8E78[]; /* deduzido */
extern char D_003E8EF0[]; /* deduzido */
extern char D_003E9088[]; /* deduzido */
extern char D_003E90A8[]; /* deduzido */
extern char D_003E9118[]; /* deduzido */
extern char D_003E9138[];
extern char D_003E9170[];
extern char D_003E94D0[]; /* deduzido */
extern char D_003E9778[]; /* deduzido */
extern char D_003E98B8[]; /* deduzido */
extern char D_003E98C8[]; /* deduzido */
extern char D_003E98D8[]; /* deduzido */
extern char D_003E9928[];
extern char D_003E9948[]; /* deduzido */
extern char D_003E9998[]; /* deduzido */
extern char D_003E9A70[]; /* deduzido */
extern char D_003E9BA0[]; /* deduzido */
extern char D_003E9C20[];
extern char D_003E9C58[];
extern char D_003E9D80[]; /* deduzido */
extern char D_003E9DA8[]; /* deduzido */
extern char D_003E9E28[]; /* deduzido */
extern char D_003E9E48[]; /* deduzido */
extern char D_003E9E58[]; /* deduzido */
extern char D_003E9EF8[];
extern char D_003E9F18[]; /* deduzido */
extern char D_003E9F40[]; /* deduzido */
extern char D_003E9F68[]; /* deduzido */
extern char D_003E9F90[]; /* deduzido */
extern char D_003E9FF0[]; /* deduzido */
extern char D_003EA000[]; /* deduzido */
extern char D_003EA070[]; /* deduzido */
extern char D_003EA360[]; /* deduzido */
extern char D_003EA3B0[]; /* deduzido */
extern char D_003EA508[]; /* deduzido */
extern char D_003EA588[];
extern char D_003EA5C0[];
extern char D_003EA6E0[]; /* deduzido */
extern void *D_003EA700[4]; /* deduzido */
extern char D_003EA728[]; /* deduzido */
extern char D_003EA750[]; /* deduzido */
extern char D_003EA778[]; /* deduzido */
extern char D_003EA7B0[]; /* deduzido */
extern char D_003EA7C0[]; /* deduzido */
extern char D_003EA7D0[]; /* deduzido */
extern char D_003EA820[]; /* deduzido */
extern char D_003EA870[]; /* deduzido */
extern char D_003EAA58[];
extern char D_003EAA78[]; /* deduzido */
extern char D_003EAAD0[]; /* deduzido */
extern char D_003EAAF8[]; /* deduzido */
extern char D_003EAB20[]; /* deduzido */
extern char D_003EAB70[]; /* deduzido */
extern char D_003EAC58[]; /* deduzido */
extern char D_003EAEA0[]; /* deduzido */
extern char D_003EB1F0[]; /* deduzido */
extern char D_003EB200[]; /* deduzido */
extern char D_003EB238[]; /* deduzido */
extern char D_003EB248[]; /* deduzido */
extern char D_003EB270[]; /* deduzido */
extern char D_003EB320[]; /* deduzido */
extern char D_003EB330[]; /* deduzido */
extern char D_003EB340[]; /* deduzido */
extern char D_003EB440[]; /* deduzido */
extern char D_003EB480[]; /* deduzido */
extern char D_003EB498[]; /* deduzido */
extern char D_003EB4B0[]; /* deduzido */
extern char D_003EB510[]; /* deduzido */
extern char D_003EB520[];
extern char D_003EB5A8[]; /* deduzido */
extern char D_003EB5B8[];
extern char D_003EB5C8[]; /* deduzido */
extern char D_003EB5D8[]; /* deduzido */
extern char D_003EB5E8[]; /* deduzido */
extern char D_003EB650[]; /* deduzido */
extern char D_003EB7A0[]; /* deduzido */
extern char D_003EB7B0[]; /* deduzido */
extern char D_003EB7C0[]; /* deduzido */
extern char D_003EB7D0[]; /* deduzido */
extern char D_003EB7E0[]; /* deduzido */
extern char D_003EB820[]; /* deduzido */
extern char D_003EB858[]; /* deduzido */
extern char D_003EB9D0[]; /* deduzido */
extern char D_003EBA30[]; /* deduzido */
extern char D_003EBA40[]; /* deduzido */
extern char D_003EBAA8[];
extern char D_003EBBE0[]; /* deduzido */
extern char D_003EBBF8[]; /* deduzido */
extern char D_003EBC80[]; /* deduzido */
extern char D_003EBC90[]; /* deduzido */
extern char D_003EBCD8[]; /* deduzido */
extern char D_003EBCE8[]; /* deduzido */
extern char D_003EBE80[]; /* deduzido */
extern char D_003EC050[]; /* deduzido */
extern char D_003EC068[]; /* deduzido */
extern char D_003EC090[]; /* deduzido */
extern char D_003EC0A0[]; /* deduzido */
extern char D_003EC0B0[]; /* deduzido */
extern char D_003EC0C0[]; /* deduzido */
extern char D_003EC0D0[]; /* deduzido */
extern char D_003EC110[]; /* deduzido */
extern char D_003EC1C0[]; /* deduzido */
extern char D_003EC1F0[]; /* deduzido */
extern char D_003EC200[]; /* deduzido */
extern char D_003EC210[]; /* deduzido */
extern char D_003EC220[]; /* deduzido */
extern char D_003EC240[]; /* deduzido */
extern char D_003EC278[]; /* deduzido */
extern char D_003EC288[]; /* deduzido */
extern char D_003EC298[]; /* deduzido */
extern char D_003EC2A8[]; /* deduzido */
extern char D_003EC2B8[]; /* deduzido */
extern char D_003EC2C8[]; /* deduzido */
extern char D_003EC2D8[]; /* deduzido */
extern char D_003EC2E8[]; /* deduzido */
extern char D_003EC310[]; /* deduzido */
extern char D_003EC320[]; /* deduzido */
extern char D_003EC330[]; /* deduzido */
extern char D_003EC340[]; /* deduzido */
extern char D_003EC360[]; /* deduzido */
extern char D_003EC370[]; /* deduzido */
extern char D_003EC380[]; /* deduzido */
extern char D_003EC390[]; /* deduzido */
extern char D_003EC3A0[]; /* deduzido */
extern char D_003EC3B0[]; /* deduzido */
extern char D_003EC3C0[]; /* deduzido */
extern char D_003EC3D0[]; /* deduzido */
extern char D_003EC3E0[]; /* deduzido */
extern char D_003EC3F0[]; /* deduzido */
extern char D_003EC400[]; /* deduzido */
extern char D_003EC420[]; /* deduzido */
extern char D_003EC448[]; /* deduzido */
extern char D_003EC508[]; /* deduzido */
extern char D_003EC528[]; /* deduzido */
extern char D_003EC548[]; /* deduzido */
extern char D_003EC578[]; /* deduzido */
extern char D_003EC588[]; /* deduzido */
extern char D_003EC598[]; /* deduzido */
extern char D_003EC5B8[]; /* deduzido */
extern char D_003EC5C8[]; /* deduzido */
extern char D_003EC5E8[]; /* deduzido */
extern char D_003EC5F8[]; /* deduzido */
extern char D_003EC608[]; /* deduzido */
extern char D_003EC618[]; /* deduzido */
extern char D_003EC628[]; /* deduzido */
extern char D_003EC640[]; /* deduzido */
extern char D_003EC660[]; /* deduzido */
extern char D_003EC6C0[]; /* deduzido */
extern char D_003EC6E0[]; /* deduzido */
extern char D_003EC718[]; /* deduzido */
extern char D_003EC7C8[]; /* deduzido */
extern char D_003EC838[]; /* deduzido */
extern char D_003ECCD8[];
extern char D_003ECE90[]; /* deduzido */
extern char D_003ECFD0[]; /* deduzido */
extern char D_003ECFF8[]; /* deduzido */
extern char D_003ED0E8[]; /* deduzido */
extern char D_003ED460[]; /* deduzido */
extern char D_003ED480[]; /* deduzido */
extern char D_003ED4D0[]; /* deduzido */
extern char D_003ED5C8[]; /* deduzido */
extern char D_003ED5D8[]; /* deduzido */
extern char D_003ED668[]; /* deduzido */
extern char D_003ED678[]; /* deduzido */
extern char D_003ED6D8[]; /* deduzido */
extern char D_003ED728[]; /* deduzido */
extern char D_003ED778[]; /* deduzido */
extern char D_003ED798[]; /* deduzido */
extern char D_003ED7B0[]; /* deduzido */
extern char D_003ED7D8[]; /* deduzido */
extern char D_003ED8B8[]; /* deduzido */
extern char D_003ED8C8[]; /* deduzido */
extern char D_003ED8F0[]; /* deduzido */
extern char D_003ED978[]; /* deduzido */
extern char D_003ED9F0[]; /* deduzido */
extern char D_003EDA98[]; /* deduzido */
extern char D_003EDBA0[]; /* deduzido */
extern char D_003EDBC8[]; /* deduzido */
extern char D_003EDC20[]; /* deduzido */
extern char D_003EDC48[]; /* deduzido */
extern char D_003EDC88[]; /* deduzido */
extern char D_003EDCB0[]; /* deduzido */
extern char D_003EDCE0[]; /* deduzido */
extern char D_003EDD58[]; /* deduzido */
extern char D_003EDDC8[]; /* deduzido */
extern char D_003EDDE8[]; /* deduzido */
extern char D_003EE150[]; /* deduzido */
extern char D_003EE190[]; /* deduzido */
extern char D_003EE1A0[]; /* deduzido */
extern char D_003EE1B0[]; /* deduzido */
extern char D_003EE1D8[]; /* deduzido */
extern char D_003EE1E8[]; /* deduzido */
extern char D_003EE228[]; /* deduzido */
extern char D_003EE260[]; /* deduzido */
extern char D_003EE270[]; /* deduzido */
extern char D_003EE2E0[]; /* deduzido */
extern char D_003EE300[]; /* deduzido */
extern char D_003EE310[]; /* deduzido */
extern char D_003EE3A0[]; /* deduzido */
extern char D_003EE3D0[]; /* deduzido */
extern char D_003EE3E0[]; /* deduzido */
extern char D_003EE430[]; /* deduzido */
extern char D_003EE440[]; /* deduzido */
extern char D_003EE450[]; /* deduzido */
extern void *D_003EE4C8[6]; /* deduzido */
extern char D_003EE4F8[]; /* deduzido */
extern char D_003EE528[]; /* deduzido */
extern char D_003EE538[]; /* deduzido */
extern char D_003EE568[]; /* deduzido */
extern char D_003EE598[]; /* deduzido */
extern char D_003EE5B8[]; /* deduzido */
extern char D_003EE5C8[]; /* deduzido */
extern char D_003EE5D8[]; /* deduzido */
extern char D_003EE648[]; /* deduzido */
extern char D_003EE658[]; /* deduzido */
extern char D_003EE668[]; /* deduzido */
extern void *D_003EE6D0[6]; /* deduzido */
extern void *D_003EE6F8[4]; /* deduzido */
extern char D_003EE728[]; /* deduzido */
extern char D_003EE738[]; /* deduzido */
extern char D_003EE748[]; /* deduzido */
extern char D_003EE758[]; /* deduzido */
extern char D_003EE768[]; /* deduzido */
extern char D_003EE798[]; /* deduzido */
extern char D_003EE7D8[]; /* deduzido */
extern char D_003EE7E8[]; /* deduzido */
extern char D_003EE820[]; /* deduzido */
extern char D_003EE838[]; /* deduzido */
extern char D_003EE848[]; /* deduzido */
extern char D_003EE858[]; /* deduzido */
extern char D_003EE868[]; /* deduzido */
extern char D_003EE878[]; /* deduzido */
extern char D_003EE8B8[]; /* deduzido */
extern char D_003EE938[]; /* deduzido */
extern char D_003EE960[]; /* deduzido */
extern char D_003EE998[]; /* deduzido */
extern char D_003EE9C0[]; /* deduzido */
extern char D_003EE9D0[]; /* deduzido */
extern char D_003EE9E0[]; /* deduzido */
extern char D_003EE9F0[]; /* deduzido */
extern char D_003EEA18[]; /* deduzido */
extern char D_003EEA28[]; /* deduzido */
extern char D_003EEA78[]; /* deduzido */
extern char D_003EEA88[]; /* deduzido */
extern char D_003EEA98[]; /* deduzido */
extern char D_003EEB00[]; /* deduzido */
extern char D_003EEB10[]; /* deduzido */
extern char D_003EEB38[]; /* deduzido */
extern char D_003EEB68[]; /* deduzido */
extern char D_003EEB98[]; /* deduzido */
extern char D_003EEBE0[]; /* deduzido */
extern char D_003EEC48[]; /* deduzido */
extern char D_003EEC68[]; /* deduzido */
extern char D_003EECA0[]; /* deduzido */
extern char D_003EECB0[]; /* deduzido */
extern char D_003EECC0[]; /* deduzido */
extern char D_003EED20[]; /* deduzido */
extern char D_003EEDA0[]; /* deduzido */
extern char D_003EEDD0[]; /* deduzido */
extern char D_003EEDE0[]; /* deduzido */
extern char D_003EEDF0[]; /* deduzido */
extern char D_003EEE00[]; /* deduzido */
extern char D_003EEE10[]; /* deduzido */
extern char D_003EEE38[]; /* deduzido */
extern char D_003EEE70[]; /* deduzido */
extern char D_003EEE80[]; /* deduzido */
extern char D_003EEE90[]; /* deduzido */
extern char D_003EEF00[]; /* deduzido */
extern char D_003EEF40[]; /* deduzido */
extern char D_003EEF50[]; /* deduzido */
extern char D_003EEF78[]; /* deduzido */
extern char D_003EEFA0[]; /* deduzido */
extern char D_003EEFB0[]; /* deduzido */
extern char D_003EF008[]; /* deduzido */
extern char D_003EF018[]; /* deduzido */
extern char D_003EF028[]; /* deduzido */
extern char D_003EF050[]; /* deduzido */
extern char D_003EF060[]; /* deduzido */
extern char D_003EF120[]; /* deduzido */
extern char D_003EF258[]; /* deduzido */
extern char D_003EF280[]; /* deduzido */
extern char D_003EF340[]; /* deduzido */
extern char D_003EF388[]; /* deduzido */
extern void (*D_003EF460[6])(); /* deduzido */
extern void (*D_003EF478[6])(); /* deduzido */
extern void (*D_003EF490[6])(); /* deduzido */
extern char D_003EF4A8[];
extern char D_003EF4C0[];
extern char D_003EF4D8[];
extern char D_003EF530[]; /* deduzido */
extern void (*D_003EF5F8[4])(); /* deduzido */
extern void (*D_003EF608[4])(); /* deduzido */
extern void (*D_003EF618[4])(); /* deduzido */
extern void (*D_003EF628[4])(); /* deduzido */
extern void (*D_003EF638[4])(); /* deduzido */
extern void (*D_003EF648[4])(); /* deduzido */
extern void (*D_003EF658[4])(); /* deduzido */
extern char D_003EF6C8[]; /* deduzido */
extern char D_003EF6F8[]; /* deduzido */
extern char D_003EF710[];
extern char D_003EF728[];
extern char D_003EF740[]; /* deduzido */
extern char D_003EF898[]; /* deduzido */
extern char D_003EF930[]; /* deduzido */
extern char D_003EF978[]; /* deduzido */
extern char D_003EF9D8[]; /* deduzido */
extern char D_003EF9E0[]; /* deduzido */
extern char D_003EF9E8[]; /* deduzido */
extern char D_003EFA18[]; /* deduzido */
extern char D_003EFA20[]; /* deduzido */
extern char D_003EFA78[]; /* deduzido */
extern char D_003EFA88[]; /* deduzido */
extern char D_003EFA98[]; /* deduzido */
extern char D_003EFAC0[]; /* deduzido */
extern char D_003EFAE0[]; /* deduzido */
extern char D_003EFAF8[]; /* deduzido */
extern char D_003EFB08[]; /* deduzido */
extern char D_003EFB30[]; /* deduzido */
extern char D_003EFB58[]; /* deduzido */
extern char D_003EFB90[]; /* deduzido */
extern char D_003EFBB8[]; /* deduzido */
extern char D_003EFBD0[]; /* deduzido */
extern char D_003EFD80[]; /* deduzido */
extern char D_003EFE30[]; /* deduzido */
extern char D_003EFE70[]; /* deduzido */
extern char D_003EFEB0[]; /* deduzido */
extern char D_003EFF60[]; /* deduzido */
extern char D_003EFF78[]; /* deduzido */
extern char D_003EFFF0[]; /* deduzido */
extern char D_003EFFF8[]; /* deduzido */
extern char D_003F01B8[]; /* deduzido */
extern char D_003F01C8[]; /* deduzido */
extern char D_003F01F0[]; /* deduzido */
extern char D_003F0200[]; /* deduzido */
extern char D_003F0278[]; /* deduzido */
extern char D_003F0288[]; /* deduzido */
extern char D_003F04E0[]; /* deduzido */
extern char D_003F0508[]; /* deduzido */
extern char D_003F4CE0[]; /* deduzido */
extern char D_003F4D00[]; /* deduzido */
extern char D_003F4D30[]; /* deduzido */
extern char D_003F4D40[]; /* deduzido */
extern char D_003F4D48[]; /* deduzido */
extern char D_003F4D50[]; /* deduzido */
extern char D_003F4D60[]; /* deduzido */
extern char D_003F4D80[]; /* deduzido */
extern f32 D_003F4ED0[4]; /* deduzido */
extern f32 D_003F5320[2]; /* deduzido */
extern f32 D_003F5328[2]; /* deduzido */
extern f32 D_003F5A28[3]; /* deduzido */
extern f32 D_003F5A34; /* deduzido */
extern s16 D_003F5B90[24]; /* deduzido */
extern char D_003F6000[]; /* deduzido */
extern char D_003F6008[]; /* deduzido */
extern char D_003F6100[]; /* deduzido */
extern char D_003F61E8[]; /* deduzido */
extern char D_003F63D8[]; /* deduzido */
extern char D_003F6D00[]; /* deduzido */
extern char D_003F6D08[]; /* deduzido */
extern char D_003F6D20[]; /* deduzido */
extern char D_003F6D28[]; /* deduzido */
extern char D_003F6D30[]; /* deduzido */
extern char D_003F6D38[];
extern char D_003F6D40[];
extern char D_003F6D58[]; /* deduzido */
extern char D_003F6D68[]; /* deduzido */
extern char D_003F6D70[]; /* deduzido */
extern char D_003F6D78[]; /* deduzido */
extern char D_003F6D80[]; /* deduzido */
extern char D_003F6D88[]; /* deduzido */
extern char D_003F6D90[]; /* deduzido */
extern char D_003F6D98[]; /* deduzido */
extern char D_003F6DA0[]; /* deduzido */
extern char D_003F6DA8[]; /* deduzido */
extern char D_003F6DB0[]; /* deduzido */
extern char D_003F6DB8[]; /* deduzido */
extern char D_003F6DC0[]; /* deduzido */
extern char D_003F6DC8[]; /* deduzido */
extern char D_003F6DD0[]; /* deduzido */
extern char D_003F6DD8[]; /* deduzido */
extern char D_003F6DE0[]; /* deduzido */
extern f32 D_003F6DEC[3]; /* deduzido */
extern int D_003F6DF8;
extern char D_003F6E00[]; /* deduzido */
extern int D_003F6E08;
extern int D_003F6E0C;
extern int D_003F6E10;
extern char D_003F6E18[]; /* deduzido */
extern char D_003F6E38[]; /* deduzido */
extern int D_003F6E40; /* debug_infinite_energy: Energia infinita (debug, nunca gravado; 0) */
extern int D_003F6E44; /* debug_invincibility: Invencibilidade (debug, nunca gravado; 0) */
extern char D_003F6E50[]; /* deduzido */
extern char D_003F6E60[]; /* deduzido */
extern char D_003F6E68[]; /* deduzido */
extern char D_003F6E70[]; /* deduzido */
extern char D_003F6E80[]; /* deduzido */
extern int D_003F6EC4;
extern int D_003F6ECC;
extern int D_003F6ED0;
extern int D_003F6ED8;
extern int D_003F6EE0;
extern f32 D_003F6EE8; /* deduzido */
extern f32 D_003F6EEC; /* deduzido */
extern f32 D_003F6EF0[2]; /* deduzido */
extern int D_003F6EF8;
extern int D_003F6F04;
extern char D_003F6F10[]; /* deduzido */
extern char D_003F6F18[]; /* deduzido */
extern char D_003F6F20[]; /* deduzido */
extern char D_003F6F28[]; /* deduzido */
extern char D_003F6F38;
extern struct Ram_D_003F6F50 D_003F6F50; /* stage_load_counter */
extern char D_003F6F60[]; /* deduzido */
extern char D_003F6F68[]; /* deduzido */
extern char D_003F6FC8[]; /* deduzido */
extern char D_003F6FD8[]; /* deduzido */
extern char D_003F6FE8[]; /* deduzido */
extern char D_003F6FF0[]; /* deduzido */
extern char D_003F6FF8[]; /* deduzido */
extern char D_003F6FFE;
extern char D_003F7000[]; /* deduzido */
extern char D_003F7008[]; /* deduzido */
extern char D_003F7010[]; /* deduzido */
extern char D_003F7018[]; /* deduzido */
extern char D_003F7020[]; /* deduzido */
extern char D_003F7028[]; /* deduzido */
extern char D_003F7030[]; /* deduzido */
extern char D_003F7038[]; /* deduzido */
extern char D_003F7040[]; /* deduzido */
extern char D_003F7048[]; /* deduzido */
extern char D_003F7050[]; /* deduzido */
extern char D_003F7058[]; /* deduzido */
extern char D_003F7060[]; /* deduzido */
extern char D_003F7068[]; /* deduzido */
extern char D_003F7070[]; /* deduzido */
extern char D_003F7078[]; /* deduzido */
extern char D_003F7080[]; /* deduzido */
extern char D_003F7088[]; /* deduzido */
extern char D_003F7090[]; /* deduzido */
extern char D_003F7098[]; /* deduzido */
extern char D_003F70A0[]; /* deduzido */
extern char D_003F70A8[]; /* deduzido */
extern char D_003F70B0[]; /* deduzido */
extern char D_003F70B8[]; /* deduzido */
extern char D_003F70C0[]; /* deduzido */
extern char D_003F70C8[]; /* deduzido */
extern char D_003F70D0[]; /* deduzido */
extern char D_003F70D8[]; /* deduzido */
extern char D_003F70E0[]; /* deduzido */
extern char D_003F70E8[]; /* deduzido */
extern char D_003F70F0[]; /* deduzido */
extern char D_003F70F8[]; /* deduzido */
extern char D_003F7100[]; /* deduzido */
extern char D_003F7108[]; /* deduzido */
extern char D_003F7110[]; /* deduzido */
extern char D_003F7118[]; /* deduzido */
extern char D_003F7120[]; /* deduzido */
extern char D_003F7128[]; /* deduzido */
extern char D_003F7130[]; /* deduzido */
extern char D_003F7138[]; /* deduzido */
extern char D_003F7140[]; /* deduzido */
extern char D_003F7148[]; /* deduzido */
extern char D_003F7150[]; /* deduzido */
extern char D_003F7158[]; /* deduzido */
extern char D_003F7160[]; /* deduzido */
extern char D_003F7168[]; /* deduzido */
extern char D_003F7170[]; /* deduzido */
extern int D_003F7178;
extern int D_003F7184;
extern char D_003F7190[]; /* deduzido */
extern char D_003F7198[]; /* deduzido */
extern char D_003F71A0[]; /* deduzido */
extern char D_003F71A8[]; /* deduzido */
extern char D_003F71B8[]; /* deduzido */
extern char D_003F71C0[]; /* deduzido */
extern char D_003F71C8[]; /* deduzido */
extern char D_003F71D0[]; /* deduzido */
extern char D_003F7208[]; /* deduzido */
extern char D_003F7218[]; /* deduzido */
extern char D_003F7220[]; /* deduzido */
extern char D_003F7228[]; /* deduzido */
extern char D_003F7238[]; /* deduzido */
extern char D_003F7248[]; /* deduzido */
extern char D_003F7258[]; /* deduzido */
extern char D_003F7260[]; /* deduzido */
extern char D_003F7268[]; /* deduzido */
extern char D_003F7270[];
extern unsigned int D_003F7278;
extern unsigned int D_003F727C;
extern int D_003F7288;
extern int D_003F728C;
extern int D_003F7294;
extern char D_003F72C4;
extern int D_003F72D0;
extern int D_003F72D4;
extern int D_003F72D8;
extern int D_003F72DC;
extern volatile int D_003F72E0;
extern volatile unsigned char D_003F72E4;
extern char D_003F72F0[]; /* deduzido */
extern char D_003F7308[]; /* deduzido */
extern char D_003F7310[]; /* deduzido */
extern int D_003F7318;
extern int D_003F731C; /* not_two_player_flag_a [hipotese]: NAO e modo 2 jogadores: alterna 0/1 dentro do quadro e vale 0 nos savestates de 2P (96-99) */
extern int D_003F7334;
extern int D_003F7338;
extern char D_003F7340[]; /* deduzido */
extern char D_003F7358[]; /* deduzido */
extern int D_003F7370;
extern float D_003F737C;
extern int D_003F7388;
extern char D_003F738C;
extern char D_003F738D;
extern char D_003F7390[]; /* deduzido */
extern char D_003F7398[]; /* deduzido */
extern char D_003F73A8[]; /* deduzido */
extern char D_003F73B0[]; /* deduzido */
extern char D_003F73B8[]; /* deduzido */
extern char D_003F73C0[]; /* deduzido */
extern char D_003F73C8[]; /* deduzido */
extern char D_003F73D0[]; /* deduzido */
extern char D_003F73E8[]; /* deduzido */
extern int D_003F7414;
extern int D_003F7418;
extern char D_003F7420[]; /* deduzido */
extern char D_003F7428[]; /* deduzido */
extern char D_003F7430[]; /* deduzido */
extern char D_003F7438[]; /* deduzido */
extern char D_003F7440[]; /* deduzido */
extern char D_003F7448[]; /* deduzido */
extern char D_003F7450[]; /* deduzido */
extern char D_003F7458[]; /* deduzido */
extern char D_003F7460[]; /* deduzido */
extern char D_003F7468[]; /* deduzido */
extern char D_003F7498[]; /* deduzido */
extern char D_003F74A0[]; /* deduzido */
extern char D_003F74A8[]; /* deduzido */
extern char D_003F74B0[]; /* deduzido */
extern char D_003F74F8[]; /* deduzido */
extern char D_003F7500[]; /* deduzido */
extern char D_003F7508[]; /* deduzido */
extern char D_003F7510[]; /* deduzido */
extern char D_003F7518[]; /* deduzido */
extern int D_003F759C;
extern int D_003F75A0;
extern int D_003F75AC;
extern int D_003F75B4;
extern int D_003F75B8;
extern f32 D_003F75C8[4]; /* deduzido */
extern float D_003F75D8;
extern s16 D_003F75DC[6]; /* deduzido */
extern f32 D_003F75E8; /* deduzido */
extern f32 D_003F75EC; /* deduzido */
extern f32 D_003F75F0; /* deduzido */
extern short D_003F75F4;
extern int D_003F75F8;
extern int D_003F7600;
extern int D_003F7604; /* difficulty: Dificuldade (1 = Easy, 2 = Medium, 3 = Hard, 4 = Elite, 5 = Superhero) | Difficulty; 1 = Easy; 2 = Medium; 3 = Hard; 4 = Elite; 5 = Superhero */
extern f32 D_003F7608[2]; /* deduzido */
extern char D_003F7618[]; /* deduzido */
extern char D_003F7620[]; /* deduzido */
extern char D_003F7628[]; /* deduzido */
extern char D_003F7630[]; /* deduzido */
extern char D_003F7638[]; /* deduzido */
extern char D_003F7640[]; /* deduzido */
extern char D_003F7660[]; /* deduzido */
extern char D_003F7668[]; /* deduzido */
extern char D_003F7670[]; /* deduzido */
extern char D_003F7680[]; /* deduzido */
extern char D_003F7688[]; /* deduzido */
extern char D_003F7690[]; /* deduzido */
extern char D_003F76A0[]; /* deduzido */
extern char D_003F76B8[]; /* deduzido */
extern char D_003F76C0[]; /* deduzido */
extern char D_003F76C8[]; /* deduzido */
extern char D_003F76D0[]; /* deduzido */
extern char D_003F76D8[]; /* deduzido */
extern char D_003F76E0[]; /* deduzido */
extern char D_003F76E8[]; /* deduzido */
extern char D_003F76F0[]; /* deduzido */
extern char D_003F76F8[]; /* deduzido */
extern char D_003F7700[]; /* deduzido */
extern char D_003F7708[]; /* deduzido */
extern char D_003F7738[]; /* deduzido */
extern char D_003F7740[]; /* deduzido */
extern char D_003F7748[]; /* deduzido */
extern char D_003F7768[]; /* deduzido */
extern char D_003F7770[]; /* deduzido */
extern char D_003F7778[]; /* deduzido */
extern char D_003F7780[]; /* deduzido */
extern char D_003F7788[]; /* deduzido */
extern char D_003F7790[]; /* deduzido */
extern char D_003F7798[]; /* deduzido */
extern char D_003F77A0[]; /* deduzido */
extern char D_003F77A8[]; /* deduzido */
extern char D_003F77B0[]; /* deduzido */
extern char D_003F77B8[]; /* deduzido */
extern char D_003F77C0[]; /* deduzido */
extern char D_003F77C8[]; /* deduzido */
extern char D_003F77D0[]; /* deduzido */
extern char D_003F77F8[]; /* deduzido */
extern char D_003F7820[]; /* deduzido */
extern char D_003F7828[]; /* deduzido */
extern char D_003F7830[]; /* deduzido */
extern char D_003F7838[]; /* deduzido */
extern char D_003F7840[]; /* deduzido */
extern float D_003F7848;
extern float D_003F784C;
extern int D_003F7850;
extern char D_003F7858[]; /* deduzido */
extern int D_003F786C; /* in_a_menu: Em menu (1 = pausa e TODOS os submenus: boosts, equipar, power, bio, log, loja; 0 = jogando). | In a menu; 0 = gameplay; 1 = pause menu and all sub-menus (Boosts, Power, Bio, Log, Unlockables); Drops to 0 for ~3 s while switching screens */
extern int D_003F7870;
extern int D_003F7874;
extern int D_003F7878;
extern int D_003F7880;
extern int D_003F7884;
extern int D_003F7888;
extern char D_003F7890;
extern char D_003F78BF;
extern int D_003F78C0;
extern int D_003F78D4;
extern short D_003F7982;
extern char D_003F798C;
extern char D_003F7998[]; /* deduzido */
extern char D_003F79A8[];
extern void *D_003F79B0;
extern char D_003F79B8[]; /* deduzido */
extern char D_003F79C8[]; /* deduzido */
extern char D_003F79D0[];
extern char D_003F79F0[]; /* deduzido */
extern char D_003F7A18[]; /* deduzido */
extern char D_003F7A20[]; /* deduzido */
extern char D_003F7AA0[]; /* deduzido */
extern char D_003F7AD8[]; /* deduzido */
extern int D_003F7AE8;
extern char D_003F7AF0[];
extern int D_003F7AF8;
extern int D_003F7AFC;
extern float D_003F7B00;
extern int D_003F7B04;
extern int D_003F7B08;
extern int D_003F7B0C;
extern float D_003F7B10;
extern int D_003F7B20;
extern int D_003F7B24;
extern int D_003F7B28;
extern int D_003F7B2C;
extern char D_003F7B50[]; /* deduzido */
extern char D_003F7B68[]; /* deduzido */
extern char D_003F7B88[]; /* deduzido */
extern char D_003F7B90[]; /* deduzido */
extern char D_003F7B98[]; /* deduzido */
extern char D_003F7BA0[]; /* deduzido */
extern char D_003F7BA8[]; /* deduzido */
extern char D_003F7BC0;
extern char D_003F7BC1;
extern char D_003F7BC8[]; /* deduzido */
extern int D_003F7BD0;
extern int D_003F7BD4;
extern char D_003F7BD8;
extern char D_003F7BE0[]; /* deduzido */
extern char D_003F7BF0[]; /* deduzido */
extern char D_003F7BF8[];
extern int D_003F7C00;
extern char D_003F7C18[]; /* deduzido */
extern char D_003F7C28[]; /* deduzido */
extern char D_003F7C30[]; /* deduzido */
extern char D_003F7C38[]; /* deduzido */
extern char D_003F7C48[]; /* deduzido */
extern char D_003F7C58[]; /* deduzido */
extern char D_003F7C88[]; /* deduzido */
extern int D_003F7C90;
extern char D_003F7C98[];
extern char D_003F7CA8[]; /* deduzido */
extern int D_003F7CB4;
extern char D_003F7CC8[];
extern char D_003F7CD0[];
extern int D_003F7CD8;
extern int D_003F7D20;
extern char D_003F7D24;
extern int D_003F7D28;
extern void *D_003F7D2C;
extern int D_003F7D30;
extern float D_003F7D34;
extern float D_003F7D38;
extern int D_003F7D48;
extern char D_003F7D52;
extern char D_003F7D68[]; /* deduzido */
extern char D_003F7D78[];
extern char D_003F7D80[];
extern f32 D_003F7D98; /* deduzido */
extern int D_003F7D9C;
extern int D_003F7DA0;
extern long D_003F7DA8;
extern int D_003F7DB0;
extern int D_003F7DB4;
extern char D_003F7DB8[]; /* deduzido */
extern char D_003F7DC0[]; /* deduzido */
extern char D_003F7DD0[]; /* deduzido */
extern char D_003F7DD8[]; /* deduzido */
extern char D_003F7DE0[];
extern char D_003F7E90;
extern Slot__FUN_0018ad50 *D_003F7E9C;
extern Slot__FUN_0018ad50 *D_003F7EA0;
extern char D_003F7EB0[]; /* deduzido */
extern int D_003F7EE8;
extern char D_003F7EF0[];
extern char D_003F7EF8[]; /* deduzido */
extern char D_003F7F00[]; /* deduzido */
extern char D_003F7F08[]; /* deduzido */
extern char D_003F7F10[]; /* deduzido */
extern char D_003F7F18[];
extern char D_003F7F20[]; /* deduzido */
extern int D_003F7F30;
extern char D_003F7F38[];
extern char D_003F7F39;
extern int D_003F7F44;
extern char D_003F7F58[]; /* deduzido */
extern char D_003F7F68[];
extern char D_003F7F70[];
extern float D_003F7F88;
extern int D_003F7F90;
extern int D_003F7F98;
extern int D_003F7F9C;
extern int D_003F7FA0;
extern int D_003F7FAC;
extern f32 D_003F7FB8; /* deduzido */
extern float D_003F7FC0;
extern char D_003F7FC8[]; /* deduzido */
extern char D_003F7FD8[];
extern char D_003F7FF8[]; /* deduzido */
extern char D_003F8000[]; /* deduzido */
extern char D_003F8008[]; /* deduzido */
extern char D_003F8010[]; /* deduzido */
extern int D_003F8050;
extern char D_003F8054;
extern char D_003F8055;
extern int D_003F8070;
extern int D_003F8074;
extern char D_003F8080[]; /* deduzido */
extern char D_003F8088[];
extern char D_003F8098[]; /* deduzido */
extern char D_003F80A8[]; /* deduzido */
extern char D_003F80D0[]; /* deduzido */
extern char D_003F80D8[]; /* deduzido */
extern char D_003F80E0[]; /* deduzido */
extern char D_003F80F0[]; /* deduzido */
extern char D_003F80F8[]; /* deduzido */
extern char D_003F8100[]; /* deduzido */
extern char D_003F8108[]; /* deduzido */
extern char D_003F8110[]; /* deduzido */
extern char D_003F8128[]; /* deduzido */
extern char D_003F8130[]; /* deduzido */
extern char D_003F8138[]; /* deduzido */
extern char D_003F8148[]; /* deduzido */
extern char D_003F8150[]; /* deduzido */
extern char D_003F8158[]; /* deduzido */
extern char D_003F8160[]; /* deduzido */
extern char D_003F8168[]; /* deduzido */
extern char D_003F8170[]; /* deduzido */
extern char D_003F8178[]; /* deduzido */
extern char D_003F8180[]; /* deduzido */
extern char D_003F8188[]; /* deduzido */
extern char D_003F8190[]; /* deduzido */
extern char D_003F81A8[]; /* deduzido */
extern char D_003F81B8[]; /* deduzido */
extern char D_003F81C0[]; /* deduzido */
extern char D_003F81C8[]; /* deduzido */
extern char D_003F81D8[]; /* deduzido */
extern char D_003F81E0[]; /* deduzido */
extern char D_003F81E8[]; /* deduzido */
extern char D_003F81F0[]; /* deduzido */
extern char D_003F81F8[]; /* deduzido */
extern char D_003F8200[]; /* deduzido */
extern char D_003F8208[]; /* deduzido */
extern char D_003F8210[]; /* deduzido */
extern char D_003F8218[]; /* deduzido */
extern char D_003F8220[]; /* deduzido */
extern char D_003F8228[]; /* deduzido */
extern char D_003F8230[]; /* deduzido */
extern char D_003F8238[]; /* deduzido */
extern char D_003F8240[]; /* deduzido */
extern char D_003F8248[]; /* deduzido */
extern char D_003F8250[]; /* deduzido */
extern char D_003F8268[]; /* deduzido */
extern char D_003F8278[]; /* deduzido */
extern char D_003F8280[]; /* deduzido */
extern char D_003F8288[]; /* deduzido */
extern char D_003F8290[]; /* deduzido */
extern char D_003F8298[]; /* deduzido */
extern char D_003F82A0[]; /* deduzido */
extern char D_003F82A8[]; /* deduzido */
extern char D_003F82B0[]; /* deduzido */
extern char D_003F82B8[]; /* deduzido */
extern char D_003F82C0[]; /* deduzido */
extern char D_003F82C8[]; /* deduzido */
extern char D_003F82D0[]; /* deduzido */
extern char D_003F82D8[]; /* deduzido */
extern char D_003F82E0[]; /* deduzido */
extern char D_003F82E8[]; /* deduzido */
extern char D_003F82F0[]; /* deduzido */
extern char D_003F82F8[]; /* deduzido */
extern char D_003F8300[]; /* deduzido */
extern char D_003F8308[]; /* deduzido */
extern char D_003F8310[]; /* deduzido */
extern char D_003F8318[]; /* deduzido */
extern char D_003F8328[]; /* deduzido */
extern char D_003F8330[]; /* deduzido */
extern char D_003F8338[]; /* deduzido */
extern char D_003F8340[]; /* deduzido */
extern char D_003F8348[]; /* deduzido */
extern char D_003F8350[]; /* deduzido */
extern char D_003F8358[]; /* deduzido */
extern char D_003F8368[]; /* deduzido */
extern char D_003F8370[]; /* deduzido */
extern char D_003F8378[]; /* deduzido */
extern char D_003F8380[]; /* deduzido */
extern char D_003F8388[]; /* deduzido */
extern char D_003F8390[]; /* deduzido */
extern char D_003F8398[]; /* deduzido */
extern char D_003F83A0[]; /* deduzido */
extern char D_003F83A8[]; /* deduzido */
extern char D_003F83B8[]; /* deduzido */
extern char D_003F83C0[]; /* deduzido */
extern char D_003F83C8[]; /* deduzido */
extern char D_003F83D0[]; /* deduzido */
extern char D_003F83E0[]; /* deduzido */
extern char D_003F83E8[]; /* deduzido */
extern char D_003F83F0[]; /* deduzido */
extern char D_003F83F8[]; /* deduzido */
extern char D_003F8408[]; /* deduzido */
extern char D_003F8410[]; /* deduzido */
extern char D_003F8418[]; /* deduzido */
extern char D_003F8420[]; /* deduzido */
extern char D_003F8428[]; /* deduzido */
extern char D_003F8430[]; /* deduzido */
extern char D_003F8438[]; /* deduzido */
extern char D_003F8440[]; /* deduzido */
extern char D_003F8448[]; /* deduzido */
extern char D_003F8450;
extern char D_003F8451;
extern int D_003F8454;
extern int D_003F8458;
extern char D_003F845C;
extern char D_003F8498[]; /* deduzido */
extern char D_003F84B0[]; /* deduzido */
extern char D_003F84B8[]; /* deduzido */
extern char D_003F84C0[]; /* deduzido */
extern char D_003F84D0[]; /* deduzido */
extern char D_003F84D8[];
extern char D_003F84E0[];
extern char D_003F84E8[];
extern char D_003F8508[]; /* deduzido */
extern char D_003F8510[]; /* deduzido */
extern char D_003F8518[];
extern f32 D_003F8530; /* deduzido */
extern char D_003F8534;
extern int D_003F853C;
extern int D_003F8544;
extern f32 D_003F8548; /* deduzido */
extern f32 D_003F854C; /* deduzido */
extern f32 D_003F8560; /* deduzido */
extern f32 D_003F8564; /* deduzido */
extern char D_003F8568[]; /* deduzido */
extern char D_003F8570[]; /* deduzido */
extern f32 D_003F8594; /* deduzido */
extern char D_003F85A0[]; /* deduzido */
extern char D_003F85A8[]; /* deduzido */
extern char D_003F85C0[]; /* deduzido */
extern int D_003F85F8;
extern int D_003F85FC;
extern char D_003F8618[]; /* deduzido */
extern char D_003F8620[]; /* deduzido */
extern char D_003F86A0[]; /* deduzido */
extern char D_003F86A8[]; /* deduzido */
extern char D_003F86B0[]; /* deduzido */
extern char D_003F86B8[]; /* deduzido */
extern char D_003F86C0[]; /* deduzido */
extern char D_003F86C8[]; /* deduzido */
extern char D_003F86D0[]; /* deduzido */
extern char D_003F86D8[]; /* deduzido */
extern char D_003F86E0[]; /* deduzido */
extern char D_003F86E8[]; /* deduzido */
extern char D_003F86F0[]; /* deduzido */
extern char D_003F86F8[]; /* deduzido */
extern char D_003F8700[]; /* deduzido */
extern char D_003F8708[]; /* deduzido */
extern char D_003F8710[]; /* deduzido */
extern char D_003F8718[]; /* deduzido */
extern char D_003F8720[]; /* deduzido */
extern char D_003F8728[]; /* deduzido */
extern char D_003F8730[]; /* deduzido */
extern char D_003F8738[]; /* deduzido */
extern char D_003F8740[]; /* deduzido */
extern char D_003F8748[]; /* deduzido */
extern char D_003F8750[]; /* deduzido */
extern char D_003F8758[]; /* deduzido */
extern char D_003F8760[]; /* deduzido */
extern char D_003F8768[]; /* deduzido */
extern char D_003F8770[]; /* deduzido */
extern char D_003F8778[]; /* deduzido */
extern char D_003F8780[]; /* deduzido */
extern char D_003F8788[]; /* deduzido */
extern char D_003F8790[]; /* deduzido */
extern char D_003F8798[]; /* deduzido */
extern char D_003F87B8[]; /* deduzido */
extern char D_003F87C8[]; /* deduzido */
extern char D_003F87D0[]; /* deduzido */
extern char D_003F87D8[]; /* deduzido */
extern char D_003F87E0[]; /* deduzido */
extern char D_003F87E8[]; /* deduzido */
extern char D_003F87F0[]; /* deduzido */
extern void *D_003F87F8[2]; /* deduzido */
extern char D_003F8800[]; /* deduzido */
extern char D_003F8808[]; /* deduzido */
extern char D_003F8810[]; /* deduzido */
extern char D_003F8818[]; /* deduzido */
extern char D_003F8820[]; /* deduzido */
extern char D_003F8828[]; /* deduzido */
extern char D_003F8830[]; /* deduzido */
extern char D_003F8848[]; /* deduzido */
extern char D_003F8878[]; /* deduzido */
extern char D_003F8890[]; /* deduzido */
extern char D_003F8898[]; /* deduzido */
extern char D_003F88A8[]; /* deduzido */
extern char D_003F88B0[]; /* deduzido */
extern char D_003F88B8[]; /* deduzido */
extern char D_003F88C0[]; /* deduzido */
extern char D_003F8968[]; /* deduzido */
extern char D_003F8970[]; /* deduzido */
extern char D_003F8978[]; /* deduzido */
extern char D_003F8980[]; /* deduzido */
extern char D_003F8988[]; /* deduzido */
extern char D_003F8990[]; /* deduzido */
extern char D_003F8998[]; /* deduzido */
extern char D_003F89A0[]; /* deduzido */
extern char D_003F89A8[]; /* deduzido */
extern char D_003F89B0[]; /* deduzido */
extern char D_003F89C8[]; /* deduzido */
extern char D_003F89D0[]; /* deduzido */
extern char D_003F89D8[]; /* deduzido */
extern char D_003F89E0[]; /* deduzido */
extern char D_003F89E8[]; /* deduzido */
extern char D_003F89F0[]; /* deduzido */
extern char D_003F89F8[]; /* deduzido */
extern char D_003F8A18[]; /* deduzido */
extern char D_003F8A20[]; /* deduzido */
extern char D_003F8A48[]; /* deduzido */
extern char D_003F8A50[]; /* deduzido */
extern char D_003F8A58[]; /* deduzido */
extern char D_003F8A80[]; /* deduzido */
extern char D_003F8AA0[]; /* deduzido */
extern char D_003F8AB8[];
extern char D_003F8AC0[];
extern char D_003F8B00[];
extern char D_003F8B38[]; /* deduzido */
extern char D_003F8B40[]; /* deduzido */
extern int D_003F8B48;
extern char D_003F8B68[]; /* deduzido */
extern char D_003F8BB8[]; /* deduzido */
extern char D_003F8C08[]; /* deduzido */
extern char D_003F8C20[]; /* deduzido */
extern f32 D_003F8C34; /* deduzido */
extern int D_003F8C3C;
extern char D_003F8C40[]; /* deduzido */
extern char D_003F8C48[]; /* deduzido */
extern char D_003F8C50[]; /* deduzido */
extern char D_003F8C58[]; /* deduzido */
extern char D_003F8C80[]; /* deduzido */
extern char D_003F8C90[]; /* deduzido */
extern char D_003F8CA0[]; /* deduzido */
extern char D_003F8CB8[]; /* deduzido */
extern char D_003F8CC0[]; /* deduzido */
extern char D_003F8CE0[]; /* deduzido */
extern char D_003F8CE8[]; /* deduzido */
extern f32 D_003F8CF8; /* deduzido */
extern char D_003F8D20[]; /* deduzido */
extern char D_003F8D28[]; /* deduzido */
extern char D_003F8D40[]; /* deduzido */
extern char D_003F8D60[]; /* deduzido */
extern char D_003F8D68[]; /* deduzido */
extern char D_003F8D70[]; /* deduzido */
extern char D_003F8D88[]; /* deduzido */
extern char D_003F8DA0[]; /* deduzido */
extern f32 D_003F8DC4; /* deduzido */
extern f32 D_003F8DC8; /* deduzido */
extern f32 D_003F8DCC; /* deduzido */
extern s32 D_003F8DE8;
extern char D_003F8DF0[]; /* deduzido */
extern char D_003F8DF8[]; /* deduzido */
extern char D_003F8E00[]; /* deduzido */
extern char D_003F8E08[]; /* deduzido */
extern char D_003F8E10[]; /* deduzido */
extern char D_003F8E20[]; /* deduzido */
extern char D_003F8E28[]; /* deduzido */
extern char D_003F8E30[]; /* deduzido */
extern char D_003F8E68[]; /* deduzido */
extern char D_003F8E70[]; /* deduzido */
extern char D_003F8EB8[]; /* deduzido */
extern char D_003F8EC0[]; /* deduzido */
extern char D_003F8F98[]; /* deduzido */
extern char D_003F8FA0[]; /* deduzido */
extern char D_003F8FB8[]; /* deduzido */
extern char D_003F8FC8[]; /* deduzido */
extern char D_003F9018[]; /* deduzido */
extern char D_003F9020[]; /* deduzido */
extern char D_003F9048[]; /* deduzido */
extern char D_003F9068[]; /* deduzido */
extern char D_003F9078[]; /* deduzido */
extern char D_003F90A0[]; /* deduzido */
extern char D_003F90B0[]; /* deduzido */
extern char D_003F90C0[]; /* deduzido */
extern char D_003F90E8[]; /* deduzido */
extern char D_003F9148[]; /* deduzido */
extern char D_003F9150[]; /* deduzido */
extern char D_003F9158[]; /* deduzido */
extern char D_003F9160[]; /* deduzido */
extern char D_003F9168[]; /* deduzido */
extern char D_003F9170[]; /* deduzido */
extern char D_003F9178[]; /* deduzido */
extern char D_003F9180[]; /* deduzido */
extern char D_003F9188[]; /* deduzido */
extern char D_003F9190[]; /* deduzido */
extern char D_003F9198[]; /* deduzido */
extern char D_003F91A0[]; /* deduzido */
extern char D_003F91C0[]; /* deduzido */
extern char D_003F91C8[]; /* deduzido */
extern char D_003F91D0[]; /* deduzido */
extern char D_003F91D8[]; /* deduzido */
extern char D_003F91E0[]; /* deduzido */
extern char D_003F91E8[]; /* deduzido */
extern char D_003F9208[]; /* deduzido */
extern char D_003F9210[]; /* deduzido */
extern char D_003F9218[]; /* deduzido */
extern char D_003F9220[]; /* deduzido */
extern char D_003F9228[]; /* deduzido */
extern char D_003F9230[]; /* deduzido */
extern char D_003F9238[]; /* deduzido */
extern char D_003F9240[]; /* deduzido */
extern char D_003F9248[]; /* deduzido */
extern char D_003F9250[]; /* deduzido */
extern char D_003F9258[]; /* deduzido */
extern char D_003F9260[]; /* deduzido */
extern char D_003F9268[]; /* deduzido */
extern char D_003F9270[]; /* deduzido */
extern char D_003F9278[]; /* deduzido */
extern char D_003F9288[]; /* deduzido */
extern char D_003F93A0[]; /* deduzido */
extern char D_003F93A8[]; /* deduzido */
extern char D_003F93E0[]; /* deduzido */
extern char D_003F9428[]; /* deduzido */
extern char D_003F9430[]; /* deduzido */
extern char D_003F9438[]; /* deduzido */
extern int D_003F9458;
extern char D_003F9468[]; /* deduzido */
extern char D_003F94E0[]; /* deduzido */
extern char D_003F94E8[]; /* deduzido */
extern char D_003F94F0[]; /* deduzido */
extern char D_003F94F8[]; /* deduzido */
extern char D_003F9570[]; /* deduzido */
extern char D_003F9578[]; /* deduzido */
extern char D_003F9580[]; /* deduzido */
extern char D_003F9588[]; /* deduzido */
extern char D_003F9590[]; /* deduzido */
extern char D_003F9598[]; /* deduzido */
extern char D_003F95A0[]; /* deduzido */
extern char D_003F95B0[]; /* deduzido */
extern char D_003F95B8[]; /* deduzido */
extern char D_003F95E0[]; /* deduzido */
extern char D_003F95E8[]; /* deduzido */
extern char D_003F95F0[]; /* deduzido */
extern char D_003F95F8[]; /* deduzido */
extern char D_003F9610[]; /* deduzido */
extern char D_003F9618[]; /* deduzido */
extern char D_003F9628[]; /* deduzido */
extern char D_003F9630[]; /* deduzido */
extern char D_003F9640[]; /* deduzido */
extern char D_003F9648[]; /* deduzido */
extern char D_003F9650[]; /* deduzido */
extern char D_003F9658[]; /* deduzido */
extern char D_003F9660[]; /* deduzido */
extern char D_003F9668[]; /* deduzido */
extern char D_003F9670[]; /* deduzido */
extern char D_003F9680[]; /* deduzido */
extern char D_003F9688[]; /* deduzido */
extern char D_003F9690[]; /* deduzido */
extern char D_003F9698[]; /* deduzido */
extern char D_003F96A0[]; /* deduzido */
extern char D_003F96A8[]; /* deduzido */
extern char D_003F96B0[]; /* deduzido */
extern char D_003F96C8[]; /* deduzido */
extern char D_003F96D0[]; /* deduzido */
extern char D_003F96D8[]; /* deduzido */
extern char D_003F96E0[]; /* deduzido */
extern char D_003F96E8[]; /* deduzido */
extern char D_003F96F0[]; /* deduzido */
extern char D_003F96F8[]; /* deduzido */
extern char D_003F9700[]; /* deduzido */
extern char D_003F9718[]; /* deduzido */
extern void *D_003F9730[2]; /* deduzido */
extern char D_003F9738[]; /* deduzido */
extern char D_003F9740[]; /* deduzido */
extern char D_003F9748[]; /* deduzido */
extern char D_003F9750[]; /* deduzido */
extern char D_003F9758[]; /* deduzido */
extern char D_003F9760[]; /* deduzido */
extern char D_003F9778[];
extern char D_003F9798[]; /* deduzido */
extern char D_003F97A0[]; /* deduzido */
extern char D_003F97A8[]; /* deduzido */
extern char D_003F97B0[]; /* deduzido */
extern char D_003F97B8[]; /* deduzido */
extern char D_003F97C0[]; /* deduzido */
extern char D_003F97D8[]; /* deduzido */
extern char D_003F97F8[]; /* deduzido */
extern char D_003F9808[]; /* deduzido */
extern char D_003F9840[]; /* deduzido */
extern char D_003F9848[]; /* deduzido */
extern void *D_003F9850;
extern void *D_003F9854;
extern char D_003F9868[]; /* deduzido */
extern char D_003F9878[]; /* deduzido */
extern char D_003F98A0[]; /* deduzido */
extern char D_003F98A8[]; /* deduzido */
extern char D_003F98B0[]; /* deduzido */
extern char D_003F98C8[]; /* deduzido */
extern char D_003F98D0[]; /* deduzido */
extern char D_003F98D8[]; /* deduzido */
extern int D_003F98E0;
extern char D_003F9900[]; /* deduzido */
extern char D_003F9908[]; /* deduzido */
extern char D_003F9918[]; /* deduzido */
extern char D_003F9920[]; /* deduzido */
extern char D_003F9928[]; /* deduzido */
extern char D_003F9930[]; /* deduzido */
extern unsigned char D_003F9940;
extern unsigned char D_003F9941;
extern char D_003F9948[]; /* deduzido */
extern char D_003F9950[]; /* deduzido */
extern char D_003F9958[]; /* deduzido */
extern char D_003F9960[]; /* deduzido */
extern char D_003F9968[]; /* deduzido */
extern char D_003F9978[]; /* deduzido */
extern char D_003F9980[]; /* deduzido */
extern char D_003F9988[]; /* deduzido */
extern char D_003F99A0[]; /* deduzido */
extern char D_003F99A8[]; /* deduzido */
extern char D_003F99B0[]; /* deduzido */
extern char D_003F99B8[]; /* deduzido */
extern char D_003F99C0[]; /* deduzido */
extern char D_003F99D0[]; /* deduzido */
extern char D_003F99D8[]; /* deduzido */
extern char D_003F99E0[]; /* deduzido */
extern char D_003F99E8[]; /* deduzido */
extern char D_003F99F0[]; /* deduzido */
extern char D_003F99F8[]; /* deduzido */
extern char D_003F9A00[]; /* deduzido */
extern char D_003F9A08[]; /* deduzido */
extern char D_003F9A10[]; /* deduzido */
extern char D_003F9A30[]; /* deduzido */
extern char D_003F9AF0[]; /* deduzido */
extern char D_003F9B08[]; /* deduzido */
extern char D_003F9B10[]; /* deduzido */
extern char D_003F9B40[]; /* deduzido */
extern char D_003F9B90[]; /* deduzido */
extern char D_003F9BE0[]; /* deduzido */
extern char D_003F9BF0[]; /* deduzido */
extern char D_003F9BF8[]; /* deduzido */
extern char D_003F9C08[]; /* deduzido */
extern char D_003F9C18[]; /* deduzido */
extern char D_003F9C20[]; /* deduzido */
extern char D_003F9C48[];
extern char D_003F9C58[]; /* deduzido */
extern char D_003F9C60[]; /* deduzido */
extern char D_003F9C68[]; /* deduzido */
extern char D_003F9C70[]; /* deduzido */
extern char D_003F9C80[]; /* deduzido */
extern char D_003F9C98[]; /* deduzido */
extern char D_003F9CA0[]; /* deduzido */
extern char D_003F9CA8[]; /* deduzido */
extern char D_003F9CB0[]; /* deduzido */
extern char D_003F9CE0[]; /* deduzido */
extern char D_003F9CF0[]; /* deduzido */
extern char D_003F9D00[]; /* deduzido */
extern char D_003F9D08[]; /* deduzido */
extern int D_003F9D80;
extern char D_003F9D88[]; /* deduzido */
extern char D_003F9D90[]; /* deduzido */
extern f32 D_003F9DA8[2]; /* deduzido */
extern f32 D_003F9DB0[2]; /* deduzido */
extern f32 D_003F9DB8[2]; /* deduzido */
extern char D_003F9DF8[]; /* deduzido */
extern f32 D_003F9E18[2]; /* deduzido */
extern char D_003F9E20[]; /* deduzido */
extern f32 D_003F9E38; /* deduzido */
extern f32 D_003F9E5C; /* deduzido */
extern f32 D_003F9E60; /* deduzido */
extern char D_003F9E88[]; /* deduzido */
extern char D_003F9E90[]; /* deduzido */
extern char D_003F9EC0[]; /* deduzido */
extern char D_003F9ED0[]; /* deduzido */
extern char D_003F9EE8[]; /* deduzido */
extern char D_003F9EF0[]; /* deduzido */
extern char D_003F9F08[]; /* deduzido */
extern char D_003F9F28[]; /* deduzido */
extern char D_003F9F30[]; /* deduzido */
extern char D_003F9F38[]; /* deduzido */
extern char D_003F9F40[]; /* deduzido */
extern char D_003F9FB8[]; /* deduzido */
extern char D_003F9FC0[]; /* deduzido */
extern char D_003F9FC8[]; /* deduzido */
extern char D_003F9FD8[]; /* deduzido */
extern char D_003F9FE0[]; /* deduzido */
extern char D_003F9FE8[]; /* deduzido */
extern char D_003F9FF0[]; /* deduzido */
extern char D_003F9FF8[]; /* deduzido */
extern char D_003FA000[]; /* deduzido */
extern char D_003FA008[]; /* deduzido */
extern char D_003FA010[]; /* deduzido */
extern char D_003FA018[]; /* deduzido */
extern char D_003FA020[]; /* deduzido */
extern char D_003FA028[]; /* deduzido */
extern char D_003FA030[]; /* deduzido */
extern char D_003FA038[]; /* deduzido */
extern char D_003FA040[]; /* deduzido */
extern char D_003FA048[]; /* deduzido */
extern char D_003FA050[]; /* deduzido */
extern char D_003FA058[]; /* deduzido */
extern char D_003FA068[]; /* deduzido */
extern char D_003FA070[]; /* deduzido */
extern char D_003FA078[]; /* deduzido */
extern char D_003FA080[]; /* deduzido */
extern char D_003FA090[]; /* deduzido */
extern char D_003FA098[]; /* deduzido */
extern char D_003FA0A8[]; /* deduzido */
extern char D_003FA0B0[]; /* deduzido */
extern char D_003FA0B8[]; /* deduzido */
extern char D_003FA0C0[]; /* deduzido */
extern char D_003FA0C8[]; /* deduzido */
extern char D_003FA0D0[]; /* deduzido */
extern char D_003FA0D8[]; /* deduzido */
extern char D_003FA0E0[]; /* deduzido */
extern char D_003FA0E8[]; /* deduzido */
extern char D_003FA0F0[]; /* deduzido */
extern char D_003FA108[]; /* deduzido */
extern s32 D_003FA114;
extern char D_003FA180[]; /* deduzido */
extern char D_003FA188[]; /* deduzido */
extern void *D_003FA190[2]; /* deduzido */
extern u32 D_003FA19C; /* game_completed_candidate_a [hipotese]: Jogo zerado / Elite+Superhero liberados (0 antes, 1 depois dos creditos) - candidato */
extern unsigned char D_003FA1A0;
extern char D_003FA1E0[]; /* deduzido */
extern char D_003FA1F8[]; /* deduzido */
extern char D_003FA200[]; /* deduzido */
extern u32 D_003FA214; /* new_game_continued_play_flag [hipotese]: Continued Play (0 na 1a partida, 1 na Continued Play) - CONFUNDIDO com dificuldade Superhero (so 1 savestate) | New Game + (Continued Play) flag; 0 = first playthrough; 1 = Continued Play */
extern char D_003FA250[]; /* deduzido */
extern char D_003FA280[]; /* deduzido */
extern char D_003FA288[]; /* deduzido */
extern char D_003FA298[]; /* deduzido */
extern char D_003FA2A0[]; /* deduzido */
extern char D_003FA2C0[]; /* deduzido */
extern char D_003FA2E0[]; /* deduzido */
extern char D_003FA2F8[]; /* deduzido */
extern char D_003FA300[]; /* deduzido */
extern char D_003FA308[]; /* deduzido */
extern char D_003FA310[]; /* deduzido */
extern char D_003FA318[]; /* deduzido */
extern char D_003FA320[]; /* deduzido */
extern char D_003FA328[]; /* deduzido */
extern char D_003FA330[]; /* deduzido */
extern char D_003FA338[]; /* deduzido */
extern char D_003FA340[]; /* deduzido */
extern char D_003FA348[]; /* deduzido */
extern char D_003FA358[]; /* deduzido */
extern s16 D_003FA360[4]; /* deduzido */
extern char D_003FA368[]; /* deduzido */
extern char D_003FA370[]; /* deduzido */
extern char D_003FA378[]; /* deduzido */
extern char D_003FA380[]; /* deduzido */
extern char D_003FA388[]; /* deduzido */
extern char D_003FA390[]; /* deduzido */
extern char D_003FA398[]; /* deduzido */
extern s16 D_003FA3A0[4]; /* deduzido */
extern char D_003FA3A8[]; /* deduzido */
extern char D_003FA3B8[]; /* deduzido */
extern char D_003FA3C0[]; /* deduzido */
extern char D_003FA3E0[]; /* deduzido */
extern char D_003FA3E8[]; /* deduzido */
extern char D_003FA3F0[]; /* deduzido */
extern char D_003FA3F8[]; /* deduzido */
extern char D_003FA408[]; /* deduzido */
extern char D_003FA410[]; /* deduzido */
extern char D_003FA418[]; /* deduzido */
extern char D_003FA420[]; /* deduzido */
extern char D_003FA428[]; /* deduzido */
extern char D_003FA430[]; /* deduzido */
extern char D_003FA438[]; /* deduzido */
extern char D_003FA440[]; /* deduzido */
extern char D_003FA448[]; /* deduzido */
extern char D_003FA450[]; /* deduzido */
extern char D_003FA460[]; /* deduzido */
extern char D_003FA468[]; /* deduzido */
extern char D_003FA470[]; /* deduzido */
extern char D_003FA480[]; /* deduzido */
extern char D_003FA488[]; /* deduzido */
extern char D_003FA490[]; /* deduzido */
extern char D_003FA498[]; /* deduzido */
extern char D_003FA4A0[]; /* deduzido */
extern char D_003FA4A8[]; /* deduzido */
extern char D_003FA4B0[]; /* deduzido */
extern char D_003FA4B8[]; /* deduzido */
extern char D_003FA4C0[]; /* deduzido */
extern char D_003FA4C8[]; /* deduzido */
extern char D_003FA4D0[]; /* deduzido */
extern char D_003FA4D8[]; /* deduzido */
extern char D_003FA4E0[]; /* deduzido */
extern char D_003FA4E8[]; /* deduzido */
extern char D_003FA4F8[]; /* deduzido */
extern char D_003FA508[]; /* deduzido */
extern char D_003FA510[]; /* deduzido */
extern char D_003FA518[]; /* deduzido */
extern char D_003FA520[]; /* deduzido */
extern char D_003FA528[]; /* deduzido */
extern char D_003FA530[]; /* deduzido */
extern char D_003FA538[]; /* deduzido */
extern char D_003FA540[]; /* deduzido */
extern char D_003FA548[]; /* deduzido */
extern char D_003FA550[]; /* deduzido */
extern char D_003FA558[]; /* deduzido */
extern char D_003FA560[]; /* deduzido */
extern char D_003FA570[]; /* deduzido */
extern char D_003FA580[]; /* deduzido */
extern char D_003FA590[]; /* deduzido */
extern char D_003FA5A0[]; /* deduzido */
extern char D_003FA5A8[]; /* deduzido */
extern char D_003FA5B8[]; /* deduzido */
extern char D_003FA5C8[]; /* deduzido */
extern char D_003FA5D8[]; /* deduzido */
extern char D_003FA5E8[]; /* deduzido */
extern char D_003FA5F8[]; /* deduzido */
extern char D_003FA600[]; /* deduzido */
extern char D_003FA608[]; /* deduzido */
extern char D_003FA610[]; /* deduzido */
extern char D_003FA618[]; /* deduzido */
extern char D_003FA620[]; /* deduzido */
extern char D_003FA628[]; /* deduzido */
extern char D_003FA630[]; /* deduzido */
extern char D_003FA638[]; /* deduzido */
extern char D_003FA640[]; /* deduzido */
extern char D_003FA650[]; /* deduzido */
extern char D_003FA658[]; /* deduzido */
extern char D_003FA668[]; /* deduzido */
extern char D_003FA670[]; /* deduzido */
extern char D_003FA678[]; /* deduzido */
extern char D_003FA680[]; /* deduzido */
extern char D_003FA688[]; /* deduzido */
extern char D_003FA690[]; /* deduzido */
extern char D_003FA698[]; /* deduzido */
extern char D_003FA6A0[]; /* deduzido */
extern char D_003FA6A8[]; /* deduzido */
extern char D_003FA6B0[]; /* deduzido */
extern char D_003FA6B8[]; /* deduzido */
extern char D_003FA6C0[]; /* deduzido */
extern char D_003FA6C8[]; /* deduzido */
extern char D_003FA6D0[]; /* deduzido */
extern char D_003FA6D8[]; /* deduzido */
extern char D_003FA6E0[]; /* deduzido */
extern char D_003FA6E8[]; /* deduzido */
extern char D_003FA6F0[]; /* deduzido */
extern char D_003FA6F8[]; /* deduzido */
extern char D_003FA700[]; /* deduzido */
extern char D_003FA708[]; /* deduzido */
extern char D_003FA710[]; /* deduzido */
extern char D_003FA718[]; /* deduzido */
extern char D_003FA720[]; /* deduzido */
extern char D_003FA728[]; /* deduzido */
extern char D_003FA730[]; /* deduzido */
extern char D_003FA738[]; /* deduzido */
extern char D_003FA740[]; /* deduzido */
extern char D_003FA748[]; /* deduzido */
extern char D_003FA750[]; /* deduzido */
extern char D_003FA758[]; /* deduzido */
extern char D_003FA768[]; /* deduzido */
extern char D_003FA778[]; /* deduzido */
extern char D_003FA780[]; /* deduzido */
extern char D_003FA788[]; /* deduzido */
extern char D_003FA7A0[]; /* deduzido */
extern char D_003FA7A8[]; /* deduzido */
extern char D_003FA7B8[]; /* deduzido */
extern char D_003FA7C0[]; /* deduzido */
extern char D_003FA7D8[]; /* deduzido */
extern char D_003FA7E0[]; /* deduzido */
extern char D_003FA808[]; /* deduzido */
extern char D_003FA820[];
extern struct Obj__FUN_001005c0 D_003FA880;
extern char D_003FA8F9;
extern struct Obj__FUN_00108a68 D_003FA918;
extern struct Obj__FUN_001095f0 D_003FA920;
extern struct Obj__FUN_0010ec78 D_003FA928;
extern int D_003FA940[];
extern int D_003FA950;
extern struct Obj__FUN_00111798 D_003FA958;
extern struct Obj__FUN_00115220 D_003FA968;
extern struct Obj__FUN_001152a8 D_003FA970;
extern struct Obj__FUN_001182d0 D_003FA978;
extern int D_003FA97C;
extern struct Obj__FUN_001191c8 D_003FA998;
extern struct Obj__FUN_001199a0 D_003FA9A0;
extern float D_003FA9B0;
extern struct Obj__FUN_0011a1c8 D_003FA9C0;
extern struct Obj__FUN_0011a250 D_003FA9C8;
extern struct Obj__FUN_0011a2e0 D_003FA9D0;
extern struct Obj__FUN_0011b258 D_003FA9F0;
extern int D_003FAA00;
extern struct Obj__FUN_00145c58 D_003FAA48;
extern float D_003FAA50;
extern int D_003FAA54;
extern struct Obj__FUN_00148ce8 D_003FAA58;
extern int D_003FAA64;
extern int D_003FAA68;
extern int D_003FAAA8;
extern int D_003FAAB0;
extern struct Obj__FUN_00149b08 D_003FAAB8;
extern int D_003FAACC;
extern struct Obj__FUN_0014d338 D_003FAAE8;
extern struct Obj__FUN_0014f840 D_003FAAF0;
extern struct Obj__FUN_001502f8 D_003FAB20;
extern int D_003FAB24;
extern int D_003FAB34;
extern int D_003FAB40;
extern int D_003FAB48; /* game_completed_candidate_b [hipotese]: Jogo zerado / Elite+Superhero liberados - candidato (liga junto com 0x3FA19C) */
extern int D_003FAB5C;
extern struct Obj__FUN_0015ea48 D_003FAB80;
extern char D_003FABA0;
extern int D_003FABC4;
extern int D_003FABCC; /* heroes_standing: Herois de pe (2 = os dois, 1 = um caido, 0 = GAME OVER - confirmado em 1P e 2P; copias em 0x3FABD0 e 0x3FABD4) | Heroes standing; 2 = both; 1 = one knocked out; 0 = game over (stage reloads ~4 s later) */
extern int D_003FABF0; /* number_of_human_players: Numero de jogadores HUMANOS (1 / 2): 2 so com o 2o controle jogando; volta a 1 se o player 2 desconectar | Number of human players; 1 = one player (also when player 2 disconnects and the AI takes over); 2 = two players */
extern int D_003FABF4; /* human_players_with_a_hero_standing: Jogadores humanos com heroi de pe (2P: cai 1 por jogador caido; 1P: fica 1 enquanto um dos dois | Human players with a hero standing (0 = game over) */
extern u16 D_003FAC30; /* left_hero_down_timer: Temporizador do heroi da esquerda (240 -> 0 em ~4 s apos cair; 180 ao voltar) */
extern u16 D_003FAC32; /* right_hero_down_timer: Temporizador do heroi da direita (240 -> 0 em ~4 s apos cair; 180 ao voltar) */
extern int D_003FAC48;
extern int D_003FAC4C; /* main_pause_screen_open: Menu de pausa aberto (1 = tela de pausa; 0 = jogando, submenus, titulo) | Main pause screen open (0 in sub-menus) */
extern short D_003FAC54;
extern short D_003FAC56;
extern float D_003FAC5C;
extern unsigned int D_003FAC60;
extern char D_003FAC68;
extern char D_003FAC69;
extern struct Obj__FUN_00167c88 D_003FAC98;
extern char D_003FACB0;
extern struct Ram_D_003FACB8 D_003FACB8; /* left_hero_down e mais 1 campo(s) */
extern struct Ram_D_003FAD40 D_003FAD40; /* hud_target_health_bar_node */
extern short D_003FAD52;
extern int D_003FAD58;
extern int D_003FAD5C;
extern int D_003FAD64;
extern struct Obj__FUN_001714e8 D_003FAD78;
extern float D_003FAD7C;
extern float D_003FAD80;
extern struct Obj__FUN_00171c78 D_003FAD88;
extern int D_003FAD8C; /* inventory_number_of_entries_in_the_list: Inventario - numero de itens na lista (contador) | Inventory: number of entries in the list at 0x575dd0 */
extern struct Obj__FUN_00171d00 D_003FAD90;
extern int D_003FAD98;
extern int D_003FAD9C;
extern int D_003FADA0;
extern struct Obj__FUN_00171f90 D_003FADA8;
extern int D_003FADB0;
extern struct N__FUN_00173128 *D_003FADB4;
extern unsigned short D_003FADB8;
extern unsigned short D_003FADBA;
extern unsigned short D_003FADBC;
extern unsigned short D_003FADBE;
extern short D_003FADC0;
extern short D_003FADC2;
extern short D_003FADC4;
extern short D_003FADC6;
extern short D_003FADC8;
extern short D_003FADCA;
extern short D_003FADCC;
extern short D_003FADCE;
extern struct Obj__FUN_00174e70 D_003FADE0;
extern struct Obj__FUN_00174ef8 D_003FADE8;
extern struct Obj__FUN_001772f0 D_003FADF0;
extern struct O__FUN_001798c0 D_003FAE00;
extern int D_003FAE18;
extern int D_003FAE1C;
extern struct O__FUN_0017a158 D_003FAE28;
extern char D_003FAE2D;
extern int D_003FAE40;
extern int D_003FAE44;
extern int D_003FAE48;
extern int D_003FAE50;
extern int D_003FAE5C;
extern int D_003FAE60;
extern int D_003FAE64;
extern int D_003FAE68;
extern int D_003FAE7C;
extern int D_003FAE84;
extern char D_003FAE98[4];
extern char D_003FAE9D;
extern s8 D_003FAEA1;
extern struct Obj__FUN_0017b238 D_003FAEB0;
extern int D_003FAEB8;
extern int D_003FAEBC;
extern int D_003FAEC0;
extern int D_003FAEC8;
extern int D_003FAECC;
extern int D_003FAED0;
extern int D_003FAED4;
extern struct Obj__FUN_0017b2c0 D_003FAEE0;
extern int D_003FAEEC;
extern struct Obj__FUN_0017d510 D_003FAEF0;
extern struct Obj__FUN_0017d5a0 D_003FAEF8;
extern int D_003FAF14;
extern int D_003FAF18;
extern struct Obj__FUN_001816f0 D_003FAF30;
extern char D_003FAF40[8];
extern char D_003FAF48[8];
extern char D_003FAF50[8];
extern s32 D_003FAF58;
extern struct N__FUN_00182690 *D_003FAF60;
extern int D_003FAF6C;
extern u32 D_003FAF78; /* stage_counter_unknown [hipotese]: Contador da fase (11 na Storage Area e3l4, 7 na e3l3): cai 1 de vez em quando perto de explosoes */
extern int D_003FAF84;
extern struct Obj__FUN_0018a868 D_003FAF88;
extern char D_003FAF90[];
extern struct Obj__FUN_0018a970 D_003FAF98;
extern struct Obj__FUN_00196958 D_003FAFC0;
extern struct Obj__FUN_00196d28 D_003FAFC8;
extern float D_003FAFCC;
extern float D_003FAFD0;
extern struct Obj__FUN_00199f38 D_003FAFD8;
extern struct Obj__FUN_0019bee0 D_003FAFE0;
extern int D_003FAFE8;
extern s32 D_003FAFF0;
extern s32 D_003FAFF4;
extern s32 D_003FAFF8;
extern int D_003FAFFC;
extern s32 D_003FB000;
extern u32 D_003FB004; /* game_completed_candidate_c [hipotese]: Jogo zerado / Elite+Superhero liberados - candidato (liga junto com 0x3FA19C) */
extern s32 D_003FB014;
extern int D_003FB018;
extern struct Obj__FUN_0019c650 D_003FB020;
extern struct Obj__FUN_0019d728 D_003FB028;
extern char D_003FB030[];
extern struct Obj__FUN_0019dd08 D_003FB040;
extern struct Obj__FUN_0019e1c8 D_003FB048;
extern struct Obj__FUN_001a0c08 D_003FB058;
extern int D_003FB098;
extern struct Obj__FUN_001a5e10 D_003FB0A8;
extern char D_003FB0B0[8];
extern char D_003FB0B8[];
extern struct Obj__FUN_001a72e0 D_003FB0C8;
extern struct Obj__FUN_001aa328 D_003FB0D0;
extern struct Obj__FUN_001ad5d8 D_003FB0D8;
extern struct Obj__FUN_001ae7c8 D_003FB0E0;
extern struct Obj__FUN_001aead8 D_003FB0E8;
extern struct Obj__FUN_001b3338 D_003FB108;
extern u8 D_003FB114; /* not_two_player_flag_b [hipotese]: NAO e modo 2 jogadores: muda o tempo todo (0-15) e vale 0 nos savestates de 2P */
extern int D_003FB11C;
extern volatile int D_003FB124;
extern volatile int D_003FB128;
extern int D_003FB134;
extern struct Obj__FUN_001b4330 D_003FB138;
extern float D_003FB160;
extern float D_003FB164;
extern float D_003FB180;
extern float D_003FB194;
extern int D_003FB198;
extern int D_003FB1A0;
extern struct Obj__FUN_001c03d8 D_003FB1A8;
extern float D_003FB1AC;
extern float D_003FB1B0;
extern char D_003FB1C8[]; /* controlling_right_hero: Controlando o heroi da DIREITA (1 = sim) */
extern struct Ram_D_003FB1C9 D_003FB1C9; /* controlling_left_hero */
extern struct Obj__FUN_001d22e8 D_003FB1E0;
extern struct Obj__FUN_001d2c90 D_003FB1E8;
extern struct Obj__FUN_001d32c0 D_003FB1F0;
extern struct Obj__FUN_001d3e18 D_003FB1F8;
extern struct Obj__FUN_001d5038 D_003FB200;
extern struct Obj__FUN_001d5328 D_003FB208;
extern struct Obj__FUN_001d5530 D_003FB210;
extern struct Obj__FUN_001d5838 D_003FB218;
extern struct Obj__FUN_001d65b8 D_003FB220;
extern struct Obj__FUN_001d8760 D_003FB230;
extern struct Obj__FUN_001d9228 D_003FB238;
extern struct Obj__FUN_001d9970 D_003FB240;
extern struct Obj__FUN_001da0d0 D_003FB248;
extern struct Obj__FUN_001dc5b0 D_003FB250;
extern struct Obj__FUN_001dda48 D_003FB258;
extern struct Obj__FUN_001ddba0 D_003FB260;
extern struct Obj__FUN_001df000 D_003FB268;
extern struct Obj__FUN_001e41c8 D_003FB278;
extern struct Obj__FUN_001e4880 D_003FB280;
extern struct Obj__FUN_001e4908 D_003FB288;
extern struct Obj__FUN_001e4990 D_003FB290;
extern struct Obj__FUN_001e4a18 D_003FB298;
extern struct Obj__FUN_001e4aa0 D_003FB2A0;
extern struct Obj__FUN_001e4c48 D_003FB2A8;
extern struct Obj__FUN_001e4cd0 D_003FB2B0;
extern struct Obj__FUN_001e5d70 D_003FB2B8;
extern struct Obj__FUN_001e60c0 D_003FB2C0;
extern struct Obj__FUN_002034a0 D_003FB320;
extern struct Obj__FUN_002055c8 D_003FB330;
extern struct Obj__FUN_0020d930 D_003FB350;
extern struct Obj__FUN_0020e618 D_003FB358;
extern float D_003FB35C;
extern float D_003FB360;
extern struct Obj__FUN_002128a0 D_003FB370;
extern struct Obj__FUN_00216e90 D_003FB390;
extern float D_003FB394;
extern float D_003FB398;
extern struct Obj__FUN_00217a78 D_003FB3A0;
extern struct Obj__FUN_0021d1d8 D_003FB3C8;
extern struct Obj__FUN_0021d870 D_003FB3D0;
extern struct Obj__FUN_0021e308 D_003FB3D8;
extern struct Obj__FUN_0021e6b8 D_003FB3E0;
extern struct Obj__FUN_00226718 D_003FB418;
extern struct Obj__FUN_00228c68 D_003FB438;
extern struct Obj__FUN_0022a340 D_003FB448;
extern float D_003FB44C;
extern float D_003FB450;
extern s32 D_003FB480;
extern struct Obj__FUN_00230000 D_003FB488;
extern struct Obj__FUN_00234a98 D_003FB4A0;
extern struct Obj__FUN_00235858 D_003FB4A8;
extern struct Obj__FUN_00236678 D_003FB4B0;
extern struct Obj__FUN_002374d8 D_003FB4B8;
extern struct Obj__FUN_002389b8 D_003FB4C0;
extern struct Obj__FUN_00239890 D_003FB4C8;
extern struct Obj__FUN_00242960 D_003FB510;
extern struct Obj__FUN_002434d8 D_003FB518;
extern struct Obj__FUN_00244038 D_003FB520;
extern struct Obj__FUN_00244d20 D_003FB528;
extern struct Obj__FUN_00245bb8 D_003FB530;
extern struct Obj__FUN_002467b8 D_003FB538;
extern struct Obj__FUN_00253d18 D_003FB578;
extern struct Obj__FUN_0025a2b8 D_003FB580;
extern struct Obj__FUN_00265f50 D_003FB970;
extern struct Obj__FUN_00268f18 D_003FB980;
extern struct Obj__FUN_0026a800 D_003FB990;
extern struct Obj__FUN_0026f888 D_003FB9A0;
extern struct Obj__FUN_00272550 D_003FB9A8;
extern struct Obj__FUN_00273958 D_003FB9B0;
extern char D_003FB9C8[8];
extern char D_003FB9D0[8];
extern char D_003FB9D8[8];
extern char D_003FB9E0[8];
extern char D_003FB9E8[8];
extern char D_003FB9F0[8];
extern char D_003FB9F8[8];
extern char D_003FBA00[8];
extern char D_003FBA08[8];
extern char D_003FBA10[8];
extern char D_003FBA18[8];
extern char D_003FBA20[8];
extern char D_003FBA28[8];
extern char D_003FBA30[8];
extern char D_003FBA38[8];
extern char D_003FBA40[8];
extern struct Obj__FUN_0027a3b0 D_003FBA50;
extern struct Obj__FUN_0027ddb0 D_003FBA60;
extern struct Obj__FUN_002c0f08 D_003FBB48;
extern struct Obj__FUN_002c22f0 D_003FBB50;
extern struct Obj__FUN_002c3470 D_003FBB58;
extern float D_003FBB5C;
extern float D_003FBB60;
extern struct Obj__FUN_002c41c8 D_003FBB68;
extern float D_003FBB6C;
extern float D_003FBB70;
extern int D_003FBB98; /* boss_health_bar_node: Ponteiro -> no; [no+0xC] = ATOR DO CHEFE da barra de vida fixa (0 sem chefe). Visto: Control Room Doors */
extern s32 D_003FBC3C;
extern int D_003FBC40;
extern int D_003FBC48;
extern struct Obj__FUN_002fb578 D_003FBD48;
extern float D_003FBD4C;
extern float D_003FBD50;
extern struct Obj__FUN_002fb6c0 D_003FBD58;
extern struct Obj__FUN_002fb930 D_003FBD60;
extern struct Obj__FUN_002fcb60 D_003FBD78;
extern struct Obj__FUN_002fe1b8 D_003FBD88;
extern struct Node__FUN_002fe240 *D_003FBDA0;
extern struct Obj__FUN_003042c0 D_003FBDB0;
extern struct Obj__FUN_00305ca8 D_003FBDB8;
extern float D_003FBDBC;
extern float D_003FBDC0;
extern struct Obj__FUN_00308730 D_003FBDF0;
extern float D_003FBDF4;
extern float D_003FBDF8;
extern struct Obj__FUN_00309308 D_003FBE08;
extern float D_003FBE0C;
extern float D_003FBE10;
extern struct Obj__FUN_00309618 D_003FBE18;
extern float D_003FBE1C;
extern float D_003FBE20;
extern struct Obj__FUN_00309cd0 D_003FBE28;
extern float D_003FBE2C;
extern float D_003FBE30;
extern struct Obj__FUN_0030b9f0 D_003FBE38;
extern float D_003FBE3C;
extern float D_003FBE40;
extern struct Obj__FUN_0030e4f0 D_003FBE60;
extern float D_003FBE64;
extern float D_003FBE68;
extern struct Obj__FUN_0030e688 D_003FBE70;
extern struct Obj__FUN_0030e728 D_003FBE78;
extern struct Obj__FUN_0030ea18 D_003FBE80;
extern struct Obj__FUN_0030f340 D_003FBE88;
extern float D_003FBE8C;
extern float D_003FBE90;
extern struct Obj__FUN_0030f3f0 D_003FBE98;
extern struct Obj__FUN_0030f710 D_003FBEA0;
extern float D_003FBEA4;
extern float D_003FBEA8;
extern struct Obj__FUN_00319d40 D_003FBF08;
extern s32 D_003FBF14;
extern int D_003FBF1C;
extern struct Obj__FUN_0031bf28 D_003FBF38;
extern struct Obj__FUN_0031c208 D_003FBF40;
extern struct Obj__FUN_0031c778 D_003FBF48;
extern int D_003FBF58;
extern struct Obj__FUN_0031e0c0 D_003FBF70;
extern char D_003FBF8C;
extern char D_003FBF8D;
extern char D_003FBF8E;
extern struct Obj__FUN_00326d50 D_003FBFB0;
extern struct Obj__FUN_00327470 D_003FBFB8;
extern struct Obj__FUN_00327a40 D_003FBFC8;
extern struct Obj__FUN_00327bc0 D_003FBFD0;
extern struct Obj__FUN_00328198 D_003FBFD8;
extern struct Obj__FUN_003284c0 D_003FBFE0;
extern struct Obj__FUN_00328f90 D_003FBFE8;
extern struct Obj__FUN_003295b8 D_003FBFF0;
extern struct Obj__FUN_00329938 D_003FC000;
extern struct Obj__FUN_0032a590 D_003FC008;
extern struct Obj__FUN_0032edf0 D_003FC020;
extern struct Obj__FUN_00330470 D_003FC028;
extern struct Obj__FUN_00330cd8 D_003FC030;
extern struct Obj__FUN_0033b048 D_003FC038;
extern struct Obj__FUN_0033b4b8 D_003FC040;
extern struct Obj__FUN_0033b5b0 D_003FC048;
extern struct Obj__FUN_0033d950 D_003FC070;
extern struct Obj__FUN_0033f6b0 D_003FC078;
extern struct Obj__FUN_0033fd58 D_003FC080;
extern struct Obj__FUN_00340110 D_003FC088;
extern struct Obj__FUN_003401d0 D_003FC090;
extern int D_003FC0B0;
extern int D_003FC0C0;
extern int D_003FC0C8;
extern int D_003FC0D0;
extern int D_003FC0D8;
extern int D_003FC0E0;
extern int D_003FC0E8;
extern int D_003FC0F0;
extern int D_003FC0F8;
extern int D_003FC100;
extern int D_003FC108;
extern int D_003FC110;
extern int D_003FC118;
extern int D_003FC120;
extern int D_003FC128;
extern int D_003FC130;
extern int D_003FC138;
extern int D_003FC140;
extern int D_003FC148;
extern int D_003FC150;
extern int D_003FC158;
extern int D_003FC160;
extern int D_003FC168;
extern int D_003FC170;
extern int D_003FC178;
extern int D_003FC180;
extern int D_003FC188;
extern int D_003FC190;
extern int D_003FC198;
extern int D_003FC1A0;
extern int D_003FC1A8;
extern int D_003FC1B0;
extern int D_003FC1B8;
extern int D_003FC1C0;
extern int D_003FC1C8;
extern int D_003FC1D0;
extern int D_003FC1D8;
extern int D_003FC1E0;
extern int D_003FC1E8;
extern int D_003FC1F0;
extern int D_003FC1F8;
extern int D_003FC200;
extern int D_003FC208;
extern int D_003FC210;
extern int D_003FC218;
extern int D_003FC220;
extern int D_003FC228;
extern int D_003FC230;
extern int D_003FC238;
extern int D_003FC240;
extern int D_003FC248;
extern int D_003FC250;
extern int D_003FC258;
extern int D_003FC260;
extern int D_003FC268;
extern int D_003FC270;
extern int D_003FC278;
extern int D_003FC280;
extern int D_003FC288;
extern int D_003FC290;
extern struct E16__FUN_00110580 D_004BFF40[];
extern int D_004BFF70[];
extern char D_004C0120[]; /* active_cheats: Cheats ativos (bits: 0 one-hit, 1 invencivel, 2 energia, 3 todos herois, 4 dano x2, 5 unlock all, 6 menos dano, 7 max abilities) */
extern char D_004C2200[];
extern struct Vec__FUN_00145c58 D_004D5838;
extern char D_004D5B00[];
extern char D_004D5B28[];
extern volatile struct Blk__FUN_00147e10 D_004D5B78;
extern struct E__FUN_00148358 D_00561580[];
extern int D_00572860[];
extern char D_00572870[];
extern char D_005729E0[];
extern char D_00572A38[];
extern char D_00575238[];
extern char D_00575A18[];
extern char D_00575A21[];
extern char D_00575DD0[]; /* inventory_item_1_code; +0x2 inventory_item_1_quantity; +0x4 inventory_item_2_code; +0x6 inventory_item_2_quantity; +0x8 inventory_item_3_code; +0xA inventory_item_3_quantity; +0xC inventory_item_4_code; +0xE inventory_item_4_quantity; +0x12 inventory_item_5_quantity; +0x16 inventory_item_6_quantity; +0x1A inventory_item_7_quantity; +0x1E inventory_item_8_quantity; +0x22 inventory_item_9_quantity; +0x26 inventory_item_10_quantity; +0x2A inventory_item_11_quantity; +0x2E inventory_item_12_quantity; +0x32 inventory_item_13_quantity; +0x36 inventory_item_14_quantity; +0x3A inventory_item_15_quantity; +0x3E inventory_item_16_quantity; +0x42 inventory_item_17_quantity; +0x46 inventory_item_18_quantity; +0x4A inventory_item_19_quantity; +0x4E inventory_item_20_quantity; +0x52 inventory_item_21_quantity; +0x56 inventory_item_22_quantity; +0x5A inventory_item_23_quantity; +0x5E inventory_item_24_quantity; +0x62 inventory_item_25_quantity; +0x66 inventory_item_26_quantity; +0x6A inventory_item_27_quantity; +0x6E inventory_item_28_quantity; +0x72 inventory_item_29_quantity; +0x76 inventory_item_30_quantity; +0x7A inventory_item_31_quantity; +0x7E inventory_item_32_quantity */
extern char D_00575E50[]; /* +0x2 inventory_item_33_quantity: Inventory entry 33/33: quantity */
extern char D_005760A0[];
extern struct list__FUN_001747d0 D_005760D8;
extern struct list__FUN_001747d0 D_005760E8;
extern char D_005760F8[];
extern struct N__FUN_00174890 D_0057DF98[];
extern struct Ram_D_005ADA50 D_005ADA50; /* current_stage_file e mais 1 campo(s) */
extern struct E__FUN_001798c0 D_005B6A80[];
extern struct E__FUN_0017a158 D_005CD850[];
extern char D_005CE6D8[];
extern int D_005CE6F0[];
extern struct V__FUN_0017eb08 D_005CE718;
extern struct V__FUN_0017eb08 D_005CE728;
extern struct Ent__FUN_0017eac8 D_005CE748[];
extern struct S__FUN_00181778 D_005EAB70[];
extern struct S__func_00181AC0 D_005EAE70[];
extern Slot__FUN_0018ad88 D_005ECC60;
extern H__FUN_0018df00 D_00657480[64];
extern char D_00667880[];
extern char D_006678D8[];
extern char D_00667940[]; /* +0xC difficulty_checkpoint_copy: Dificuldade - copia do CHECKPOINT (bloco 0x667940): igual a 0x3F7604 em 9 savestates (Easy/Medium/ */
extern struct Ram_D_00667AF8 D_00667AF8; /* hero_table_snapshot */
extern char D_00682340[];
extern char D_00683340[];
extern char D_00683408[];
extern char D_006969C0[];
extern struct Ram_D_00696E75 D_00696E75; /* effect_intensity e mais 1 campo(s) */
extern char D_00697410[];
extern struct E__FUN_001a0c90 D_00699CC0[];
extern struct G__FUN_001abf10 D_0069E3E0;
extern struct E__FUN_001b33e8 D_006B44C0[];
extern struct N__FUN_001b3560 D_006B45C0[];
extern volatile struct E__FUN_001b34b0 D_006BC000[];
extern char D_006BC800[];
extern struct V3__FUN_00109bb8 D_006BC8F0;
extern struct P__FUN_00162bf8 D_006BC900[];
extern struct Ram_D_006C2D60 D_006C2D60; /* hero_on_the_field_left_side e mais 7 campo(s) */
extern struct Ram_D_006C2DCC D_006C2DCC; /* hero_actor_of_the_left_player e mais 1 campo(s) */
extern struct Ram_D_006C2DEC D_006C2DEC; /* hero_on_the_field_right_side e mais 7 campo(s) */
extern int D_006C2E84[]; /* hero_actor_of_the_right_player; +0x4 right_player_ai_pointer [hipotese] */
extern struct Ram_D_006C3465 D_006C3465; /* left_hero_ai_range e mais 1 campo(s) */
extern struct Ram_D_006C3665 D_006C3665; /* right_hero_ai_range e mais 1 campo(s) */
extern struct S__FUN_00266930 D_006C7630;
extern char D_006C79C8[];
extern char D_006C79E0[];
extern char D_006C79F8[];
extern float D_006CDA88[];
extern char D_006D1878[];
extern char D_006D18B8[];
extern int D_006E1280[];
extern char D_716474[];
extern char D_717874[];

int FUN_00100520(struct Obj__FUN_00100520 *a0, int a1);
void FUN_001005c0(int a0, int a1);
void FUN_00100608(void);
void FUN_00100628(void);
int FUN_001006d0(void *a0, struct Arg__FUN_001006d0 *a1);
int FUN_00100710(void *a0, struct Arg__FUN_00100710 *a1);
int FUN_00100750(void *a0, struct Arg__FUN_00100750 *a1);
int FUN_00100788(void *a0, struct Args__FUN_00100788 *a1);
int FUN_001007e0(void *a0, struct Args__FUN_001007e0 *a1);
int FUN_00100858(void *a0, struct Args__FUN_00100858 *a1);
void FUN_001008c0(void);
int FUN_001008e8(void *a0, struct Arg__FUN_001008e8 *a1);
int FUN_00100a78(void *a0, struct Args__FUN_00100a78 *a1);
int FUN_00100ac0(void *a0, struct Arg__FUN_00100ac0 *a1);
void FUN_00100b80(void);
int FUN_00100bd8(void);
int FUN_00100d20(void *a0, struct Arg__FUN_00100d20 *a1);
int FUN_00100d50(void *a0, struct Arg__FUN_00100d50 *a1);
int FUN_00100e00(void *a0, struct Arg__FUN_00100e00 *a1);
int FUN_00100ef8(void);
int FUN_00101448(void *a0, struct Arg__FUN_00101448 *a1);
void FUN_00101468(void *a0, struct Arg__FUN_00101468 *a1);
int FUN_00101620(void *a0, struct Args__FUN_00101620 *a1);
int FUN_001016a0(void);
int FUN_001016d8(void);
int FUN_001016f8(void *a0, struct Args__FUN_001016f8 *a1);
int FUN_00101880(void *a0, struct Args__FUN_00101880 *a1);
void FUN_00101a18(void *a0, struct Arg__FUN_00101a18 *a1);
int FUN_00101a50(void *a0, struct Args__FUN_00101a50 *a1);
void FUN_00101aa0(void *a0, struct Arg__FUN_00101aa0 *a1);
int FUN_00101ae0(void *a0, struct Args__FUN_00101ae0 *a1);
int FUN_00101b28(void *a0, struct Args__FUN_00101b28 *a1);
int FUN_00101cf0(void *a0, struct Arg__FUN_00101cf0 *a1);
int FUN_00101f88(void *a0, struct Arg__FUN_00101f88 *a1);
int FUN_00101fc8(void *a0, struct Arg__FUN_00101fc8 *a1);
int FUN_001021e8(void *a0, struct Arg__FUN_001021e8 *a1);
int FUN_00102220(void *a0, struct Args__FUN_00102220 *a1);
int FUN_001023c0(void);
int FUN_00102bb0(void *a0, struct Args__FUN_00102bb0 *a1);
int FUN_00102fd8(void);
int FUN_00102ff8(void);
int FUN_00103020(void *a0, struct Arg__FUN_00103020 *a1);
int FUN_00103060(void *a0, struct Arg__FUN_00103060 *a1);
int FUN_001030a0(void);
int FUN_001030c0(void);
int FUN_001031f8(void);
int FUN_00103498(void *a0, struct Arg__FUN_00103498 *a1);
int FUN_001034c0(void *a0, struct Arg__FUN_001034c0 *a1);
int FUN_001034f0(void *a0, struct Args__FUN_001034f0 *a1);
int FUN_00103578(void *a0, struct Arg__FUN_00103578 *a1);
int FUN_001035b0(void);
int FUN_00103828(void *a0, struct Cmd__FUN_00103828 *a1);
int FUN_001038a8(void *a0, struct Cmd__FUN_001038a8 *a1);
int FUN_00103ae8(void *a0, struct Cmd__FUN_00103ae8 *a1);
int FUN_00103c00(void *a0, struct Cmd__FUN_00103c00 *a1);
int FUN_00103c80(void *a0, struct Cmd__FUN_00103c80 *a1);
int FUN_001044b0(void *a0, struct Rec__FUN_001044b0 *a1);
int FUN_00104810(int, int);
int FUN_001049a0(void *a0, struct Msg__FUN_001049a0 *a1);
int FUN_001049e0(void *a0, struct Cmd__FUN_001049e0 *a1);
void FUN_00104a30(int, int);
void FUN_00104d28(void);
void FUN_00104d48(void);
struct O__FUN_00104d68 *FUN_00104d68(struct O__FUN_00104d68 *a0);
void FUN_00104db8(struct Q__FUN_00104db8 *a0);
void FUN_00104e10(void *a0, short a1);
int FUN_00104e78(void *a0);
void FUN_00104eb8(struct Slot__FUN_00106dc0 *);
void FUN_00106570(struct O__FUN_00106570 *a0);
struct Slot__FUN_001068b8 *FUN_001068b8(struct O__FUN_001068b8 *a0, void *a1, int a2, float a3, float a4, float a5, float a6, float a7);
void FUN_00106c80(void *a0);
void FUN_00106dc0(struct O__FUN_00106dc0 *a0);
struct I__FUN_00106ee0 *FUN_00106ee0(struct O__FUN_00106ee0 *a0, int a1);
void FUN_001072f8(void *, float);
void FUN_00108588(struct O__FUN_00108588 *a0, int a1);
s32 FUN_001085e0(s32 a0);
int FUN_001085f8(struct Obj__FUN_001085f8 *a0);
void FUN_00108610(struct O__FUN_00108610 *a0);
s32 FUN_00108860(s32, s32, s32, s32);
void FUN_00108930(void);
void FUN_00108938(int, int);
void FUN_00108a28(void);
void FUN_00108a48(void);
void FUN_00108a68(int a0, int a1);
void FUN_00108ab0(void);
void FUN_00108ad0(void);
s32 FUN_00108af8(s32, s32);
void FUN_00108bc0(char *a0, void *a1);
s32 FUN_00108be8(s32, s32);
void FUN_00109330(s32 a0);
void FUN_001095f0(int a0, int a1);
void FUN_00109638(void);
void FUN_00109658(void);
struct V3__FUN_00109678 *FUN_00109678(struct V3__FUN_00109678 *a0);
void FUN_001099e0(void *);
void FUN_00109bb8(struct O__FUN_00109bb8 *a0);
void FUN_00109c30(struct O__FUN_00109c30 *a0);
void FUN_00109db0(struct Obj__FUN_00109db0 *a0, short a1);
void FUN_00109db8(struct Obj__FUN_00109db8 *a0, short a1);
void FUN_00109e28(struct Obj__FUN_00109e28 *a0, float a1);
void FUN_00109e30(struct Obj__FUN_00109e30 *a0, int a1, int a2);
void FUN_00109e68(struct Obj__FUN_00109e68 *a0, int a1, float a2);
void FUN_00109ea8(int, int);
void FUN_00109f38(struct Obj__FUN_00109f38 *a0);
void FUN_00109f40(struct O__FUN_00109c30 *, int, float, float, float);
void FUN_0010a4c8(int, int, int, int, int);
void FUN_0010a558(int, int, int, int);
int FUN_0010a5e8(struct Obj__FUN_0010a5e8 *a0);
int FUN_0010a5f0(struct Obj__FUN_0010a5f0 *a0);
float FUN_0010a5f8(struct Obj__FUN_0010a5f8 *a0);
void FUN_0010a600(struct Obj__FUN_0010a600 *a0, int a1);
int FUN_0010a640(struct Obj__FUN_0010a640 *a0);
int FUN_0010a648(struct Obj__FUN_0010a648 *a0);
int FUN_0010a650(struct Obj__FUN_0010a650 *a0);
int FUN_0010a8b0(int);
int FUN_0010c100(struct O__FUN_0010c100 *a0);
void FUN_0010d120(struct Obj__FUN_0010d120 *a0);
int FUN_0010ec48(struct Obj__FUN_0010ec48 *a0);
int FUN_0010ec50(struct Obj__FUN_0010ec50 *a0);
int FUN_0010ec68(struct Obj__FUN_0010ec68 *a0);
void FUN_0010ec78(int a0, int a1);
void FUN_0010ecc0(void);
void FUN_0010ece0(void);
void FUN_0010ed00(void);
void FUN_0010f230(void);
int FUN_00110318(void);
void FUN_00110320(void);
int FUN_00110340(void);
int FUN_00110348(void);
int FUN_00110560(void);
int FUN_00110568(int a0);
struct E16__FUN_00110580 *FUN_00110580(void);
void FUN_001105a0(void);
int FUN_001105c0(int a0);
void FUN_00110b38(int, int);
void FUN_00110c18(void);
void FUN_00110c38(void);
char *FUN_00110c58(char *a0);
void FUN_00110c68(unsigned char *a0, int a1);
void FUN_00110d30(unsigned char *a0, int a1);
void FUN_00110d68(unsigned char *a0, int a1);
void FUN_00110d88(unsigned char *a0, int a1);
void FUN_00110da8(unsigned char *a0);
void FUN_001111e0(unsigned char *a0, int a1);
void FUN_00111370(char *a0);
int FUN_001116f0(unsigned char *a0);
int FUN_00111718(unsigned char *a0);
int FUN_00111728(unsigned char *a0);
int FUN_00111750(unsigned char *a0);
int FUN_00111760(unsigned char *a0);
int FUN_00111770(unsigned char *a0);
int FUN_00111780(unsigned char *a0);
void FUN_00111798(int a0, int a1);
void FUN_001117e8(void);
void FUN_00111808(void);
void FUN_001128a8(int, int);
void FUN_00112948(void);
void FUN_00112968(void);
void FUN_00112d00(struct O__FUN_00112d00 *a0, int a1);
void FUN_00112e30(struct Obj__FUN_00112e30 *a0);
void FUN_00112e40(struct O__FUN_00112e40 *a0, struct V3__FUN_00112e40 *a1, struct V3__FUN_00112e40 *a2, struct V3__FUN_00112e40 *a3, struct V3__FUN_00112e40 *a4);
void *FUN_00112eb0(struct FUN_00112eb0_object__FUN_00112eb0 *a0, unsigned int a1);
void FUN_00112ed8(struct O__FUN_00112ed8 *a0, struct V3__FUN_00112ed8 *a1, int a2);
void FUN_00112f30(char *a0, void *a1, int a2);
void FUN_00115220(int a0, int a1);
void FUN_00115268(void);
void FUN_00115288(void);
void FUN_001152a8(int a0, int a1);
void FUN_001152f0(void);
void FUN_00115310(void);
void FUN_00117148(void);
void FUN_00117160(int a0, int a1);
void FUN_00117188(void);
void FUN_00117e48(void);
void FUN_00118290(void);
void FUN_001182d0(int a0, int a1);
void FUN_00118318(void);
void FUN_00118338(void);
void *FUN_00118358(void *a0);
void FUN_001183a0(void *a0, int a1);
void FUN_00119140(void *);
void FUN_001191c8(int a0, int a1);
void FUN_00119228(void);
void FUN_00119248(void);
void FUN_00119268(int, int, int, int);
void FUN_001193e8(float a0);
void FUN_001193f0(void *a0);
int FUN_00119690(void);
int FUN_00119698(void);
void FUN_001197e0(int);
void FUN_00119820(void);
int FUN_00119840(int);
void FUN_00119880(void);
int FUN_001198b0(void);
int FUN_00119930(char *a0);
int FUN_00119968(char *a0);
void FUN_001199a0(int a0, int a1);
void FUN_001199e8(void);
void FUN_00119a08(void);
void FUN_0011a1c8(int a0, int a1);
void FUN_0011a210(void);
void FUN_0011a230(void);
void FUN_0011a250(int a0, int a1);
void FUN_0011a298(void);
void FUN_0011a2b8(void);
void FUN_0011a2e0(int a0, int a1);
void FUN_0011a328(void);
void FUN_0011a348(void);
void FUN_0011a580(void);
void FUN_0011a5a8(int);
void FUN_0011afd0(void);
void FUN_0011b258(int a0, int a1);
void FUN_0011b2a0(void);
void FUN_0011b2c0(void);
void FUN_0011b2e0(void);
char *FUN_0011b358(char *a0);
void FUN_0011b3b8(char *a0, int a1);
void FUN_0011b608(char *a0, int a1);
int FUN_0011ba08(void *a0, struct Obj__FUN_0011ba08 *a1);
void FUN_0011c1f8(char *a0, int a1);
s32 FUN_0011c250(s32 a0, s32 a1);
s32 FUN_0011c298(s32, s32, s32);
void FUN_0011c908(char *a0, int a1);
int FUN_0011dcf8(void *a0, struct Obj__FUN_0011dcf8 *a1);
void FUN_0011dd38(float, int, int, int, int, int, int);
void FUN_0011dfb8(char *a0, int a1);
int FUN_0011e9a0(void *a0, struct Obj__FUN_0011e9a0 *a1);
void FUN_0011ef70(struct Self__FUN_0011ef70 *a0);
int FUN_0011efc8(struct Obj__FUN_0011efc8 *a0);
void FUN_0011f1f0(struct Obj__FUN_0011f1f0 *a0, int a1);
int FUN_0011fe08(void *a0, struct Obj__FUN_0011fe08 *a1);
int FUN_00120a40(void *a0, struct Obj__FUN_00120a40 *a1);
int FUN_00121dd0(void *a0, struct Obj__FUN_00121dd0 *a1);
struct Obj__FUN_00121ef0 *FUN_00121ef0(struct Obj__FUN_00121ef0 *a0);
void FUN_00121f28(char *a0, int a1);
void FUN_00121fa0(int, int, int, int, int, int, int, int, float, float, float, int, int);
void FUN_00122620(char *a0, int a1);
int FUN_00122cf0(struct Obj__FUN_00122cf0 *a0);
void FUN_00122e00(int a0, int a1, int a2, int a3);
void FUN_00122e68(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, float a8, float a9, float a10, int a11);
char *FUN_00122fd0(char *a0, int a1, int a2, int a3);
char *FUN_00123238(char *a0, int a1, int a2, int a3, float a4, float a5);
void FUN_001240b0(char *a0, int a1);
void FUN_00125550(char *a0, int a1);
void FUN_00127500(char *a0, int a1);
char *FUN_001297b8(char *a0, int a1, int a2, int a3, int a4, int a5);
char *FUN_0012a510(char *a0, float a1, float a2, float a3, float a4);
char *FUN_0012b090(char *a0, int a1, int a2, long a3, float a4, float a5);
void FUN_0012b760(struct Obj__FUN_0012b760 *a0, int a1);
char *FUN_0012bcc0(char *a0, float a1);
void FUN_0012c188(char *a0, int a1);
char *FUN_0012caa8(char *a0);
char *FUN_0012d2d8(char *a0, int a1, int a2);
void FUN_0012d328(char *a0, int a1);
void FUN_0012d640(char *a0, int a1);
void FUN_0012d9f8(char *a0, int a1);
char *FUN_0012e0f0(char *a0, float a1, int a2);
void FUN_0012e150(char *a0, int a1);
void FUN_0012e290(char *a0, int a1);
void FUN_0012e680(char *a0, int a1);
void FUN_0012ec60(char *a0, int a1);
void FUN_0012f1c8(char *a0, int a1);
void FUN_0012f910(char *a0, int a1);
void FUN_001308f8(char *a0, int a1);
struct Obj__FUN_00131158 *FUN_00131158(struct Obj__FUN_00131158 *a0);
void FUN_001311a0(char *a0, int a1);
void FUN_001317b8(char *a0, int a1);
void FUN_00131f80(char *a0, int a1);
int FUN_001321f0(struct Obj__FUN_001321f0 *a0);
struct Obj__FUN_00132510 *FUN_00132510(struct Obj__FUN_00132510 *a0);
void FUN_00132558(char *a0, int a1);
struct Obj__FUN_001328d8 *FUN_001328d8(struct Obj__FUN_001328d8 *a0);
void FUN_00132918(char *a0, int a1);
int FUN_00132970(struct Obj__FUN_00132970 *a0);
struct Obj__FUN_00132bf8 *FUN_00132bf8(struct Obj__FUN_00132bf8 *a0);
void FUN_00132c38(char *a0, int a1);
struct Obj__FUN_00133328 *FUN_00133328(struct Obj__FUN_00133328 *a0);
void FUN_00133368(char *a0, int a1);
int FUN_001333c0(char *a0);
void FUN_00133a18(char *a0, int a1);
void FUN_00133c68(Inner__FUN_001defb8 *, int, Inner__FUN_001defb8 *);
struct Obj__FUN_00134bf8 *FUN_00134bf8(struct Obj__FUN_00134bf8 *a0);
void FUN_00134c30(char *a0, int a1);
char *FUN_00134f08(char *a0, int a1, int a2, int a3);
void FUN_00135190(char *a0, int a1);
void FUN_00135788(char *a0, int a1);
char *FUN_00135e40(char *a0, float a1);
void FUN_00135e88(char *a0, char *a1);
void FUN_00136048(char *a0, int a1);
void FUN_00136350(char *a0, int a1);
char *FUN_001366d0(char *a0);
void FUN_00136728(char *a0, int a1);
void FUN_00136a18(char *a0, int a1);
void FUN_00136a78(char *a0);
int FUN_00136ae8(struct Obj__FUN_00136ae8 *a0);
void FUN_00136b58(char *);
struct Obj__FUN_00136eb8 *FUN_00136eb8(struct Obj__FUN_00136eb8 *a0);
void FUN_00136ef8(char *a0, int a1);
void FUN_00137430(char *a0, int a1);
char *FUN_001396d0(char *a0, int a1, int a2);
void FUN_00139730(char *a0, int a1);
int FUN_00139980(void *a0, struct Obj__FUN_00139980 *a1);
int FUN_001399b0(char *a0, char *a1);
char *FUN_00139a78(char *a0, int a1, int a2);
void FUN_00139ac8(char *a0, int a1);
int FUN_00139bd8(void *a0, struct Obj__FUN_00139bd8 *a1);
int FUN_00139c08(struct Obj__FUN_00139c08 *a0, struct Obj__FUN_00139c08 *a1);
struct Obj__FUN_00139d30 *FUN_00139d30(struct Obj__FUN_00139d30 *a0);
void FUN_00139d68(char *a0, int a1);
void FUN_00139f98(char *a0, int a1);
int FUN_0013a0b8(struct Obj__FUN_0013a0b8 *a0);
char *FUN_0013a110(char *a0, float a1);
char *FUN_0013a220(char *a0, int a1);
void FUN_0013a280(char *a0, int a1);
struct Obj__FUN_0013a588 *FUN_0013a588(struct Obj__FUN_0013a588 *a0);
void FUN_0013a5c0(char *a0, int a1);
int FUN_0013a618(void *a0);
int FUN_0013a638(void *a0);
int FUN_0013a658(char *a0);
struct Obj__FUN_0013a770 *FUN_0013a770(struct Obj__FUN_0013a770 *a0);
void FUN_0013a7a8(char *a0, int a1);
int FUN_0013a800(void *a0);
int FUN_0013a820(char *a0);
int FUN_0013bc00(void *a0, struct Obj__FUN_0013bc00 *a1);
struct Obj__FUN_0013bd50 *FUN_0013bd50(struct Obj__FUN_0013bd50 *a0);
void FUN_0013bd88(char *a0, int a1);
struct Obj__FUN_0013bed8 *FUN_0013bed8(struct Obj__FUN_0013bed8 *a0);
void FUN_0013bf10(char *a0, int a1);
int FUN_0013bf68(void *a0);
int FUN_0013bf88(void *a0);
int FUN_0013bfb0(char *a0);
void FUN_0013cab8(char *a0, int a1);
char *FUN_0013d898(char *a0, int a1, int a2);
void FUN_0013d8e0(char *a0, int a1);
void FUN_0013dfd8(char *a0, int a1);
struct Obj__FUN_0013e120 *FUN_0013e120(struct Obj__FUN_0013e120 *a0);
struct Obj__FUN_0013e748 *FUN_0013e748(struct Obj__FUN_0013e748 *a0);
void FUN_0013e780(char *a0, int a1);
void FUN_0013f0a0(char *a0, int a1);
void FUN_0013f518(char *a0, int a1);
char *FUN_0013f6d0(char *a0, int a1, int a2);
void FUN_0013f718(char *a0, int a1);
int FUN_0013f770(void *a0, struct Obj__FUN_0013f770 *a1);
void FUN_0013f9e0(char *a0, int a1);
int FUN_0013faf0(void *a0, struct Obj__FUN_0013faf0 *a1);
s32 FUN_0013fb20(void *a0, void *a1);
void FUN_0013fb68(int, int);
void FUN_00140f40(void);
void FUN_00140f60(void);
void FUN_00140f80(float *a0);
void FUN_00140fb0(float *a0);
void FUN_00140ff0(float *a0);
float FUN_00141158(float a0, float a1, float a2, float a3, float a4);
void FUN_00141fc8(float *a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7);
void FUN_00142168(float *a0, float a1, float a2, float a3);
void FUN_001421f0(float *a0, float a1);
void FUN_00142318(float *a0, float a1);
void FUN_00142388(float *a0, float a1, float a2, float a3);
void FUN_001423f8(void *, char *, char *);
float *FUN_001424a8(float *a0, float *a1, V3__FUN_001424a8 *a2);
float *FUN_00142640(float *a0, float *a1, V3__FUN_00142640 *a2);
float *FUN_001427d0(float *a0, float *a1, V3__FUN_001427d0 *a2);
void FUN_00142a10(struct Q__FUN_00104e10 *, short, float, float, float);
void FUN_00142ae0(void *, struct Q__FUN_00104e10 *, void *);
s32 FUN_00142bb0(s32);
int FUN_00142c60(long a0);
float FUN_00142c98(short a0);
int FUN_00142d50(int a0);
short FUN_00142d70(float a0, float a1);
float FUN_00142db0(struct Vec3__FUN_00142db0 *a0, struct Vec3__FUN_00142db0 *a1, struct Vec3__FUN_00142db0 *a2);
float FUN_00142df8(struct Vec2__FUN_00142df8 *a0, struct Vec2__FUN_00142df8 *a1, struct Vec2__FUN_00142df8 *a2);
void FUN_00142f98(float *a0, short a1);
void FUN_00143018(float *a0, struct Vec3__FUN_00143018 *a1, short a2);
void FUN_001430c8(float *a0, struct Vec3__FUN_001430c8 *a1, short a2, float a3);
void FUN_00143508(float *a0, struct Vec3__FUN_00143508 *a1);
int FUN_00144098(short a0, short a1, int *a2);
short FUN_001440e0(short a0, short a1, float a2, float a3, float a4);
void FUN_001441b8(void *a0, void *a1);
void FUN_00144250(float *a0);
int FUN_00144288(void *a0);
void FUN_00145c58(int a0, int a1);
void FUN_00145cc0(void);
void FUN_00145ce0(void);
void FUN_00145d00(int a0);
void FUN_00145d20(int a0, int a1, int a2);
int FUN_00145fa8(int);
void FUN_00146030(void);
void FUN_00146038(int a0, int a1, int a2);
char FUN_00147710(void);
void FUN_00147c78(int a0);
void FUN_00147e10(void);
void FUN_00148108(int a0);
void FUN_001481c8(int a0);
int FUN_001481d0(void);
int FUN_00148358(char *a0);
void FUN_001483d0(void *);
void FUN_001485d0(unsigned short *a0, unsigned short *a1);
void FUN_00148600(short *a0, const char *a1);
void FUN_00148630(char *a0, unsigned short *a1);
void FUN_00148668(unsigned short *a0, unsigned short *a1, int a2);
void FUN_001486b0(unsigned short *a0, unsigned short *a1);
void FUN_00148708(unsigned short *a0, char *a1);
int FUN_00148758(unsigned short *a0);
int FUN_001487c0(void *, void *);
void FUN_00148cc0(void);
void FUN_00148cc8(void);
int FUN_00148cd8(void);
void FUN_00148ce8(int a0, int a1);
void FUN_00148d38(void);
void FUN_00148d58(void);
void FUN_00148d78(int a0);
void FUN_00148dd0(int a0);
void FUN_00148dd8(void);
void FUN_00148fa0(void);
void FUN_00149010(void);
void FUN_001490b8(void);
void FUN_00149160(void);
int FUN_00149228(void);
void FUN_001498b0(int);
void FUN_00149b08(int a0, int a1);
void FUN_00149b78(void);
void FUN_00149b98(void);
void FUN_0014a180(char *a0, int a1);
void FUN_0014b3f0(int, int);
void FUN_0014b558(void);
void FUN_0014b578(void);
void FUN_0014b5a0(void);
void FUN_0014b6a8(void);
int FUN_0014b6e0(struct Obj__FUN_0014b6e0 *a0);
void FUN_0014be00(void);
void FUN_0014d338(int a0, int a1);
void FUN_0014d380(void);
void FUN_0014d3a0(void);
void FUN_0014d3c0(struct Hdr__FUN_0014d3c0 *a0);
void FUN_0014d400(void);
void FUN_0014d408(int a0);
int FUN_0014d410(int, int, int);
int FUN_0014d500(void *a0);
void FUN_0014dbd8(int a0, int a1, int a2, int a3);
void FUN_0014dc30(int a0, int a1, int a2, int a3);
void FUN_0014dcb0(int a0, int a1, int a2, int a3);
void FUN_0014dd30(int a0, int a1, int a2, int a3);
s32 FUN_0014ddb0(s32, s32, s32);
int FUN_0014df28(void *a0);
int FUN_0014e6b8(void *a0);
void FUN_0014efd0(s32 a0, s32 a1, s32 a2, s32 a3);
void FUN_0014f040(s32 a0, s32 a1, s32 a2, s32 a3);
void FUN_0014f0b0(s32 a0, s32 a1, s32 a2, s32 a3);
int FUN_0014f820(void);
void FUN_0014f840(int a0, int a1);
void FUN_0014f890(void);
void FUN_0014f8b0(void);
int FUN_0014fd40(void);
int FUN_0014fd48(void);
void FUN_0014fe18(void);
void FUN_0014fe28(int a0);
void FUN_0014fe68(void);
int FUN_0014feb8(void);
void FUN_001502f8(int a0, int a1);
void FUN_00150340(void);
void FUN_00150360(void);
void FUN_00154f60(struct S__FUN_00154f60 *a0);
struct Obj__FUN_001552b8 *FUN_001552b8(struct Obj__FUN_001552b8 *a0);
struct Obj__FUN_00155760 *FUN_00155760(struct Obj__FUN_00155760 *a0);
struct Obj__FUN_00155c58 *FUN_00155c58(struct Obj__FUN_00155c58 *a0);
void FUN_001578b8(void *a0, int a1);
void FUN_001581f8(void);
void FUN_00158230(int, int, int, int, int, int, int, int);
char *FUN_00158368(struct P__FUN_00158368 *a0);
void FUN_001594b8(struct Obj__FUN_001594b8 *a0);
void FUN_001594f0(int, int);
void FUN_0015af38(void);
void FUN_0015af58(void);
void FUN_0015af78(void);
int FUN_0015ce50(void *a0);
float FUN_0015d158(void *a0, int a1, int a2, int a3);
int FUN_0015d1a0(void *a0, int a1, int a2, int a3);
int FUN_0015d200(void *a0, int a1, int a2, int a3);
int FUN_0015d258(void *a0, int a1, int a2, int a3);
int FUN_0015d2b0(void *a0, int a1, int a2, int a3, float *a4);
int FUN_0015d310(void *a0, int a1, int a2, int a3, int *a4);
int FUN_0015d378(void *a0, int a1, int a2, int a3, int *a4);
int FUN_0015d3e0(void *a0, int a1, int a2, int a3, int *a4);
int FUN_0015d600(void *a0, int a1, int a2, int a3);
int FUN_0015d7b0(int a0, int *a1);
int FUN_0015d7f8(int a0, int *a1);
void FUN_0015daf0(int a0, int a1, int a2, int a3);
float FUN_0015db38(void *a0, int a1, int a2, int a3);
int FUN_0015db80(void *a0, int a1, int a2, int a3);
int FUN_0015dbe0(void *a0, int a1, int a2, int a3);
int FUN_0015dc40(void *a0, int a1, int a2, int a3);
int FUN_0015dca0(void *);
void FUN_0015dd08(char *a0, int a1);
struct Obj__FUN_0015e478 *FUN_0015e478(struct Obj__FUN_0015e478 *a0);
void FUN_0015e490(struct Obj__FUN_0015e490 *a0, int a1);
void FUN_0015e4c0(void);
struct S__FUN_0015e650 *FUN_0015e650(struct S__FUN_0015e650 *a0);
void FUN_0015e6a0(struct Key__FUN_0015e6a0 *a0, int a1, int a2, int a3);
void FUN_0015e6d8(struct Key__FUN_0015e6d8 *a0, int *a1, int *a2, int *a3);
int FUN_0015e718(int *a0);
int FUN_0015e758(struct Key__FUN_0015e758 *a0, struct Key__FUN_0015e758 *a1);
void FUN_0015e790(struct Key__FUN_0015e790 *a0, struct Key__FUN_0015e790 *a1);
void FUN_0015ea48(int a0, int a1);
void FUN_0015ea90(void);
void FUN_0015eab0(void);
void FUN_0015ead0(int, float);
int FUN_0015ebf8(void);
void FUN_0015f3a0(int);
void FUN_0015f4a8(int a0);
void FUN_0015f4d0(int a0);
void FUN_0015f5f8(void);
void FUN_0015f950(void);
void FUN_00160400(void);
void FUN_00160408(void);
void FUN_00160430(void);
void FUN_00160d30(void);
void FUN_00161b60(int);
void FUN_00161cf0(void);
void FUN_00161e50(void);
void FUN_001628f8(int a0);
void FUN_00162950(void);
int FUN_00162a20(struct V3__FUN_001a0538 *, float);
int FUN_00162bf8(struct P__FUN_00162bf8 *a0);
void FUN_00162c70(void);
void FUN_00162fe8(int, int);
void FUN_001631a0(int, struct Vec__FUN_001c8b68 *, long, int);
int FUN_001633b0(void);
void FUN_00163408(float, float, int, int, int, int, int, int, int);
int FUN_00164d40(int);
void FUN_00164e10(void);
void FUN_00165500(void);
int FUN_00165ac8(void);
void FUN_00165d68(void);
float FUN_00166340(void);
void FUN_00166348(float a0);
float FUN_00166380(void);
float FUN_00166388(void);
float FUN_00166390(void);
void FUN_001663b0(float a0);
void FUN_001663b8(float a0);
void FUN_001663d0(struct S__FUN_001663d0 *a0);
void FUN_00166428(struct S__FUN_00166428 *a0);
struct Obj__FUN_00166480 *FUN_00166480(struct Obj__FUN_00166480 *a0);
void FUN_001664a8(int, int);
void FUN_00166600(void);
void FUN_00166620(void);
void FUN_00166640(void);
void FUN_00166738(int a0);
void FUN_00166b60(void);
void FUN_00167038(char *a0, int a1, int a2);
int FUN_00167208(int a0, int a1);
int FUN_00167240(int a0);
void FUN_00167690(void *a0, s32 a1);
void FUN_00167c88(int a0, int a1);
void FUN_00167cd0(void);
void FUN_00167cf0(void);
int FUN_00167d10(void);
void FUN_00167d70(int, int);
void FUN_00167e00(void);
void FUN_00167e20(void);
void *FUN_00167e40(void *a0);
void FUN_00167e68(unsigned char *a0);
int FUN_00167ed0(unsigned int a0);
void FUN_00167ef8(int, int, int, int);
void FUN_00167f80(void);
void FUN_00167fb0(void);
void FUN_00168248(int a0);
void FUN_001682c8(int a0);
void FUN_001686d8(void);
int FUN_00169160(void *a0);
void FUN_001694f0(void);
void FUN_00169b00(void);
void FUN_00169b40(void);
void FUN_00169b90(void);
void FUN_00169bc0(char a0, char a1, int a2);
void FUN_00169c58(int a0);
void FUN_00169c70(int);
struct obj__FUN_0016a160 *FUN_0016a160(struct obj__FUN_0016a160 *a0);
void *FUN_0016a1b0(void);
void FUN_0016a580(void *);
int FUN_0016ab90(char *a0);
int FUN_0016abc0(char *a0);
void FUN_0016abf0(void *);
void FUN_0016b408(short *a0);
void FUN_0016b428(struct S__FUN_0016b428 *a0);
void FUN_0016b448(void *);
void FUN_0016b488(int, int);
void FUN_0016b568(void);
void FUN_0016b588(void);
void FUN_0016b700(char *);
void FUN_0016b7a0(char *a0, int a1);
void FUN_0016b7d0(char *a0, int a1);
void FUN_0016b7f0(char *a0, char *a1);
void FUN_0016b830(char *a0);
void FUN_0016b868(char *a0, int a1);
void FUN_0016b870(char *a0, int a1, int a2, int a3);
void FUN_0016b8a0(struct O__FUN_0016b8a0 *a0, int a1, int a2);
void FUN_0016b950(void *);
void FUN_0016b9f0(char *a0, int a1);
void FUN_0016ba20(char *a0, int a1);
void FUN_0016ba48(char *a0, float a1);
void FUN_0016ba78(char *a0, float a1);
void FUN_0016ba80(char *a0, int a1);
void FUN_0016ba88(char *a0);
void FUN_0016bca0(char *a0, const char *a1);
void FUN_0016bea0(char *a0, int a1);
void FUN_0016bef0(char *a0);
void FUN_0016bf68(char *a0, int a1);
void FUN_0016bf70(char *a0, const char *a1);
void FUN_0016c320(char *a0);
void FUN_0016c418(char *, int);
void FUN_0016c778(void *, int);
void FUN_0016c8b8(char *a0);
int FUN_0016c900(char *a0, int a1);
int FUN_0016cca0(char *a0, int a1, int a2);
int FUN_0016ccd8(char *a0, int a1);
int FUN_0016cdc0(char *a0, int a1, int a2);
void FUN_0016da58(char *a0, int a1, int a2, int a3);
char *FUN_0016ddf0(void *);
void FUN_0016de80(char *a0, int a1);
void FUN_0016dea8(char *a0, const char *a1);
void FUN_0016dee8(void *a0);
char *FUN_0016df08(int a0, int a1);
void FUN_0016e720(char *a0);
void FUN_0016e968(char *a0, int a1);
void FUN_0016e988(char *a0, int a1, char *a2);
char *FUN_0016e9d0(char *a0);
void FUN_0016ea28(char *a0, int a1);
s32 FUN_0016eb30(void *a0, u32 a1);
void FUN_0016ebf8(char *a0, const char *a1);
void FUN_0016ec30(char *a0, int a1);
char *FUN_0016ec38(int a0, int a1);
char *FUN_0016fdb8(char *a0);
void FUN_0016fe18(char *a0, int a1);
void FUN_0016fe40(char *a0, int a1, int a2, int a3);
void FUN_0016fe68(char *a0, int a1, int a2);
void FUN_0016fe88(char *a0, int a1);
void FUN_0016feb0(void *a0, void *a1);
void FUN_0016fef0(char *a0);
void FUN_00170528(void);
char *FUN_00170558(char *a0);
void FUN_00170650(int, char *);
void FUN_00170b28(void *);
void FUN_00170c10(int, int);
int FUN_001712a0(struct O__FUN_001712a0 *a0);
int FUN_001712a8(struct O__FUN_001712a8 *a0, unsigned int a1);
void *FUN_001712d8(int, const char *);
void FUN_001714e8(int a0, int a1);
void FUN_00171540(void);
void FUN_00171560(void);
void FUN_00171580(void);
int FUN_001719b8(void *a0);
void FUN_00171a88(int a0);
void FUN_00171c78(int a0, int a1);
void FUN_00171cc0(void);
void FUN_00171ce0(void);
void FUN_00171d00(int a0, int a1);
void FUN_00171d48(void);
void FUN_00171d68(void);
int *FUN_00171d90(void);
void *FUN_00171e18(char *a0);
void FUN_00171e50(char *a0, int a1);
void FUN_00171e78(void);
char *FUN_00171ea0(void);
void FUN_00171f18(void);
int FUN_00171f48(int a0, char *a1, int a2);
void FUN_00171f90(int a0, int a1);
void FUN_00171fd8(void);
void FUN_00171ff8(void);
void FUN_00172018(short *a0);
void FUN_00172050(float a0);
void FUN_00172060(void);
void FUN_00172488(void);
void FUN_001725d8(void);
void FUN_00172600(int a0);
void FUN_00172608(short *a0);
void FUN_00172710(void);
void FUN_00172758(void);
void FUN_00172888(void);
void FUN_00172ac0(struct vec__FUN_00173028 *, int, int, int, int, int, int, int, int, int);
void FUN_00172dc0(float a0);
void FUN_00173028(void);
void FUN_001730a8(struct N__FUN_001730a8 *a0);
void FUN_001730e0(void *a0, int a1);
void FUN_00173128(struct N__FUN_00173128 *a0);
void FUN_001731d0(struct N__FUN_001731d0 *a0);
void FUN_00173278(void *a0);
void FUN_00173298(struct N__FUN_00173298 *a0);
struct Obj__FUN_00174798 *FUN_00174798(struct Obj__FUN_00174798 *a0);
void FUN_001747d0(int a0, int a1);
void FUN_00174850(void);
void FUN_00174870(void);
void FUN_00174890(void);
void *FUN_001748d8(void);
void **FUN_00174900(void **a0);
void FUN_00174910(void **a0);
void FUN_00174928(struct N__FUN_00174928 *a0, struct N__FUN_00174928 *a1);
int FUN_00174ae0(struct Node__FUN_00174ae0 *a0);
void FUN_00174b78(int **a0);
void *FUN_00174bc8(s32 a0, s32 a1, s32 a2);
struct Iter__FUN_00174ce0 *FUN_00174ce0(struct Iter__FUN_00174ce0 *a0, struct Node__FUN_00174ce0 **a1, s64 a2);
void FUN_00174d78(struct node__FUN_00174d78 *a0, int a1);
void FUN_00174dc8(struct Iter__FUN_00174dc8 *a0);
void FUN_00174e70(int a0, int a1);
void FUN_00174eb8(void);
void FUN_00174ed8(void);
void FUN_00174ef8(int a0, int a1);
void FUN_00174f40(void);
void FUN_00174f60(void);
void FUN_00174f80(int a0);
int FUN_00174f88(int a0, int a1);
int FUN_00174ff0(int a0, int a1);
void FUN_00175058(int a0);
void FUN_00175118(void);
void FUN_00175218(void);
s32 FUN_00175228(s32 a0, s32 a1);
void FUN_00175880(int, int, int);
void FUN_00175a20(unsigned short *a0);
int *FUN_00175c30(int, char *, int);
int FUN_00175f10(unsigned char *a0, int a1);
void FUN_00176508(void);
void FUN_00176630(int, int, char *, int, int);
void FUN_00176720(int a0, int a1, int a2, int a3);
void FUN_00176780(void);
int FUN_001767c8(void);
int FUN_001767f0(void);
void FUN_001767f8(void);
void FUN_00176878(int);
void FUN_00176cf8(void);
void FUN_00176d30(void);
void FUN_00176d40(void);
int *FUN_00176d48(char *);
int *FUN_00176ec0(char *a0);
struct E__FUN_00177078 *FUN_00177078(struct E__FUN_00177078 *a0, int a1, int a2);
void FUN_001772f0(int a0, int a1);
void FUN_00177338(void);
void FUN_00177358(void);
void FUN_00177748(void);
void FUN_00177758(void);
void FUN_00179788(void);
void FUN_00179800(void *a0, f32 *a1, f32 *a2);
int FUN_00179850(void);
int FUN_00179858(struct O__FUN_00179858 *a0, float a1);
struct P__FUN_001798b0 *FUN_001798b0(struct P__FUN_001798b0 *a0);
void FUN_001798c0(int a0, int a1);
void FUN_00179940(void);
void FUN_00179960(void);
void FUN_00179988(void);
void FUN_001799b8(void);
int FUN_00179a08(void);
void FUN_00179a10(int);
void FUN_00179c80(void);
void FUN_00179cd0(void);
void FUN_00179d28(int a0);
void FUN_00179d30(void);
int FUN_00179d38(void);
void FUN_00179d48(void);
void FUN_00179dc0(void);
void FUN_00179e10(void);
void FUN_00179e88(void);
void FUN_00179e90(int a0, int a1);
void FUN_00179eb8(void);
void FUN_00179ee8(int, int, int);
void FUN_0017a030(void *);
void FUN_0017a110(char *a0, char *a1, int a2);
void FUN_0017a158(int a0, int a1);
void FUN_0017a1c8(void);
void FUN_0017a1e8(void);
void FUN_0017a208(void);
void FUN_0017a258(void);
void FUN_0017a2b8(void);
int FUN_0017a2e0(int *);
int FUN_0017a760(void);
int FUN_0017a7c0(int *a0);
void FUN_0017a800(int, int, int, int);
int FUN_0017b218(void);
void FUN_0017b238(int a0, int a1);
void FUN_0017b280(void);
void FUN_0017b2a0(void);
void FUN_0017b2c0(int a0, int a1);
void FUN_0017b308(void);
void FUN_0017b328(void);
void FUN_0017b348(void);
void FUN_0017b350(int a0);
void FUN_0017b378(void);
void FUN_0017b380(int a0);
void FUN_0017b3b0(void);
int FUN_0017b3d8(void);
void FUN_0017b3f0(void);
void FUN_0017b418(void);
void FUN_0017b438(void);
void FUN_0017b458(void);
void FUN_0017b478(int a0, int a1);
void FUN_0017b498(int a0, int a1, int a2);
void FUN_0017b4b8(void);
void FUN_0017b4e0(void);
void FUN_0017b640(struct Obj__FUN_0017b640 *a0);
int FUN_0017bb98(char *a0, char *a1);
void FUN_0017bbc8(void *);
void FUN_0017bce8(void *, int, int);
unsigned FUN_0017be58(struct Node__FUN_0017be58 **a0);
struct N__FUN_0017bee8 *FUN_0017bee8(struct L__FUN_0017bee8 *a0, unsigned int a1);
void FUN_0017c138(int a0, struct Node__FUN_0017c138 *a1, struct Node__FUN_0017c138 **a2, int *a3);
void FUN_0017c160(int a0, struct Node__FUN_0017c160 *a1, struct Node__FUN_0017c160 *a2, struct Node__FUN_0017c160 **a3, int *a4);
void FUN_0017c1a0(int a0, struct N__FUN_0017c1a0 *a1, struct N__FUN_0017c1a0 **a2, int *a3);
int FUN_0017c1f8(void);
void FUN_0017c2a8(int, int, int, int);
void FUN_0017c388(int a0);
void FUN_0017c448(void);
void FUN_0017c548(void);
int FUN_0017c688(void);
void FUN_0017c690(void);
void FUN_0017c6b0(void);
int FUN_0017c6b8(int a0, int a1);
int FUN_0017c6e8(void);
int FUN_0017c708(void);
int FUN_0017c720(int a0);
void FUN_0017c738(int a0, int a1);
void FUN_0017c778(int a0);
void FUN_0017c7a0(int a0);
void FUN_0017c7e8(void);
void FUN_0017c808(void);
void FUN_0017c838(int, int);
void FUN_0017ca28(void);
void FUN_0017ca48(void);
void FUN_0017ca68(struct O__FUN_0017d2d0 *);
void FUN_0017cb00(struct O__FUN_0017cb00 *a0, int a1);
void FUN_0017cb78(int a0, int a1);
void FUN_0017cb98(struct O__FUN_0017cb98 *a0, unsigned int a1, int a2);
void *FUN_0017cbf8(struct O__FUN_0017cbf8 *a0);
void FUN_0017cc70(struct Obj__FUN_0017cc70 *a0, int *a1);
void FUN_0017cd50(struct O__FUN_0017cbf8 *);
void FUN_0017cff0(struct Obj__FUN_0017cff0 *a0, int a1);
int FUN_0017cff8(void);
struct O__FUN_0017d2d0 *FUN_0017d2d0(struct O__FUN_0017d2d0 *a0);
void FUN_0017d318(void *);
void FUN_0017d3c8(void *);
int FUN_0017d480(struct O__FUN_0017d480 *a0, int a1);
void FUN_0017d4e0(struct Obj__FUN_0017d4e0 *a0);
void FUN_0017d510(int a0, int a1);
void FUN_0017d558(void);
void FUN_0017d578(void);
void FUN_0017d5a0(int a0, int a1);
void FUN_0017d5e8(void);
void FUN_0017d608(void);
void FUN_0017d628(void);
struct Item__FUN_0017d7f0 *FUN_0017d7f0(struct Obj__FUN_0017d7f0 *a0, int a1);
short FUN_0017d818(struct Obj__FUN_0017d818 *a0, int a1);
long FUN_0017d9b0(int, int);
void FUN_0017ea10(void);
void FUN_0017ea20(void);
void FUN_0017ea30(float a0);
void FUN_0017ea50(void);
void FUN_0017eac8(struct Obj__FUN_0017eac8 *a0, int a1, long a2);
void FUN_0017eb08(void);
void FUN_0017eb38(float a0, float a1, float a2);
int FUN_00180d48(struct O__FUN_00180d48 *a0);
int FUN_00180de0(int);
int FUN_00180e10(int a0, int a1);
void FUN_00181530(int, int);
void FUN_001815d8(void);
void FUN_001815f8(void);
int FUN_00181618(int a0);
int FUN_00181650(void);
int FUN_00181658(void);
int FUN_00181660(void);
int FUN_00181688(void);
int FUN_00181690(int a0);
void FUN_00181698(void);
int FUN_001816a0(void);
void FUN_001816c8(void);
int FUN_001816d0(void);
void FUN_001816d8(void);
void FUN_001816e0(void);
void FUN_001816e8(void);
void FUN_001816f0(int a0, int a1);
void FUN_00181738(void);
void FUN_00181758(void);
void FUN_00181778(void);
int FUN_001819b8(void);
int FUN_001819c0(void);
void FUN_001819c8(void);
void FUN_00181bb8(long *a0);
void FUN_00181bd0(void);
void FUN_00181c88(void);
void FUN_00181cb8(void);
void FUN_00181ce8(struct O__FUN_00181ce8 *a0);
void FUN_00181e88(struct O__FUN_00181e88 *a0);
void FUN_00181ef8(struct O__FUN_00181ef8 *a0);
void FUN_00182110(struct O__FUN_00182110 *a0);
void FUN_00182188(void);
void FUN_00182260(void);
void FUN_001822a0(void *);
void FUN_00182420(void);
void FUN_00182558(struct O__FUN_00188e30 *);
void FUN_00182690(struct O__FUN_00182690 *a0);
void FUN_00182700(void(*)(void));
void FUN_00183178(s32 a0);
void FUN_00183dd8(void);
void FUN_00183f70(void *, int);
int FUN_00184158(int a0);
int FUN_001846f0(int a0, struct S__FUN_001846f0 *a1, short a2, int a3);
void FUN_00184740(int a0);
void FUN_00184748(int a0);
int FUN_00184ba8(int a0);
void FUN_00185250(void *, int);
int FUN_001856a0(int, int, struct S__FUN_00186448 *);
int FUN_00185870(int, int, struct S__FUN_001865c8 *);
int FUN_00185af8(int, int, struct S__FUN_001864b8 *);
int FUN_00185e30(int, int, struct S__FUN_00186448 *, int, int);
int FUN_001862d0(int, int, struct S__FUN_00186638 *, int, int);
int FUN_00186448(int a0, int a1, int a2);
int FUN_001864b8(int a0, int a1, int a2, int a3);
int FUN_001865c8(int a0, int a1, int a2);
int FUN_00186638(int a0, int a1, int a2);
int FUN_001866a8(int a0, int a1, int a2, int a3);
int FUN_001867b8(int a0, int a1, int a2);
void FUN_001881c0(char *a0);
void FUN_00188550(struct O__FUN_001b3a70 *, int, struct Vec__FUN_001b3a70 *, int);
void FUN_00188710(struct Obj__FUN_00278fa0 *, int);
void FUN_001887d0(char *a0, int a1);
void FUN_00188980(void);
void FUN_001889a0(int a0, int a1, struct V__FUN_001889a0 *a2);
int FUN_00188b10(void *, char *, int);
unsigned FUN_00188c60(struct Obj__FUN_00188c60 *a0);
float FUN_00188c88(void *a0);
V3__FUN_00188d68 FUN_00188d68(int a0);
void FUN_00188e30(struct O__FUN_00188e30 *a0, struct S__FUN_00188e30 *a1);
void FUN_00188ea8(struct O__FUN_00188ea8 *a0, short a1);
void FUN_00188f00(struct O__FUN_00188f00 *a0, float a1);
void FUN_00188f60(struct O__FUN_00188f60 *a0, unsigned short a1);
long FUN_00188fc8(struct Obj__FUN_00188fc8 *a0);
void FUN_00189290(struct Obj__FUN_00189290 *a0, float a1);
void FUN_00189318(struct M__FUN_001c9380 *, struct O__FUN_001c9380 *, int);
void FUN_00189be8(int, int);
void FUN_00189e48(void);
void FUN_00189e68(void);
struct E__FUN_00189e88 *FUN_00189e88(int a0);
int FUN_00189f38(int a0);
int FUN_0018a848(int a0);
void FUN_0018a868(int a0, int a1);
f32 FUN_0018a8b0(f32 a0);
void FUN_0018a928(void);
void FUN_0018a948(void);
int FUN_0018a968(void);
void FUN_0018a970(int a0, int a1);
void FUN_0018a9b8(void);
void FUN_0018a9d8(void);
void FUN_0018a9f8(void);
void FUN_0018ad50(int a0);
void FUN_0018ad88(int a0);
void FUN_0018adc8(int a0, Xf__FUN_0018adc8 *a1);
void FUN_0018ae58(int);
int FUN_0018af88(int a0);
void FUN_0018b2c0(void *, int, int, int, int, int, int, int, float, float, float, int, int, int, int, int);
struct O__FUN_0018b700 *FUN_0018b700(struct O__FUN_0018b700 *a0);
struct O__FUN_0018b780 *FUN_0018b780(struct O__FUN_0018b780 *a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, float a8, float a9, float a10, int a11, int a12, int a13, int a14, int a15);
int FUN_0018de00(int, int, float, int, int, int, int, int);
void FUN_0018df00(int a0, int a1, int a2, int a3, int a4);
int FUN_0018e238(int a0);
void FUN_0018e298(int a0);
void FUN_0018eaf8(struct O__FUN_0018eaf8 *a0);
void FUN_00190418(void *);
int FUN_00191238(struct K__FUN_00191238 *a0, struct K__FUN_00191238 *a1);
struct O__FUN_00191f90 *FUN_00191f90(struct O__FUN_00191f90 *a0);
void FUN_00192008(int, int);
void FUN_00192350(void);
void FUN_00192370(void);
struct V__FUN_00192460 *FUN_00192460(struct V__FUN_00192460 *a0, int a1, int a2);
void *FUN_001924c8(struct V__FUN_001926a8 *, int *, int *);
void FUN_00192620(void *, int, int);
void FUN_001926a8(float *a0, unsigned short a1, int a2);
void *FUN_00192980(void *a0);
void FUN_001929a8(struct Rec__FUN_001929a8 *a0);
void FUN_001929e0(void *a0);
void FUN_00192a10(void *);
int FUN_00192e50(void *);
struct N__FUN_00192f40 *FUN_00192f40(struct L__FUN_00192f40 *a0);
struct N__FUN_00193498 *FUN_00193498(void *a0, struct N__FUN_00193498 *a1, int a2);
void FUN_001936b8(struct O__FUN_001936b8 *a0, int a1);
int FUN_00193738(struct O__FUN_00193738 *a0);
void FUN_001937d8(struct O__FUN_001937d8 *a0);
void FUN_00193830(struct O__FUN_00193830 *a0);
void FUN_001938a0(struct O__FUN_001938a0 *a0);
int FUN_00193ab0(struct O__FUN_00193ab0 *a0);
void FUN_00193b38(void *);
void FUN_00193cc0(void);
void FUN_00193cf8(int);
void FUN_00193d90(int);
void FUN_00194358(void *, int, float);
void FUN_001947d8(void *a0, struct O__FUN_001947d8 *a1);
int FUN_00194848(void *, int, int, int, int);
int FUN_00194b60(void *, int, int, int, int);
void FUN_00194ed0(void *);
void FUN_001951a8(int);
void FUN_00195e38(void *, int);
void FUN_00195fe8(void *a0);
void FUN_00196008(void *a0);
int FUN_00196028(int a0, int a1, unsigned short a2, unsigned char a3);
int FUN_00196070(int a0, int a1, unsigned short a2, unsigned char a3);
void FUN_001960b8(void);
void FUN_001960e8(void);
struct E__FUN_00196140 *FUN_00196140(struct E__FUN_00196140 *a0);
void FUN_001961a0(struct O__FUN_001961a0 *a0);
struct E__FUN_001961b0 *FUN_001961b0(struct O__FUN_001961b0 *a0);
void FUN_00196580(void);
void FUN_001965a8(int, int);
void FUN_00196648(void);
void FUN_00196668(void);
struct O__FUN_00196698 *FUN_00196698(struct O__FUN_00196698 *a0, const char *a1, ...);
float FUN_001967e0(struct O__FUN_001967e0 *a0);
struct O__FUN_00196830 *FUN_00196830(struct O__FUN_00196830 *a0);
void FUN_00196850(struct O__FUN_00196850 *a0, int a1);
void FUN_00196880(struct O__FUN_00196880 *a0);
float FUN_001968b0(struct O__FUN_001968b0 *a0);
float FUN_00196908(struct O__FUN_00196908 *a0);
void FUN_00196958(int a0, int a1);
void FUN_001969a0(void);
void FUN_001969c0(void);
void *FUN_001969e0(void *, float, float, int);
int FUN_00196a78(int);
int FUN_00196c40(int a0, float a1, float a2);
void FUN_00196cc0(void);
void FUN_00196d00(void);
void FUN_00196d28(int a0, int a1);
void FUN_00196d80(void);
void FUN_00196da0(void);
void FUN_00196ee8(char *a0, int a1);
void FUN_00197358(void *, struct M__FUN_001c9380 *, float);
void FUN_00197400(struct O__FUN_00197400 *a0);
void FUN_001975d8(struct O__FUN_001975d8 *a0, float a1, float a2, int a3);
void FUN_00197608(void *, int, float *, float);
void FUN_001977e8(struct O__FUN_001977e8 *a0, int a1, int a2, int a3);
void FUN_00197800(struct O__FUN_00197800 *a0, struct S__FUN_00197800 *a1, float a2);
void FUN_00199f00(void *a0, int *a1);
void FUN_00199f38(int a0, int a1);
void FUN_00199f80(void);
void FUN_00199fa0(void);
void FUN_00199fc0(void);
void FUN_0019a018(void);
void FUN_0019a020(int a0);
void FUN_0019a028(int a0);
int FUN_0019a030(void);
int FUN_0019a038(void);
void FUN_0019a040(void);
void FUN_0019a078(void);
void FUN_0019a0a0(void);
void FUN_0019a0c8(void);
void FUN_0019a0f0(void);
void FUN_0019a118(void);
int FUN_0019a178(int a0, int a1);
void FUN_0019a1f8(int a0);
int FUN_0019a250(void);
int FUN_0019a258(void);
void FUN_0019a310(void);
void FUN_0019a340(void);
char *FUN_0019a3d0(void);
struct O__FUN_0019a3e0 *FUN_0019a3e0(struct O__FUN_0019a3e0 *a0);
char *FUN_0019a418(char *a0);
void FUN_0019a470(int);
void FUN_0019aac0(int);
void FUN_0019b298(void);
void FUN_0019b528(void);
void FUN_0019b718(void);
void FUN_0019b7d0(void);
void FUN_0019b7f0(int a0);
int FUN_0019b818(int a0);
void FUN_0019bdc0(void);
int FUN_0019be08(struct O__FUN_0019be08 *a0);
int FUN_0019be18(struct O__FUN_0019be18 *a0);
void FUN_0019bee0(int a0, int a1);
void FUN_0019bf28(void);
void FUN_0019bf48(void);
void FUN_0019bf68(int a0);
int FUN_0019bf70(float);
int FUN_0019c088(float);
int FUN_0019c1a0(int a0);
int FUN_0019c1c8(int a0);
float FUN_0019c1f0(float a0);
float FUN_0019c268(float a0);
int FUN_0019c2e0(float a0);
int FUN_0019c2f0(float a0);
int FUN_0019c300(int a0);
int FUN_0019c328(int a0);
void FUN_0019c650(int a0, int a1);
void FUN_0019c698(void);
void FUN_0019c6b8(void);
int FUN_0019c6d8(void);
char *FUN_0019c6e0(char *a0, char *a1);
void FUN_0019c760(char *a0, int a1);
struct O__FUN_0019cdf8 *FUN_0019cdf8(struct O__FUN_0019cdf8 *a0);
void FUN_0019ce30(struct Obj__FUN_0019ce30 *a0, int a1);
void *FUN_0019ce60(void *a0, int a1, int a2);
void FUN_0019ceb8(void *a0, int a1);
void FUN_0019cef8(void *a0, int a1);
int FUN_0019cf48(void *a0, int a1);
int FUN_0019cf88(void *a0, int a1);
int FUN_0019cfc8(void *a0);
struct O__FUN_0019d000 *FUN_0019d000(struct O__FUN_0019d000 *a0);
struct O__FUN_0019d028 *FUN_0019d028(struct O__FUN_0019d028 *a0, struct S__FUN_0019d028 *a1);
struct O__FUN_0019d070 *FUN_0019d070(struct O__FUN_0019d070 *a0, int a1, int a2);
void FUN_0019d090(struct O__FUN_0019d090 *a0, int a1);
void *FUN_0019d0c0(void *a0, void *a1);
void FUN_0019d108(char *, int);
void FUN_0019d150(char *a0);
int FUN_0019d240(int a0);
int FUN_0019d248(int a0);
void FUN_0019d250(char *a0, char *a1);
void FUN_0019d2b0(void);
int FUN_0019d620(struct E__FUN_0019d620 *a0);
void FUN_0019d6a0(void);
void FUN_0019d6b0(int a0);
void FUN_0019d6d8(void);
void FUN_0019d728(int a0, int a1);
void FUN_0019d788(void);
void FUN_0019d7a8(void);
char *FUN_0019d7c8(char *a0);
void FUN_0019d830(void *, int);
void FUN_0019d8b8(void);
int FUN_0019d8e0(void);
void FUN_0019d928(void *);
char *FUN_0019db60(Tbl__FUN_0019db60 *a0, char *a1);
unsigned FUN_0019dc38(Tbl__FUN_0019db60 *a0, char *a1, int a2);
int FUN_0019dca8(int a0, int a1, int a2);
char *FUN_0019dcf8(void);
void FUN_0019dd08(int a0, int a1);
void FUN_0019dd50(void);
void FUN_0019dd70(void);
struct O__FUN_0019dd90 *FUN_0019dd90(struct O__FUN_0019dd90 *a0, char *a1);
void FUN_0019ddb0(struct O__FUN_0019ddb0 *a0, int a1);
int FUN_0019dde0(struct O__FUN_0019dde0 *a0);
int FUN_0019deb0(struct O__FUN_0019deb0 *a0);
int FUN_0019dee8(struct O__FUN_0019dee8 *a0, int a1, int *a2);
int FUN_0019e000(struct O__FUN_0019e000 *a0);
int FUN_0019e0d0(struct O__FUN_0019e0d0 *a0);
void FUN_0019e1c8(int a0, int a1);
void FUN_0019e210(void);
void FUN_0019e230(void);
Obj__FUN_0019e3d8 *FUN_0019e3d8(Obj__FUN_0019e3d8 *a0, int a1, int a2, char *a3, char *a4, char *a5);
int FUN_0019e4a0(struct O__FUN_0019e4a0 *a0);
int FUN_0019e5a0(void);
int FUN_0019e5a8(void);
void FUN_0019f3d0(char *a0, int a1);
int FUN_0019f428(struct O__FUN_0019f710 *, int);
void FUN_0019f5d0(void *);
void FUN_0019f6b8(struct O__FUN_0019f6b8 *a0);
int FUN_0019f710(struct O__FUN_0019f710 *a0, int a1);
int FUN_0019f950(int a0);
void FUN_0019f968(int, int);
void FUN_001a02e0(void);
void FUN_001a0300(void);
void FUN_001a0538(struct O__FUN_001a0538 *a0);
void FUN_001a05a8(struct O__FUN_001a0538 *);
void FUN_001a0c08(int a0, int a1);
void FUN_001a0c50(void);
void FUN_001a0c70(void);
void FUN_001a0c90(int a0, int a1, int a2);
void FUN_001a0ea0(void);
char *FUN_001a0ec0(void);
void FUN_001a1278(void);
void FUN_001a12b0(int a0, int a1);
void FUN_001a13c0(int, char *, int, int, int);
void FUN_001a1590(int a0, int a1, int a2);
void FUN_001a15f8(int);
void FUN_001a1800(void);
void FUN_001a1828(void);
int FUN_001a1cb8(int);
void FUN_001a2528(float a0);
void FUN_001a2668(float a0);
void FUN_001a2820(void);
void FUN_001a2f00(int, float);
void FUN_001a30b0(int a0);
char *FUN_001a34c8(void);
void FUN_001a36b8(int);
void FUN_001a3f40(void);
int FUN_001a42e8(struct O__FUN_001a42e8 *a0);
unsigned int FUN_001a43a8(unsigned int a0);
void FUN_001a43d0(int a0);
void FUN_001a4640(int, struct V3__FUN_001a5a38 *, float);
void FUN_001a5210(void);
void FUN_001a5510(void);
void FUN_001a5540(void);
void FUN_001a5a10(int a0);
void FUN_001a5a30(int a0);
void FUN_001a5a38(int a0, int a1, struct V3__FUN_001a5a38 *a2, float a3);
void FUN_001a5a88(int a0, int a1, int a2, float a3);
char *FUN_001a5ad0(char *a0, char *a1, char *a2);
void FUN_001a5b18(void *a0, int a1);
void FUN_001a5b60(char *a0, int a1);
void FUN_001a5bd0(void *a0);
void FUN_001a5cd8(int, int);
void FUN_001a5dc0(void);
void FUN_001a5de0(void);
void FUN_001a5e10(int a0, int a1);
void FUN_001a5e58(void);
void FUN_001a5e78(void);
char *FUN_001a5e98(void);
void FUN_001a5ea8(void *a0, int a1);
void FUN_001a5ed0(int a0, int a1);
void FUN_001a5f20(void);
void FUN_001a5f40(void);
void FUN_001a5f60(void);
void FUN_001a5f88(void);
int FUN_001a5fb0(void);
void FUN_001a5ff8(int);
void FUN_001a6fc0(int, int);
void FUN_001a70e8(void);
void FUN_001a7108(void);
void FUN_001a7128(int a0);
void FUN_001a7130(int a0);
void FUN_001a72e0(int a0, int a1);
void FUN_001a7328(void);
void FUN_001a7348(void);
struct P__FUN_001a74c8 *FUN_001a74c8(struct P__FUN_001a74c8 *a0);
struct Out__FUN_001a74d8 *FUN_001a74d8(struct Out__FUN_001a74d8 *a0, int a1);
struct O__FUN_001a7560 *FUN_001a7560(struct O__FUN_001a7560 *a0, struct O__FUN_001a7560 *a1);
int FUN_001a7930(struct O__FUN_001a7930 *a0, int a1);
int FUN_001a8080(char *, char *, int, char *);
int FUN_001a8458(struct O__FUN_001a8458 *a0, unsigned int a1, char *a2);
int FUN_001a84e8(char *, char *);
int FUN_001a9220(char *a0, int a1);
int FUN_001a9de8(int);
void FUN_001aa220(char *a0);
void FUN_001aa240(char *a0);
void FUN_001aa260(struct O__FUN_001aa260 *a0);
void FUN_001aa2a0(void);
struct O__FUN_001aa2e0 *FUN_001aa2e0(struct O__FUN_001aa2e0 *a0);
void FUN_001aa2f8(struct Obj__FUN_001aa2f8 *a0, int a1);
void FUN_001aa328(int a0, int a1);
void FUN_001aa370(void);
void FUN_001aa390(void);
int FUN_001aa5a0(int);
int FUN_001aa628(int a0, int a1);
int FUN_001aa6d0(int *a0);
void FUN_001abe00(int, int);
void FUN_001abf10(int a0, int a1, int a2, unsigned char *a3);
void FUN_001acf48(void *);
void FUN_001ad5d8(int a0, int a1);
void FUN_001ad620(void);
void FUN_001ad640(void);
void FUN_001ad660(void);
void FUN_001ad668(void);
void FUN_001ae518(void);
void FUN_001ae7c8(int a0, int a1);
void FUN_001ae810(void);
void FUN_001ae830(void);
int FUN_001ae850(signed char *a0, int a1);
int FUN_001aea70(int);
void FUN_001aead8(int a0, int a1);
void FUN_001aeb20(void);
void FUN_001aeb40(void);
void FUN_001aed90(int);
void FUN_001b01c0(void);
void FUN_001b0578(int, int, int, int, int, int, int, int, int, char, char);
void FUN_001b3270(void);
void FUN_001b3338(int a0, int a1);
void FUN_001b3390(void);
void FUN_001b33e8(char *a0);
void FUN_001b3410(char *a0);
void FUN_001b3450(void);
void FUN_001b3470(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, char a9, char a10);
void FUN_001b34b0(int a0, int a1);
void FUN_001b3520(void);
int FUN_001b3530(void);
int FUN_001b3538(void);
void FUN_001b3560(struct O__FUN_001b3560 *a0);
void FUN_001b36c0(void);
void FUN_001b3708(void);
void FUN_001b39f8(void *a0);
struct O__FUN_001b3a70 *FUN_001b3a70(struct O__FUN_001b3a70 *a0, struct Vec__FUN_001b3a70 *a1, int a2);
void FUN_001b40b0(void *, int);
int FUN_001b42e8(struct O__FUN_001b42e8 *a0);
void FUN_001b4330(int a0, int a1);
void FUN_001b4378(void);
void FUN_001b4398(void);
int FUN_001b4ae0(struct O__FUN_001b4ae0 *a0, int a1, int a2);
int FUN_001b5600(void);
void FUN_001b6ee0(int);
void FUN_001b7d38(float a0);
void FUN_001b7d60(float, float, float, float);
void FUN_001b8720(void);
void FUN_001b8928(int a0);
void FUN_001b8988(int);
void FUN_001bb850(void);
void FUN_001bb878(int);
void FUN_001bbdd0(void);
void FUN_001bc0a0(void);
float FUN_001bd1c0(int, struct P__FUN_00158368 *);
void FUN_001bd9e0(int a0);
char *FUN_001bde48(char *a0);
struct O__FUN_001bde78 *FUN_001bde78(struct O__FUN_001bde78 *a0);
void FUN_001bdea8(s32 a0, s32 a1);
struct O__FUN_001bdef8 *FUN_001bdef8(struct O__FUN_001bdef8 *a0);
void FUN_001bdf10(int, int);
void FUN_001be328(void);
void FUN_001be348(void);
struct O__FUN_001be368 *FUN_001be368(struct O__FUN_001be368 *a0);
void FUN_001be448(struct O__FUN_001be368 *);
void FUN_001be728(char *a0);
short FUN_001be750(void *, int, int);
float FUN_001becc8(void *, int);
void FUN_001bf3a8(void *a0, short *a1, float *a2, int a3, int a4);
void FUN_001bf4e8(struct E__FUN_001bf748 *);
void FUN_001bf6d0(int a0);
void FUN_001bf708(int a0);
void FUN_001bf748(int a0);
void FUN_001bf8c0(int a0, int a1);
void FUN_001bf938(void);
void FUN_001bf958(void);
int FUN_001c01b0(int a0);
int FUN_001c0210(int a0);
void FUN_001c0278(int a0, int a1);
void FUN_001c02a8(int a0, char a1);
void FUN_001c02c8(int a0, unsigned char a1);
int FUN_001c0338(int, unsigned char);
void FUN_001c0380(int a0);
void FUN_001c03d8(int a0, int a1);
void FUN_001c0430(void);
void FUN_001c0450(void);
int FUN_001c0478(int a0);
int FUN_001c0498(int a0);
void FUN_001c04b8(int a0, int a1);
void FUN_001c5430(int *, int);
int FUN_001c72f8(struct O__FUN_001c72f8 *a0, void *a1);
int FUN_001c76f0(void *a0);
void FUN_001c8b68(struct O__FUN_001c8b68 *a0);
void FUN_001c8be8(float, char *);
void FUN_001c8d38(void);
void FUN_001c9380(struct O__FUN_001c9380 *a0);
void FUN_001c9ed0(char *, int, int, int);
void FUN_001ca228(int, float);
void FUN_001ca388(char *a0, int a1);
void FUN_001ca4e8(struct O__FUN_001ca4e8 *a0, int a1);
int FUN_001ca4f0(struct O__FUN_001ca4f0 *a0);
void FUN_001ca4f8(struct O__FUN_001ca4f8 *a0);
void FUN_001ca520(struct O__FUN_001ca520 *a0);
void FUN_001ca648(struct O__FUN_001ca648 *a0);
void FUN_001ca6b8(struct O__FUN_001ca6b8 *a0);
void FUN_001caf90(int, int);
void FUN_001cba28(int, float, float);
int FUN_001ccca8(int);
void FUN_001cccc8(int);
void FUN_001ccd58(int);
void FUN_001ccdc0(int a0);
void FUN_001cce40(void);
char FUN_001cce68(int a0);
void FUN_001cce80(int a0);
int FUN_001cd0c0(struct E__FUN_001cd0f0 *);
int FUN_001cd0f0(int a0);
void FUN_001cd1e0(int a0);
void FUN_001cd440(void);
void FUN_001cd4b0(int a0, int a1);
int FUN_001cd4d0(int a0);
void FUN_001cd518(int a0);
void FUN_001cd760(Obj__FUN_001cd760 *a0);
void FUN_001cd7e0(Obj__FUN_001cd7e0 *a0);
void FUN_001cda50(int, int);
void FUN_001cdb78(void);
void FUN_001cdb98(void);
int FUN_001cdf00(struct O__FUN_001cdf00 *a0);
void FUN_001d1760(int, int);
void FUN_001d1a08(void);
void FUN_001d1a28(void);
void FUN_001d1d10(Obj__FUN_001d1d10 *a0);
void FUN_001d2270(int *a0);
void FUN_001d22e8(int a0, int a1);
void FUN_001d2330(void);
void FUN_001d2350(void);
Obj__FUN_001d2370 *FUN_001d2370(Obj__FUN_001d2370 *a0);
void FUN_001d24c0(char **a0);
unsigned char FUN_001d2628(int);
void FUN_001d2718(struct O__FUN_001d2718 *a0, int a1);
int FUN_001d2720(struct O__FUN_001d2720 *a0);
int FUN_001d2728(Obj__FUN_001d2728 *a0);
void FUN_001d2bd0(struct Obj__FUN_001d2bd0 *a0, int a1);
void FUN_001d2c90(int a0, int a1);
void FUN_001d2cd8(void);
void FUN_001d2cf8(void);
void FUN_001d3128(struct O__FUN_001d3128 *a0);
void FUN_001d32c0(int a0, int a1);
void FUN_001d3308(void);
void FUN_001d3328(void);
struct O__FUN_001d3348 *FUN_001d3348(struct O__FUN_001d3348 *a0);
void FUN_001d3e18(int a0, int a1);
void FUN_001d3e60(void);
void FUN_001d3e80(void);
void FUN_001d5038(int a0, int a1);
void FUN_001d5080(void);
void FUN_001d50a0(void);
void FUN_001d5328(int a0, int a1);
void FUN_001d5370(void);
void FUN_001d5390(void);
void FUN_001d54b0(Obj__FUN_001d54b0 *a0);
void FUN_001d5530(int a0, int a1);
void FUN_001d5578(void);
void FUN_001d5598(void);
void FUN_001d5838(int a0, int a1);
void FUN_001d5880(void);
void FUN_001d58a0(void);
void FUN_001d6578(struct O__FUN_001d6578 *a0);
void FUN_001d65b8(int a0, int a1);
void FUN_001d6600(void);
void FUN_001d6620(void);
Obj__FUN_001d6640 *FUN_001d6640(Obj__FUN_001d6640 *a0);
void FUN_001d6b00(struct O__FUN_001d6b00 *a0);
void FUN_001d8760(int a0, int a1);
void FUN_001d87a8(void);
void FUN_001d87c8(void);
void FUN_001d87e8(struct O__FUN_001d87e8 *a0, float *a1);
s32 FUN_001d8800(s32);
void FUN_001d8b28(int *a0);
void FUN_001d9220(void);
void FUN_001d9228(int a0, int a1);
void FUN_001d9270(void);
void FUN_001d9290(void);
void FUN_001d95e0(Obj__FUN_001d95e0 *a0);
void FUN_001d9970(int a0, int a1);
void FUN_001d99b8(void);
void FUN_001d99d8(void);
struct O__FUN_001d99f8 *FUN_001d99f8(struct O__FUN_001d99f8 *a0);
void FUN_001da0d0(int a0, int a1);
void FUN_001da118(void);
void FUN_001da138(void);
void FUN_001da160(struct O__FUN_001da160 *a0);
void FUN_001dc5b0(int a0, int a1);
void FUN_001dc5f8(void);
void FUN_001dc618(void);
void FUN_001dc640(struct O__FUN_001dc640 *a0);
void FUN_001dda48(int a0, int a1);
void FUN_001dda90(void);
void FUN_001ddab0(void);
void FUN_001ddad0(int *a0);
void FUN_001ddb58(struct O__FUN_001ddb58 *a0, int a1);
void FUN_001ddba0(int a0, int a1);
void FUN_001ddbe8(void);
void FUN_001ddc08(void);
void FUN_001defb8(Inner__FUN_001defb8 **a0);
void FUN_001df000(int a0, int a1);
void FUN_001df048(void);
void FUN_001df068(void);
void FUN_001df2f0(char *, int);
void FUN_001df698(char *a0, int a1, int a2);
void FUN_001df700(struct O__FUN_001df700 *a0);
int FUN_001e0228(struct O__FUN_001e0228 *a0, int a1);
int FUN_001e12e8(struct O__FUN_001e12e8 *a0);
void FUN_001e1318(char *a0);
void FUN_001e1338(char *a0);
int FUN_001e1390(struct O__FUN_001e1390 *a0);
void FUN_001e3418(int a0, int a1);
int FUN_001e3638(struct O__FUN_001e3638 *a0);
void FUN_001e3648(struct O__FUN_001e3648 *a0);
void FUN_001e3670(char *a0, int a1);
void FUN_001e3790(void);
void FUN_001e41c8(int a0, int a1);
void FUN_001e4210(void);
void FUN_001e4230(void);
void FUN_001e45b0(O__FUN_001e45b0 *a0);
void FUN_001e4628(O__FUN_001e4628 *a0);
void FUN_001e4880(int a0, int a1);
void FUN_001e48c8(void);
void FUN_001e48e8(void);
void FUN_001e4908(int a0, int a1);
void FUN_001e4950(void);
void FUN_001e4970(void);
void FUN_001e4990(int a0, int a1);
void FUN_001e49d8(void);
void FUN_001e49f8(void);
void FUN_001e4a18(int a0, int a1);
void FUN_001e4a60(void);
void FUN_001e4a80(void);
void FUN_001e4aa0(int a0, int a1);
void FUN_001e4ae8(void);
void FUN_001e4b08(void);
void FUN_001e4b28(void *a0);
void FUN_001e4b60(struct O__FUN_001e4b60 *a0);
void FUN_001e4c48(int a0, int a1);
void FUN_001e4c90(void);
void FUN_001e4cb0(void);
void FUN_001e4cd0(int a0, int a1);
void FUN_001e4d18(void);
void FUN_001e4d38(void);
void FUN_001e5cc8(s32 *a0, s32 a1);
void FUN_001e5d70(int a0, int a1);
void FUN_001e5db8(void);
void FUN_001e5dd8(void);
struct O__FUN_001e5df8 *FUN_001e5df8(struct O__FUN_001e5df8 *a0);
void FUN_001e5e20(struct O__FUN_001e5e20 *a0, int a1);
int FUN_001e5e50(void *, void *);
void FUN_001e60c0(int a0, int a1);
void FUN_001e6108(void);
void FUN_001e6128(void);
void FUN_001e6408(char *a0, int a1);
void FUN_001e6860(Obj__FUN_001e6860 *a0, int a1);
int FUN_001e68d8(Obj__FUN_001e68d8 *a0, unsigned char a1);
void FUN_001e6930(struct O__FUN_001e6930 *a0, int a1);
int FUN_001e6c68(struct O__FUN_001e6c68 *a0);
void FUN_001e72b0(char *a0, int a1);
int FUN_001e97f0(char *a0);
void FUN_001e9ed0(void);
void FUN_001ec868(void *a0, struct B__FUN_001ec868 *a1);
float FUN_001ec8a8(struct O__FUN_001ec8a8 *a0);
void FUN_001ec8c8(struct O__FUN_001ec8c8 *a0, float a1);
void FUN_001ec8d0(struct O__FUN_001ec8d0 *a0, float a1);
void FUN_001ecb90(char *a0, int a1);
void FUN_001ed798(char *a0, int a1);
void FUN_001ee850(char *a0);
void FUN_001f0500(char *a0, int a1);
Obj__FUN_001f2970 *FUN_001f2970(Obj__FUN_001f2970 *a0, float a1, float a2);
void FUN_001f29e8(char *a0, int a1);
Obj__FUN_001f32a0 *FUN_001f32a0(Obj__FUN_001f32a0 *a0, float a1, float a2);
void FUN_001f3320(char *a0, int a1);
void FUN_001f3b70(char *a0, int a1);
void FUN_001f3d88(int, int);
void FUN_001f4898(void);
void FUN_001f48b8(void);
int FUN_001f48d8(void);
int FUN_001f4d80(char *a0, int a1, int a2, int a3, int a4);
void FUN_001f5e78(struct O__FUN_001f5e78 *a0, int a1);
int FUN_001f5ea8(int a0, unsigned char a1);
s32 FUN_001f5ef0(void *, s32, s32 *, s32);
void FUN_001f60e8(char *a0, int a1);
int FUN_001f6260(Obj__FUN_001f6260 *a0, float a1);
int FUN_001f62b0(Obj__FUN_001f62b0 *a0, unsigned int a1);
void FUN_001f6300(struct O__FUN_001f6300 *a0, int a1);
void FUN_001f6540(char *a0, int a1);
void FUN_001f6968(void);
void FUN_001f7550(char *a0, int a1);
void FUN_001f7d58(void *);
void FUN_001f7ed0(void *a0);
float FUN_001f8138(int a0, int a1);
s16 FUN_001f8188(void *a0, s32 a1);
s32 FUN_001f8510(void *);
void FUN_001f8cb0(int, int);
void FUN_001f8f28(void);
void FUN_001f8f48(void);
Obj__FUN_001fad90 *FUN_001fad90(Obj__FUN_001fad90 *a0);
void FUN_001faf28(int, int);
void FUN_001fb228(void);
void FUN_001fb248(void);
Obj__FUN_001fce68 *FUN_001fce68(Obj__FUN_001fce68 *a0);
void FUN_001fd280(int, int);
void FUN_001fd3f8(void);
void FUN_001fd418(void);
void FUN_001fdb10(char *a0, int a1);
Obj__FUN_001ff680 *FUN_001ff680(Obj__FUN_001ff680 *a0);
void FUN_001ff810(int, int);
void FUN_001ffa40(void);
void FUN_001ffa60(void);
Obj__FUN_001ffa80 *FUN_001ffa80(Obj__FUN_001ffa80 *a0);
void *FUN_001ffaf0(int a0, int a1, int a2, int a3, short a4);
void *FUN_001ffb68(void *, int, int, int, int, int);
void FUN_002028f8(s32 a0, s32 a1);
void FUN_00202c28(int, int);
void FUN_00203010(void);
void FUN_00203030(void);
void FUN_00203138(char *a0, int a1);
void FUN_00203268(char *a0);
Obj__FUN_00203340 *FUN_00203340(Obj__FUN_00203340 *a0);
int FUN_00203438(int a0, int a1);
void FUN_002034a0(int a0, int a1);
void FUN_002034e8(void);
void FUN_00203508(void);
Obj__FUN_00203528 *FUN_00203528(Obj__FUN_00203528 *a0);
void *FUN_00203598(int a0, int a1, int a2, int a3, short a4);
void *FUN_00203610(void *, int, int, int, int, int);
void FUN_00203860(Obj__FUN_00203860 *a0, V3__FUN_00203860 *a1);
void FUN_00204a58(int, int);
void FUN_00204bc0(void);
void FUN_00204be0(void);
void FUN_002055c8(int a0, int a1);
void FUN_00205610(void);
void FUN_00205630(void);
void FUN_00205cd8(char *a0);
void FUN_002063c0(struct O__FUN_002063c0 *a0, int a1);
int FUN_00207d00(void);
void FUN_00208c58(int, int);
void FUN_00208d58(void);
void FUN_00208d78(void);
void FUN_00209a78(int, int);
void FUN_00209d08(void);
void FUN_00209d28(void);
void FUN_0020c650(int, int);
void FUN_0020c750(void);
void FUN_0020c770(void);
void FUN_0020d930(int a0, int a1);
void FUN_0020d978(void);
void FUN_0020d998(void);
void FUN_0020e618(int a0, int a1);
void FUN_0020e670(void);
void FUN_0020e690(void);
float FUN_00211048(void *a0, int a1);
void FUN_00211070(int, int);
void FUN_002112d8(void);
void FUN_002112f8(void);
void FUN_002128a0(int a0, int a1);
void FUN_002128e8(void);
void FUN_00212908(void);
int FUN_00212a80(void);
void FUN_00214de0(int, int);
void FUN_00214e40(void);
void FUN_00214e60(void);
void FUN_00216e90(int a0, int a1);
void FUN_00216ee8(void);
void FUN_00216f08(void);
void FUN_00217308(char *a0, int a1);
void FUN_00217a78(int a0, int a1);
void FUN_00217ac0(void);
void FUN_00217ae0(void);
int FUN_00219960(void);
int FUN_0021a938(void);
void FUN_0021a948(int, int);
void FUN_0021aa60(void);
void FUN_0021aa80(void);
void FUN_0021aca0(char *a0, int a1);
void FUN_0021ba10(int, int);
void FUN_0021bb68(void);
void FUN_0021bb88(void);
void FUN_0021bd98(char *a0, int a1);
void FUN_0021c278(int, int);
void FUN_0021c480(void);
void FUN_0021c4a0(void);
int FUN_0021c5a0(struct O__FUN_0021c5a0 *a0);
void FUN_0021d1d8(int a0, int a1);
void FUN_0021d220(void);
void FUN_0021d240(void);
void FUN_0021d870(int a0, int a1);
void FUN_0021d8b8(void);
void FUN_0021d8d8(void);
void FUN_0021db18(char *a0, int a1);
void FUN_0021e308(int a0, int a1);
void FUN_0021e350(void);
void FUN_0021e370(void);
void FUN_0021e5f8(char *a0, int a1);
void FUN_0021e6b8(int a0, int a1);
void FUN_0021e700(void);
void FUN_0021e720(void);
void FUN_00221298(int, int);
void FUN_00221498(void);
void FUN_002214b8(void);
void FUN_00221b30(int, int);
void FUN_00221bd0(void);
void FUN_00221bf0(void);
void FUN_00223588(int, int);
void FUN_002237b0(void);
void FUN_002237d0(void);
void FUN_002248f0(void);
void FUN_002248f8(int, int);
void FUN_00224bb8(void);
void FUN_00224bd8(void);
void FUN_002261f8(int, int);
void FUN_00226368(void);
void FUN_00226388(void);
void FUN_00226658(char *a0, int a1);
void FUN_00226718(int a0, int a1);
void FUN_00226760(void);
void FUN_00226780(void);
void *FUN_00226808(int a0, int a1, int a2, int a3, short a4);
void *FUN_00226880(void *, int, int, int, int, int);
void FUN_002270e8(int, int);
void FUN_00227188(void);
void FUN_002271a8(void);
void FUN_002286d8(int, int);
void FUN_00228788(void);
void FUN_002287a8(void);
void FUN_00228998(void *a0);
void FUN_00228c68(int a0, int a1);
void FUN_00228cb0(void);
void FUN_00228cd0(void);
void *FUN_00228d58(int a0, int a1, int a2, int a3, short a4);
void *FUN_00228dd0(void *, int, int, int, int, int);
void FUN_00228ec8(char *a0, int a1);
void FUN_00229c10(int, int);
void FUN_00229ca8(void);
void FUN_00229cc8(void);
void FUN_0022a340(int a0, int a1);
void FUN_0022a398(void);
void FUN_0022a3b8(void);
void FUN_0022cc00(int, int);
void FUN_0022ce28(void);
void FUN_0022ce48(void);
void FUN_0022db48(void);
void FUN_0022de20(void);
void FUN_0022ef88(void *a0);
void FUN_0022f378(int, int);
void FUN_0022f480(void);
void FUN_0022f4a0(void);
void FUN_0022f570(char *a0, int a1);
s32 FUN_0022fa90(void);
void FUN_0022fb70(int, int);
void FUN_0022fbd0(void);
void FUN_0022fbf0(void);
void FUN_0022fdc0(char *a0, int a1);
void FUN_00230000(int a0, int a1);
void FUN_00230048(void);
void FUN_00230068(void);
void FUN_00232f10(int, int);
void FUN_00233060(void);
void FUN_00233080(void);
void FUN_002341b8(int, int);
void FUN_002342c8(void);
void FUN_002342e8(void);
void FUN_00234428(char *a0, int a1);
void FUN_00234a98(int a0, int a1);
void FUN_00234ae0(void);
void FUN_00234b00(void);
void FUN_00234e78(struct O__FUN_00234e78 *a0);
void FUN_00235858(int a0, int a1);
void FUN_002358a0(void);
void FUN_002358c0(void);
void FUN_00235c40(struct O__FUN_00235c40 *a0);
void FUN_00236678(int a0, int a1);
void FUN_002366c0(void);
void FUN_002366e0(void);
void FUN_002369f8(struct O__FUN_002369f8 *a0);
void FUN_002374d8(int a0, int a1);
void FUN_00237520(void);
void FUN_00237540(void);
void FUN_002383e8(void *a0);
void FUN_002388d0(struct O__FUN_002388d0 *a0);
void FUN_002389b8(int a0, int a1);
void FUN_00238a00(void);
void FUN_00238a20(void);
void FUN_00238da8(struct O__FUN_00238da8 *a0);
void FUN_00239890(int a0, int a1);
void FUN_002398d8(void);
void FUN_002398f8(void);
void FUN_00239b10(char *a0, int a1);
s32 FUN_0023a7c0(void *);
void FUN_0023ae10(void *a0);
void FUN_0023aeb0(int, int);
void FUN_0023b0c8(void);
void FUN_0023b0e8(void);
void FUN_0023c3f8(int, int);
void FUN_0023c510(void);
void FUN_0023c530(void);
void FUN_0023d118(struct O__FUN_0023d118 *a0);
void FUN_0023d140(int, int);
void FUN_0023d1e0(void);
void FUN_0023d200(void);
void FUN_0023d450(char *a0, int a1);
void FUN_0023db68(struct O__FUN_0023db68 *a0);
void FUN_0023dbc0(int, int);
void FUN_0023dc60(void);
void FUN_0023dc80(void);
void FUN_0023ed70(int, int);
void FUN_0023ee08(void);
void FUN_0023ee28(void);
int FUN_0023ef30(void *a0, struct O__FUN_0023ef30 *a1);
void FUN_0023f040(char *a0, int a1);
void FUN_0023f410(int, int);
void FUN_0023f4a8(void);
void FUN_0023f4c8(void);
void FUN_0023fa88(char *a0, int a1);
void FUN_00240420(int, int);
void FUN_00240520(void);
void FUN_00240540(void);
void FUN_00241390(int, int);
void FUN_00241498(void);
void FUN_002414b8(void);
void FUN_00242960(int a0, int a1);
void FUN_002429a8(void);
void FUN_002429c8(void);
void FUN_002434d8(int a0, int a1);
void FUN_00243520(void);
void FUN_00243540(void);
void FUN_00244038(int a0, int a1);
void FUN_00244080(void);
void FUN_002440a0(void);
void FUN_00244d20(int a0, int a1);
void FUN_00244d68(void);
void FUN_00244d88(void);
void FUN_00245bb8(int a0, int a1);
void FUN_00245c00(void);
void FUN_00245c20(void);
void FUN_00245fd8(char *a0, int a1);
void FUN_002467b8(int a0, int a1);
void FUN_00246800(void);
void FUN_00246820(void);
void FUN_002474d0(int, int);
void FUN_002475d8(void);
void FUN_002475f8(void);
void FUN_00247dc8(char *a0, int a1);
float FUN_00249f08(void *a0, int a1);
void FUN_00249f30(int, int);
void FUN_0024a198(void);
void FUN_0024a1b8(void);
void FUN_0024c038(int, int);
void FUN_0024c1b0(void);
void FUN_0024c1d0(void);
void FUN_0024c8e0(char *a0, int a1);
void FUN_0024e568(int, int);
void FUN_0024e7b0(void);
void FUN_0024e7d0(void);
void *FUN_0024e860(int a0, int a1, int a2, int a3, short a4);
void *FUN_0024e8d8(void *, int, int, int, int, int);
void FUN_00251638(s32 a0, s32 a1);
void FUN_00251968(int, int);
void FUN_00251d50(void);
void FUN_00251d70(void);
void *FUN_00251e00(int a0, int a1, int a2, int a3, short a4);
void *FUN_00251e78(void *, int, int, int, int, int);
void FUN_00252090(Obj__FUN_00252090 *a0, V3__FUN_00252090 *a1);
void FUN_00253288(int, int);
void FUN_002533f0(void);
void FUN_00253410(void);
void FUN_002537b8(void *a0);
void FUN_002537d8(struct O__FUN_002537d8 *a0);
void FUN_002539c0(struct O__FUN_002539c0 *a0, int a1);
void FUN_00253d18(int a0, int a1);
void FUN_00253d60(void);
void FUN_00253d80(void);
char *FUN_00253da0(char *a0);
char *FUN_00253db8(char *a0);
void FUN_002586b8(void *, int, int);
void FUN_00258bf8(void);
void FUN_00258c58(void *a0);
void FUN_0025a200(H__FUN_0025a200 **a0, char *a1);
int FUN_0025a298(struct Q__FUN_0025a298 **a0);
void FUN_0025a2b8(int a0, int a1);
void FUN_0025a318(void);
void FUN_0025a338(void);
int FUN_0025a358(int a0);
int FUN_00260090(void *a0, struct A__FUN_00260090 *a1);
int FUN_00260640(void *a0, struct A__FUN_00260640 *a1);
int FUN_00263768(void *a0, struct A__FUN_00263768 *a1);
int FUN_00263820(void *a0, struct A__FUN_00263820 *a1);
int FUN_002638c0(void *a0, struct A__FUN_002638c0 *a1);
void FUN_00263e28(int, int);
void FUN_00264a60(void);
void FUN_00264a80(void);
void FUN_00264bd0(char *a0, int a1);
void FUN_00265f50(int a0, int a1);
void FUN_00265f98(void);
void FUN_00265fb8(void);
void FUN_00266028(struct Obj__FUN_00266028 *a0, int a1);
int FUN_002660c8(const FUN_002660c8_obj__FUN_002660c8 *a0);
struct V__FUN_00266148 *FUN_00266148(struct V__FUN_00266148 *a0, struct O__FUN_00266148 *a1);
void FUN_002661d0(struct Obj__FUN_002661d0 *a0, int a1);
void FUN_00266480(void);
void FUN_00266488(void);
void FUN_00266930(void);
int FUN_00266a60(struct O__FUN_00266a60 *a0);
void FUN_00267480(char *a0);
void FUN_002674a0(char *a0);
void FUN_00267688(char *a0);
void FUN_002682c8(char *a0);
void FUN_002684d8(s32 a0);
void FUN_00268b28(char *a0);
void FUN_00268f18(int a0, int a1);
void FUN_00268f60(void);
void FUN_00268f80(void);
struct O__FUN_00268fa8 *FUN_00268fa8(struct O__FUN_00268fa8 *a0);
struct O__FUN_00268fc0 *FUN_00268fc0(struct O__FUN_00268fc0 *a0);
void FUN_0026a2d8(int, int);
void FUN_0026a440(void);
void FUN_0026a460(void);
void FUN_0026a600(void *a0);
void FUN_0026a800(int a0, int a1);
void FUN_0026a848(void);
void FUN_0026a868(void);
void FUN_0026b8d0(int, int);
void FUN_0026bb20(void);
void FUN_0026bb40(void);
void FUN_0026cd58(void);
void FUN_0026cff8(void);
void FUN_0026d478(void *a0);
void FUN_0026e818(void *);
void FUN_0026ebf0(void *);
void FUN_0026f888(int a0, int a1);
void FUN_0026f8d0(void);
void FUN_0026f8f0(void);
void FUN_00271660(struct O__FUN_00271660 *a0);
void FUN_00272550(int a0, int a1);
void FUN_00272598(void);
void FUN_002725b8(void);
void FUN_00273958(int a0, int a1);
void FUN_002739a0(void);
void FUN_002739c0(void);
void FUN_00273a30(struct Obj__FUN_00273a30 *a0, int a1);
void FUN_00273a60(void *a0);
void FUN_00274768(char *);
struct O__FUN_00275660 *FUN_00275660(struct O__FUN_00275660 *a0);
int FUN_00276a90(struct O__FUN_00276a90 *a0);
int FUN_00276e08(void);
int FUN_00277ba8(void);
int FUN_00277e00(void);
void FUN_00278030(void);
void FUN_002781a0(int, int);
void FUN_002782a0(void);
void FUN_002782c0(void);
struct O__FUN_00278300 *FUN_00278300(struct O__FUN_00278300 *a0);
void FUN_00278338(struct Obj__FUN_00278338 *a0, int a1);
struct O__FUN_002783b0 *FUN_002783b0(struct O__FUN_002783b0 *a0);
void FUN_002783e8(struct Obj__FUN_002783e8 *a0, int a1);
struct Obj__FUN_002784a0 *FUN_002784a0(struct Obj__FUN_002784a0 *a0);
void FUN_002784d8(struct Obj__FUN_002784d8 *a0, int a1);
struct Obj__FUN_00278558 *FUN_00278558(struct Obj__FUN_00278558 *a0);
void FUN_00278590(struct Obj__FUN_00278590 *a0, int a1);
struct Obj__FUN_00278620 *FUN_00278620(struct Obj__FUN_00278620 *a0);
void FUN_00278658(struct Obj__FUN_00278658 *a0, int a1);
struct Obj__FUN_00278700 *FUN_00278700(struct Obj__FUN_00278700 *a0);
void FUN_00278738(struct Obj__FUN_00278738 *a0, int a1);
struct Obj__FUN_00278848 *FUN_00278848(struct Obj__FUN_00278848 *a0);
void FUN_00278880(struct Obj__FUN_00278880 *a0, int a1);
struct Obj__FUN_00278948 *FUN_00278948(struct Obj__FUN_00278948 *a0);
void FUN_00278980(struct Obj__FUN_00278980 *a0, int a1);
struct Obj__FUN_00278a38 *FUN_00278a38(struct Obj__FUN_00278a38 *a0);
void FUN_00278a70(struct Obj__FUN_00278a70 *a0, int a1);
struct Obj__FUN_00278b00 *FUN_00278b00(struct Obj__FUN_00278b00 *a0);
void FUN_00278b38(struct Obj__FUN_00278b38 *a0, int a1);
struct Obj__FUN_00278c08 *FUN_00278c08(struct Obj__FUN_00278c08 *a0);
void FUN_00278c40(struct Obj__FUN_00278c40 *a0, int a1);
struct Obj__FUN_00278cc8 *FUN_00278cc8(struct Obj__FUN_00278cc8 *a0);
void FUN_00278d00(struct Obj__FUN_00278d00 *a0, int a1);
struct Obj__FUN_00278dd8 *FUN_00278dd8(struct Obj__FUN_00278dd8 *a0);
void FUN_00278e10(struct Obj__FUN_00278e10 *a0, int a1);
struct Obj__FUN_00278ed0 *FUN_00278ed0(struct Obj__FUN_00278ed0 *a0);
void FUN_00278f08(struct Obj__FUN_00278f08 *a0, int a1);
struct Obj__FUN_00278fa0 *FUN_00278fa0(struct Obj__FUN_00278fa0 *a0);
void FUN_00278fd8(char *, int);
char *FUN_00279030(void);
char *FUN_00279040(void);
char *FUN_00279050(void);
char *FUN_00279060(void);
char *FUN_00279070(void);
char *FUN_00279080(void);
char *FUN_00279090(void);
char *FUN_002790a0(void);
void FUN_002790b0(int, int);
void FUN_00279300(void);
void FUN_00279320(void);
void FUN_0027a0a8(int, int);
void FUN_0027a148(void);
void FUN_0027a168(void);
void FUN_0027a2a8(void *a0);
void FUN_0027a3b0(int a0, int a1);
void FUN_0027a3f8(void);
void FUN_0027a418(void);
void FUN_0027b180(int, int);
void FUN_0027b2e0(void);
void FUN_0027b300(void);
void FUN_0027d468(struct Obj__FUN_0027d468 *a0, float a1);
void FUN_0027ddb0(int a0, int a1);
void FUN_0027ddf8(void);
void FUN_0027de18(void);
struct Obj__FUN_0027e140 *FUN_0027e140(struct Obj__FUN_0027e140 *a0);
void FUN_0027e190(struct Obj__FUN_0027e190 *a0, int a1, int a2, int a3, int a4);
struct Obj__FUN_0027e1d0 *FUN_0027e1d0(struct Obj__FUN_0027e1d0 *a0);
void FUN_0027e8e8(struct Obj__FUN_0027e8e8 *a0, int a1, int a2, int a3, int a4);
struct Obj__FUN_0027f120 *FUN_0027f120(struct Obj__FUN_0027f120 *a0);
void FUN_0027f860(struct Obj__FUN_0027f860 *a0, int a1, int a2, int a3, int a4);
void FUN_00280e68(struct Obj__FUN_00280e68 *a0, int a1, int a2, int a3, int a4);
struct Obj__FUN_00280f38 *FUN_00280f38(struct Obj__FUN_00280f38 *a0);
struct Obj__FUN_00281a70 *FUN_00281a70(struct Obj__FUN_00281a70 *a0);
void FUN_00281e58(struct Obj__FUN_00281e58 *a0, int a1, int a2, int a3, int a4);
void FUN_00282ff0(struct Obj__FUN_00282ff0 *a0, int a1, int a2, int a3, int a4);
struct Obj__FUN_00283030 *FUN_00283030(struct Obj__FUN_00283030 *a0);
void FUN_002836a0(struct Obj__FUN_002836a0 *a0, int a1, int a2, int a3, int a4);
struct Obj__FUN_002836e0 *FUN_002836e0(struct Obj__FUN_002836e0 *a0);
void FUN_00283ee0(struct Obj__FUN_00283ee0 *a0, int a1, int a2, int a3, int a4);
void FUN_00285900(struct Obj__FUN_00285900 *a0, int a1, int a2, int a3, int a4);
struct Obj__FUN_00285940 *FUN_00285940(struct Obj__FUN_00285940 *a0);
void FUN_00285be8(struct Obj__FUN_00285be8 *a0, int a1, int a2, int a3, int a4);
void FUN_00286070(int a0, int a1, int a2);
struct Obj__FUN_00287588 *FUN_00287588(struct Obj__FUN_00287588 *a0);
struct Obj__FUN_002885e0 *FUN_002885e0(struct Obj__FUN_002885e0 *a0);
void FUN_00288b78(struct Obj__FUN_00288b78 *a0, int a1, int a2, int a3, int a4);
struct Obj__FUN_00288bb8 *FUN_00288bb8(struct Obj__FUN_00288bb8 *a0);
void FUN_00289150(struct Obj__FUN_00289150 *a0, int a1, int a2, int a3, int a4);
struct Obj__FUN_00289190 *FUN_00289190(struct Obj__FUN_00289190 *a0);
struct Obj__FUN_002894b0 *FUN_002894b0(struct Obj__FUN_002894b0 *a0);
void FUN_0028a0e0(struct Obj__FUN_0028a0e0 *a0, int a1, int a2, int a3, int a4);
struct Obj__FUN_0028a120 *FUN_0028a120(struct Obj__FUN_0028a120 *a0);
void FUN_0028a8e0(struct Obj__FUN_0028a8e0 *a0, int a1, int a2, int a3, int a4);
struct Obj__FUN_0028a920 *FUN_0028a920(struct Obj__FUN_0028a920 *a0);
void FUN_0028b140(struct Obj__FUN_0028b140 *a0, int a1, int a2, int a3, int a4);
void FUN_0028d5d8(struct Obj__FUN_0028d5d8 *a0, int a1, int a2, int a3, int a4);
void FUN_00292548(struct Obj__FUN_00292548 *a0, int a1, int a2, int a3, int a4);
void FUN_00294640(struct Obj__FUN_00294640 *a0, int a1, int a2, int a3, int a4);
struct Obj__FUN_00294680 *FUN_00294680(struct Obj__FUN_00294680 *a0);
int FUN_002946b8(void *);
void *FUN_00294700(void);
int FUN_002947c8(int, int, int);
void *FUN_002960e8(void *);
void *FUN_00296300(void);
int FUN_00296c18(struct Obj__FUN_00296c18 *a0);
void FUN_00296c28(struct Obj__FUN_00296c28 *a0);
int FUN_00296c68(void);
void FUN_00299808(int, int);
void FUN_0029bf20(void);
void FUN_0029bf40(void);
short FUN_0029d0b0(struct Obj__FUN_0029d0b0 *a0);
unsigned char FUN_0029d100(struct Obj__FUN_0029d100 *a0);
void FUN_0029eac8(struct Obj__FUN_0029eac8 *a0, int a1);
void FUN_002a01e0(int, int);
void FUN_002a0300(void);
void FUN_002a0320(void);
int FUN_002a0c28(void *);
void FUN_002a0d08(int, int);
void FUN_002a0d88(int, int);
void FUN_002a0ee8(int);
void FUN_002a0f28(int);
float FUN_002a0f68(int);
void FUN_002a1008(int);
void FUN_002a1050(int, char);
float FUN_002a10e0(int);
void FUN_002a1170(float, int);
int FUN_002a1228(int);
void FUN_002a1270(int, int);
float FUN_002a12d8(int);
void FUN_002a1328(float, int);
void FUN_002a1460(void);
int FUN_002a16d8(void *a0, struct Arg__FUN_002a16d8 *a1);
int FUN_002a1710(void *a0, struct Arg__FUN_002a1710 *a1);
int FUN_002a1738(void *a0, struct Arg__FUN_002a1738 *a1);
int FUN_002a1760(void *a0, struct Arg__FUN_002a1760 *a1);
void FUN_002a1780(void *a0, struct Arg__FUN_002a1780 *a1);
void FUN_002a17a0(void *a0, struct Arg__FUN_002a17a0 *a1);
void FUN_002a17c0(void *a0, struct Arg__FUN_002a17c0 *a1);
int FUN_002a17e0(void *a0, struct Arg__FUN_002a17e0 *a1);
void FUN_002a1808(void *a0, struct Arg__FUN_002a1808 *a1);
int FUN_002a1828(void *a0, struct Arg__FUN_002a1828 *a1);
int FUN_002a1850(void *a0, struct Arg__FUN_002a1850 *a1);
int FUN_002a1880(void *a0, struct Arg__FUN_002a1880 *a1);
int FUN_002a18b8(void *a0, struct Arg__FUN_002a18b8 *a1);
int FUN_002a18d8(void *a0, struct Arg__FUN_002a18d8 *a1);
int FUN_002a1900(void *a0, struct Arg__FUN_002a1900 *a1);
int FUN_002a1928(void *a0, struct Arg__FUN_002a1928 *a1);
void FUN_002a1950(int, int);
void FUN_002a1b98(void);
void FUN_002a1bb8(void);
int FUN_002a3040(int a0, int a1);
int FUN_002a3878(void *a0, int a1);
void FUN_002a4158(void);
int FUN_002a4588(char *a0, int a1);
void FUN_002a4608(struct Obj__FUN_002a4608 *a0);
int FUN_002a4648(struct Object__FUN_002a4648 *a0);
s32 FUN_002a4970(void *a0);
void FUN_002a6cd8(struct O__FUN_002a6cd8 *a0, int a1);
void FUN_002a7248(struct O__FUN_002a7248 *a0, int a1);
int FUN_002a7da8(void *a0, int *a1);
void FUN_002a7de8(struct O__FUN_002a7de8 *a0);
void FUN_002a8330(void *, int);
int FUN_002a8d98(void *a0, int a1);
s32 FUN_002abc20(s32 a0, s32 a1);
void FUN_002abfb0(void);
void FUN_002ac660(void);
void FUN_002ac948(void);
void FUN_002ac968(void);
void FUN_002ac988(void);
void FUN_002ad268(struct A__FUN_002ad268 *a0, struct B__FUN_002ad268 *a1);
void FUN_002b22a8(void);
void FUN_002b3108(void);
void FUN_002b39c0(void *a0);
void FUN_002b4330(struct O__FUN_002b4330 *a0);
void FUN_002b4518(void);
void FUN_002b5580(char *a0);
void FUN_002b55a0(int, int);
void FUN_002b6360(void);
void FUN_002b6380(void);
void FUN_002b6420(struct Obj__FUN_002b6420 *a0, int a1);
void FUN_002b64b8(void *a0);
void FUN_002b6a98(struct O__FUN_002b6a98 *a0);
void FUN_002b6c10(struct Obj__FUN_002b6c10 *a0, int a1);
void FUN_002b6fb8(void *a0, void *a1);
struct V__FUN_002b7a50 *FUN_002b7a50(struct V__FUN_002b7a50 *a0, struct O__FUN_002b7a50 *a1);
void FUN_002b7b08(struct O__FUN_002b7b08 *a0, float a1);
void FUN_002b7b78(char *a0, int a1);
void FUN_002b7cd0(struct O__FUN_002b7cd0 *a0, int *a1);
void FUN_002b7d10(struct O__FUN_002b7d10 *a0, int a1);
char *FUN_002b8008(void *a0);
int FUN_002b8208(struct O__FUN_002b8208 *a0);
int FUN_002b8210(struct O__FUN_002b8210 *a0);
void FUN_002b82a0(char *a0, int a1);
short FUN_002ba000(struct O__FUN_002ba000 *a0);
void FUN_002ba0a8(struct Obj__FUN_002ba0a8 *a0, int a1);
void FUN_002ba118(void);
void FUN_002ba138(struct S__FUN_002ba138 *a0, float a1);
float FUN_002ba148(struct S__FUN_002ba148 *a0);
float FUN_002ba180(struct S__FUN_002ba180 *a0);
char *FUN_002ba1a8(void *a0);
float FUN_002ba268(struct S__FUN_002ba268 *a0);
void FUN_002ba340(char *a0, int a1);
void FUN_002ba5e8(void *);
int FUN_002ba7a0(struct O__FUN_002ba7a0 *a0);
void FUN_002ba7d8(struct O__FUN_002ba7d8 *a0);
char *FUN_002ba808(void *a0);
struct O__FUN_002bb130 *FUN_002bb130(struct O__FUN_002bb130 *a0);
void FUN_002bbc50(void *);
int FUN_002bcdb8(struct Obj__FUN_002bcdb8 *a0);
void FUN_002bcf58(struct Obj__FUN_002bcf58 *a0, int a1);
void FUN_002bd588(char *a0);
char *FUN_002bd698(void *a0);
char *FUN_002bf0e8(void *a0);
char *FUN_002bf0f0(void *a0);
char *FUN_002bf130(void *a0);
s32 FUN_002bf190(s32, s32);
void FUN_002bf3d8(struct Obj__FUN_002bf3d8 *a0, int a1);
int FUN_002bf438(struct Key__FUN_002bf438 *a0);
void FUN_002bf440(struct S__FUN_002bf440 *a0, int a1);
int FUN_002bf480(struct Obj_FUN_002bf480__FUN_002bf480 *a0);
void FUN_002bf488(struct Obj__FUN_002bf488 *a0, int a1);
long FUN_002bf490(struct S__FUN_002bf490 *a0);
void FUN_002bf498(struct S__FUN_002bf498 *a0, long a1);
void FUN_002bf4b0(struct S__FUN_002bf4b0 *a0, int a1);
int FUN_002bf4e8(struct O__FUN_002bf4e8 *a0);
void FUN_002bf4f0(struct O__FUN_002bf4f0 *a0, int a1);
unsigned char FUN_002bf508(struct Obj_FUN_002bf508__FUN_002bf508 *a0);
void FUN_002bf510(struct S__FUN_002bf510 *a0, char a1);
float FUN_002bf518(struct S__FUN_002bf518 *a0);
void FUN_002bf520(struct S__FUN_002bf520 *a0, float a1);
void FUN_002bf530(struct S__FUN_002bf530 *a0, float a1);
void FUN_002bf598(void *, int);
void FUN_002bf6f8(char *a0);
s32 FUN_002bf718(s32, s32);
void FUN_002bf778(char *a0);
void FUN_002bf848(char *a0);
void FUN_002bf868(char *, char *, int);
void FUN_002bf8c8(char *a0);
void FUN_002bf8e8(char *, char *, int);
s32 FUN_002c0090(s32, s32);
void FUN_002c0100(void *a0);
void FUN_002c0388(char *a0, int a1);
void FUN_002c04b8(void *a0);
void FUN_002c04d8(void *);
void FUN_002c0f08(int a0, int a1);
void FUN_002c0f50(void);
void FUN_002c0f70(void);
void FUN_002c14f0(void *a0);
void FUN_002c1760(void *, int, int, float);
void FUN_002c2228(void *);
void FUN_002c22f0(int a0, int a1);
void FUN_002c2338(void);
void FUN_002c2358(void);
void FUN_002c2d20(void *);
void FUN_002c3440(void *a0);
void FUN_002c3470(int a0, int a1);
void FUN_002c34c8(void);
void FUN_002c34e8(void);
void FUN_002c3878(void *);
void FUN_002c3e80(void *);
void FUN_002c4168(void *a0);
void FUN_002c4198(void *a0);
void FUN_002c41c8(int a0, int a1);
void FUN_002c4220(void);
void FUN_002c4240(void);
void FUN_002c42d8(struct S__FUN_002c42d8 *a0);
void FUN_002c5370(void);
int FUN_002c5898(struct S__FUN_002c5898 *a0, int a1);
int FUN_002c58a8(struct S__FUN_002c58a8 *a0, int a1);
void FUN_002c5c98(void *a0);
void FUN_002c63b0(void *a0);
int FUN_002c7120(void *a0);
void FUN_002c74c8(void *a0);
void FUN_002c7858(void *a0);
void FUN_002c7b68(void);
void FUN_002c7f60(void);
void FUN_002c9250(void *a0);
void FUN_002c9290(void);
void FUN_002c9298(void);
void FUN_002c96f8(int, int);
void FUN_002c99d0(void);
void FUN_002c99f0(void);
void FUN_002ca790(void *, int, int);
void FUN_002ca978(void *, int);
void FUN_002caaf0(void *, int);
void FUN_002cac98(void *a0);
void FUN_002cad58(void *a0);
void FUN_002cae10(void *, char *);
void FUN_002cb100(void *, char *);
unsigned FUN_002cb438(void);
int FUN_002cb490(void);
int FUN_002cb4b0(void);
void FUN_002cb4d0(void *a0);
int FUN_002cb708(unsigned a0);
int FUN_002cb710(float a0);
void FUN_002cb8b0(void *);
void FUN_002cc230(void *, int);
int FUN_002cc2a0(void *);
void FUN_002cc878(int, int);
void FUN_002cc8f0(void);
void FUN_002cc910(void);
void FUN_002cdab8(void);
void FUN_002cdb68(void *a0, s32 a1);
void FUN_002cdbd0(struct S__FUN_002cdbd0 *a0, int a1);
void FUN_002ce218(void *a0, s32 a1);
void FUN_002d0d20(void);
void FUN_002d1c68(struct S__FUN_002d1c68 *a0);
void FUN_002d4110(void);
void FUN_002d8ca8(struct S__FUN_002d8ca8 *a0, int a1);
void FUN_002d8e10(void);
void FUN_002d9328(int, int);
void FUN_002d9960(void);
void FUN_002d9980(void);
void FUN_002d99a0(void *a0);
void FUN_002da458(struct S__FUN_002da458 *a0);
void FUN_002da5e8(void);
void FUN_002da6a0(struct S__FUN_002da6a0 *a0);
void FUN_002da6e0(void);
void FUN_002da700(struct S__FUN_002da700 *a0);
void FUN_002dada0(struct S__FUN_002dada0 *a0);
void FUN_002dae20(struct S__FUN_002dae20 *a0);
void FUN_002daea8(void *a0);
void FUN_002dd2d8(struct S__FUN_002dd2d8 *a0);
void FUN_002dd8a8(void);
void FUN_002de670(void);
void FUN_002df690(int, int);
void FUN_002df8a0(void);
void FUN_002df8c0(void);
void FUN_002e1180(void);
void FUN_002e1870(void);
int FUN_002e1a10(char *a0, int a1, int a2);
void FUN_002e21c0(void *a0);
void FUN_002e21e8(void);
void FUN_002e22a0(int, int);
void FUN_002e24d0(void);
void FUN_002e24f0(void);
void FUN_002e29e0(struct S__FUN_002e29e0 *a0);
void FUN_002e2d68(struct S__FUN_002e2d68 *a0);
void FUN_002e3008(struct S__FUN_002e3008 *a0);
void FUN_002e3048(void *a0);
void FUN_002e3128(void *a0);
void FUN_002e31e8(void);
s32 FUN_002e3350(void *);
void FUN_002e4aa8(struct S__FUN_002e4aa8 *a0);
void FUN_002e5860(void *);
void FUN_002e5a00(void *);
void FUN_002e5ad0(void *a0);
void FUN_002e5b48(int, int);
void FUN_002e5e30(void);
void FUN_002e5e50(void);
void FUN_002e7ba0(struct S__FUN_002e7ba0 *a0);
void FUN_002e7dc8(struct S__FUN_002e7dc8 *a0);
void FUN_002e8880(struct S__FUN_002e8880 *a0);
void FUN_002e8910(struct S__FUN_002e8910 *a0);
void FUN_002e8920(void *a0);
void FUN_002ea610(int, int);
void FUN_002eab40(void);
void FUN_002eab60(void);
void FUN_002eb888(void *a0);
void FUN_002eb8c0(struct S__FUN_002eb8c0 *a0);
void FUN_002f0098(void);
void FUN_002f1860(void);
void FUN_002f19f8(struct S__FUN_002f19f8 *a0);
void FUN_002f1b40(struct S__FUN_002f1b40 *a0);
void FUN_002f25e8(struct S__FUN_002f25e8 *a0);
void FUN_002f2618(void);
void FUN_002f2f78(int, int);
void FUN_002f32f8(void);
void FUN_002f3318(void);
int FUN_002f3338(void);
int FUN_002f3370(void);
void FUN_002f33a8(void *a0);
void FUN_002f3a10(struct S__FUN_002f3a10 *a0);
void FUN_002f3ae8(struct S__FUN_002f3ae8 *a0);
void FUN_002f42a0(struct S__FUN_002f42a0 *a0);
void FUN_002f4388(void *a0);
void FUN_002f6010(void);
void FUN_002f6498(void *a0);
void FUN_002f64e8(void);
int FUN_002f94b0(struct S__FUN_002f94b0 *a0, struct T__FUN_002f94b0 *a1);
void FUN_002f9ad8(int, int);
void FUN_002f9d50(void);
void FUN_002f9d70(void);
void FUN_002fb410(struct S__FUN_002fb410 *a0, int a1);
void FUN_002fb450(struct S__FUN_002fb450 *a0);
void FUN_002fb578(int a0, int a1);
void FUN_002fb5d0(void);
void FUN_002fb5f0(void);
void FUN_002fb6c0(int a0, int a1);
void FUN_002fb708(void);
void FUN_002fb728(void);
void FUN_002fb748(void);
void FUN_002fb848(void);
void FUN_002fb930(int a0, int a1);
void FUN_002fb978(void);
void FUN_002fb998(void);
void FUN_002fc710(int, int);
void FUN_002fc7c8(void);
void FUN_002fc7e8(void);
int FUN_002fcb20(struct S__FUN_002fcb20 *a0);
void FUN_002fcb30(struct S__FUN_002fcb30 *a0, int a1);
void FUN_002fcb60(int a0, int a1);
void FUN_002fcba8(void);
void FUN_002fcbc8(void);
void FUN_002fccc8(struct O__FUN_002fccc8 *a0, int a1);
void FUN_002fda58(int, int);
void FUN_002fdaf8(void);
void FUN_002fdb18(void);
void FUN_002fdb38(struct S__FUN_002fdb38 *a0);
void FUN_002fe008(struct S__FUN_002fe008 *a0, int a1);
int FUN_002fe1a8(struct S__FUN_002fe1a8 *a0, int a1);
void FUN_002fe1b8(int a0, int a1);
void FUN_002fe200(void);
void FUN_002fe220(void);
int FUN_002fe240(void);
void FUN_00300fc8(struct S__FUN_00300fc8 *a0);
void FUN_00301008(int, int);
void FUN_003013c8(void);
void FUN_003013e8(void);
void FUN_00301d28(struct S__FUN_00301d28 *a0);
void FUN_00303248(struct S__FUN_00303248 *a0);
void FUN_00303f00(int, int);
void FUN_00304018(void);
void FUN_00304038(void);
void FUN_003042c0(int a0, int a1);
void FUN_00304308(void);
void FUN_00304328(void);
void FUN_00305ca8(int a0, int a1);
void FUN_00305d00(void);
void FUN_00305d20(void);
void FUN_00308190(int, int);
void FUN_00308240(void);
void FUN_00308260(void);
void FUN_00308550(int, int);
void FUN_003085f8(void);
void FUN_00308618(void);
void FUN_00308730(int a0, int a1);
void FUN_00308788(void);
void FUN_003087a8(void);
void FUN_003087c8(struct S__FUN_003087c8 *a0);
void FUN_00308bc8(void *);
void FUN_00309308(int a0, int a1);
void FUN_00309360(void);
void FUN_00309380(void);
void FUN_00309618(int a0, int a1);
void FUN_00309670(void);
void FUN_00309690(void);
void FUN_00309cd0(int a0, int a1);
void FUN_00309d28(void);
void FUN_00309d48(void);
s32 FUN_0030aa70(s32 a0, s32 a1);
int FUN_0030b9c0(struct S__FUN_0030b9c0 *a0);
void FUN_0030b9d0(struct S__FUN_0030b9d0 *a0, int a1);
void FUN_0030b9d8(struct S__FUN_0030b9d8 *a0);
void FUN_0030b9f0(int a0, int a1);
void FUN_0030ba48(void);
void FUN_0030ba68(void);
int FUN_0030be48(void);
void FUN_0030c530(struct S__FUN_0030c530 *a0);
void FUN_0030ced0(int, int);
void FUN_0030d148(void);
void FUN_0030d168(void);
int FUN_0030d918(int a0, int a1);
void FUN_0030e4f0(int a0, int a1);
void FUN_0030e548(void);
void FUN_0030e568(void);
void FUN_0030e688(int a0, int a1);
void FUN_0030e6d0(void);
void FUN_0030e6f0(void);
void FUN_0030e728(int a0, int a1);
void FUN_0030e770(void);
void FUN_0030e790(void);
void FUN_0030ea18(int a0, int a1);
void FUN_0030ea60(void);
void FUN_0030ea80(void);
void FUN_0030eaa0(struct S__FUN_0030eaa0 *a0);
int FUN_0030eae0(struct S__FUN_0030eae0 *a0);
void FUN_0030f148(void *, int);
void FUN_0030f198(void *);
int FUN_0030f330(struct S__FUN_0030f330 *a0, int a1);
void FUN_0030f340(int a0, int a1);
void FUN_0030f398(void);
void FUN_0030f3b8(void);
void FUN_0030f3f0(int a0, int a1);
void FUN_0030f438(void);
void FUN_0030f458(void);
void FUN_0030f710(int a0, int a1);
void FUN_0030f768(void);
void FUN_0030f788(void);
void FUN_0030fdf0(void);
void FUN_00311938(char *);
void FUN_00312728(void *a0);
s32 FUN_00312b28(void *);
void FUN_00313918(void);
void FUN_00313938(char *a0);
void FUN_00313a08(struct S__FUN_00313a08 *a0);
void FUN_00313ec0(struct S__FUN_00313ec0 *a0);
void FUN_00314448(struct S__FUN_00314448 *a0);
void FUN_00315110(void *a0);
void FUN_00315158(struct S__FUN_00315158 *a0);
void FUN_00315480(struct S__FUN_00315480 *a0);
void FUN_00315a20(void *a0);
void FUN_00316318(int, int);
void FUN_00316b50(void);
void FUN_00316b70(void);
void FUN_00317c10(struct S__FUN_00317c10 *a0);
void FUN_00318468(void);
void FUN_00318700(int, int);
void FUN_00318950(void);
void FUN_00318970(void);
int FUN_003194b8(void);
void FUN_003197c0(int, int);
int FUN_00319a38(void);
void FUN_00319a40(s32 a0);
void FUN_00319ad8(float a0);
void FUN_00319b10(void);
void FUN_00319ba8(void);
void FUN_00319c60(void);
void FUN_00319d00(void *a0);
void FUN_00319d40(int a0, int a1);
void FUN_00319d88(void);
void FUN_00319da8(void);
void FUN_0031a268(void);
void FUN_0031bf28(int a0, int a1);
void FUN_0031bf70(void);
void FUN_0031bf90(void);
void FUN_0031c208(int a0, int a1);
void FUN_0031c250(void);
void FUN_0031c270(void);
int FUN_0031c350(void);
int FUN_0031c358(void);
s32 FUN_0031c398(void);
int FUN_0031c3e0(void);
char *FUN_0031c3e8(void);
int FUN_0031c480(void);
int FUN_0031c488(void);
float FUN_0031c490(void);
void FUN_0031c4a8(void);
void FUN_0031c4c0(void);
int FUN_0031c530(void);
void FUN_0031c538(void);
void FUN_0031c540(int a0);
void FUN_0031c578(void);
int FUN_0031c5a0(void);
void FUN_0031c5a8(void);
void FUN_0031c5d8(int a0);
void FUN_0031c5f8(void);
void FUN_0031c618(void);
void FUN_0031c638(void);
void FUN_0031c658(void);
void FUN_0031c678(void);
int FUN_0031c680(void);
float FUN_0031c688(void);
float FUN_0031c6e8(void);
int FUN_0031c758(void);
void FUN_0031c778(int a0, int a1);
void FUN_0031c7d0(void);
void FUN_0031c7f0(void);
void FUN_0031ce30(void);
void FUN_0031ce50(void);
void FUN_0031cf28(void);
int FUN_0031dda8(char *a0, int a1);
unsigned FUN_0031ddd0(void);
void FUN_0031de08(void);
void FUN_0031e0c0(int a0, int a1);
void FUN_0031e108(void);
void FUN_0031e128(void);
void FUN_0031e888(void);
void FUN_00320c98(void);
void FUN_00320d28(void);
void FUN_00320d58(void);
void FUN_003216f8(struct O__FUN_003216f8 *a0);
void FUN_00322818(int, int);
void FUN_00322ac0(void);
void FUN_00322ae0(void);
void FUN_00322b00(unsigned char *a0);
int FUN_00322b28(int a0);
int FUN_00322b30(int a0);
int FUN_00323480(int, int *);
int FUN_00323678(void *, int *);
int FUN_003237b0(int, int, int *);
int FUN_00323890(int, int *);
void FUN_00323b28(int, char *, int);
void FUN_00323c80(int, int, int, int);
void FUN_00325ce8(int a0, int a1, int a2, int a3);
int FUN_00325d08(char *a0, int a1);
int FUN_00325e20(char *a0, int a1);
int FUN_00326438(int a0, float *a1);
float FUN_00326770(float, int);
int FUN_00326838(int a0, float *a1);
int FUN_00326878(int a0, float *a1);
int FUN_003268b8(int a0, float *a1);
void FUN_00326920(int a0);
struct O__FUN_00326948 *FUN_00326948(struct O__FUN_00326948 *a0);
void FUN_00326988(char *, int);
void FUN_00326d50(int a0, int a1);
void FUN_00326d98(void);
void FUN_00326db8(void);
void FUN_00326e38(struct Obj__FUN_00326e38 *a0, int a1);
void FUN_00327408(struct Obj__FUN_00326e38 *);
void FUN_00327470(int a0, int a1);
void FUN_003274b8(void);
void FUN_003274d8(void);
void FUN_00327560(struct Obj__FUN_00327560 *a0, int a1);
int FUN_00327810(struct O__FUN_00327810 *a0, int a1);
void FUN_00327840(void);
void FUN_00327928(struct O__FUN_00327928 *a0);
void FUN_00327948(struct Obj__FUN_00327560 *);
void FUN_00327a40(int a0, int a1);
void FUN_00327a88(void);
void FUN_00327aa8(void);
struct O__FUN_00327ac8 *FUN_00327ac8(struct O__FUN_00327ac8 *a0, int a1, short a2);
void FUN_00327af8(struct O__FUN_00327af8 *a0, float a1, float a2, float a3, float a4);
void FUN_00327bc0(int a0, int a1);
void FUN_00327c08(void);
void FUN_00327c28(void);
s32 FUN_00327c50(s32);
void FUN_00328198(int a0, int a1);
void FUN_003281e0(void);
void FUN_00328200(void);
struct P__FUN_00328220 *FUN_00328220(struct P__FUN_00328220 *a0);
void FUN_003284c0(int a0, int a1);
void FUN_00328508(void);
void FUN_00328528(void);
void FUN_003285b0(void *);
void FUN_00328f90(int a0, int a1);
void FUN_00328fd8(void);
void FUN_00328ff8(void);
void FUN_003295b8(int a0, int a1);
void FUN_00329600(void);
void FUN_00329620(void);
s32 FUN_00329640(s32);
void FUN_003297d0(char *, int);
void FUN_00329908(void *);
void FUN_00329938(int a0, int a1);
void FUN_00329988(void);
void FUN_003299a8(void);
void FUN_0032a590(int a0, int a1);
void FUN_0032a5d8(void);
void FUN_0032a5f8(void);
void FUN_0032a7a8(void);
void FUN_0032a7b0(int, int);
void FUN_0032a828(void);
void FUN_0032a848(void);
void FUN_0032afd0(void);
void FUN_0032b4a0(void);
void FUN_0032b4a8(void);
void FUN_0032b4b8(void);
void FUN_0032c070(void);
void FUN_0032c078(void);
void FUN_0032c080(void);
void FUN_0032c088(void);
void FUN_0032c090(void);
void FUN_0032da50(void);
void FUN_0032e2d0(void);
void FUN_0032e2d8(void);
void FUN_0032edf0(int a0, int a1);
void FUN_0032ee38(void);
void FUN_0032ee58(void);
void FUN_00330470(int a0, int a1);
void FUN_003304b8(void);
void FUN_003304d8(void);
void FUN_00330cd8(int a0, int a1);
void FUN_00330d20(void);
void FUN_00330d40(void);
void FUN_00330ee0(void *a0, int a1);
void FUN_00330f28(void *);
s32 FUN_00331278(s32, s32);
void FUN_00331630(void *);
s32 FUN_003316c8(s32);
void FUN_00332770(void *);
void FUN_00335160(void *);
void FUN_0033b048(int a0, int a1);
void FUN_0033b090(void);
void FUN_0033b0b0(void);
struct O__FUN_0033b0d0 *FUN_0033b0d0(struct O__FUN_0033b0d0 *a0);
void FUN_0033b238(void *a0);
struct R__FUN_0033b488 *FUN_0033b488(struct O__FUN_0033b488 *a0, struct R__FUN_0033b488 *a1);
void FUN_0033b4b8(int a0, int a1);
void FUN_0033b500(void);
void FUN_0033b520(void);
void **FUN_0033b540(void **a0);
void FUN_0033b550(s32 *a0, s32 a1);
void FUN_0033b5b0(int a0, int a1);
void FUN_0033b5f8(void);
void FUN_0033b618(void);
void FUN_0033b638(struct O__FUN_0033b638 *a0);
void FUN_0033b860(struct Obj__FUN_0033b860 *a0, int a1);
void FUN_0033bf60(struct O__FUN_0033bf60 *a0, int a1, int a2);
void FUN_0033c0a8(void *a0, s32 *a1, s32 *a2);
void FUN_0033ccc8(int, int, int);
void FUN_0033cd30(int a0, int a1, int a2, int a3);
void FUN_0033cd50(struct Obj__FUN_0033b860 *);
void FUN_0033cdc0(int, int);
void FUN_0033ce20(void);
void FUN_0033ce40(void);
void FUN_0033cfb0(struct Obj__FUN_0033cfb0 *a0, int a1);
void FUN_0033d008(struct O__FUN_0033d008 *a0);
void FUN_0033d030(struct O__FUN_0033d030 *a0, struct R__FUN_0033d030 *a1);
void FUN_0033d0c8(struct O__FUN_0033d0c8 *a0);
void FUN_0033d138(struct O__FUN_0033d138 *a0);
void FUN_0033d160(struct O__FUN_0033d160 *a0);
void FUN_0033d188(void *a0);
struct P__FUN_0033d1d8 *FUN_0033d1d8(struct P__FUN_0033d1d8 *a0);
void FUN_0033d1f8(int, int);
void FUN_0033d248(void);
void FUN_0033d268(void);
struct O__FUN_0033d288 *FUN_0033d288(struct O__FUN_0033d288 *a0);
void FUN_0033d2b8(s32 *a0, s32 a1);
void FUN_0033d3f8(struct Obj__FUN_0033d3f8 *a0, int a1);
s32 FUN_0033d508(void *, s32, s32);
void FUN_0033d888(void *a0, s32 a1, s32 a2, s32 a3);
void FUN_0033d8f8(struct Obj__FUN_0033d3f8 *);
void FUN_0033d950(int a0, int a1);
void FUN_0033d998(void);
void FUN_0033d9b8(void);
void FUN_0033da78(struct Obj__FUN_0033da78 *a0, int a1);
void FUN_0033dd48(struct O__FUN_0033dd48 *a0, int a1, int a2, int a3, int a4, int a5);
void FUN_0033dd60(void *a0, s32 a1);
void FUN_0033ebb0(int, int, int);
void FUN_0033f598(int a0, int a1, int a2, int a3);
void FUN_0033f618(void *a0);
void FUN_0033f6b0(int a0, int a1);
void FUN_0033f6f8(void);
void FUN_0033f718(void);
void **FUN_0033f738(void **a0);
void FUN_0033f748(void *a0, int a1);
void FUN_0033f790(void);
int FUN_0033f7b0(Node__FUN_0033f7b0 **a0, char *a1);
char *FUN_0033f840(Node__FUN_0033f840 **a0, char *a1);
void FUN_0033f940(unsigned long a0, unsigned char *a1, unsigned char *a2, unsigned char *a3, unsigned char *a4);
void FUN_0033fd58(int a0, int a1);
void FUN_0033fda0(void);
void FUN_0033fdc0(void);
void **FUN_0033fde0(void **a0);
void FUN_0033fdf0(void *a0, int a1);
struct N__FUN_00340050 *FUN_0033fee0(void);
int FUN_00340050(void);
void FUN_00340080(void *);
void FUN_00340108(void);
void FUN_00340110(int a0, int a1);
void FUN_00340158(void);
void FUN_00340178(void);
float FUN_003401a8(struct P__FUN_003401a8 *a0, struct P__FUN_003401a8 *a1);
void FUN_003401d0(int a0, int a1);
void FUN_00340218(void);
void FUN_00340238(void);
float FUN_00345798(int);
s32 FUN_003459c0(f32);
void FUN_00345b48(struct Obj__FUN_00345b48 *a0, int a1);
void FUN_00345b78(struct O__FUN_00345b78 *a0, int a1);
void FUN_00345f60(void);
void FUN_00345ff0(void);
void FUN_00346078(void);
void FUN_00346098(struct Obj__FUN_00346098 *a0, int a1);
void FUN_00346130(struct Obj__FUN_00346130 *a0, int a1);
void FUN_00346d08(void);
void FUN_00346d78(void);
void FUN_00346de8(void);
void FUN_00346e58(void);
void FUN_00346ec8(void);
void FUN_00346f38(void);
void FUN_00346fa8(void);
void FUN_00346fc8(void);
void FUN_00347848(void);
void FUN_003480b0(void);
void FUN_003485e0(struct Obj__FUN_003485e0 *a0, int a1);
void FUN_00348678(struct Obj__FUN_00348678 *a0, int a1);
void FUN_00349738(void);
void FUN_0034cb28(void);
void FUN_0034cce8(void);
void FUN_0034cd38(void);
int FUN_0034d778(int, int, int);
int FUN_0034eb20(void);
int FUN_0034eb28(void);
int FUN_00350b78(int a0);
int FUN_003538b8(int, int, int);
void FUN_00353bb8(void);
void FUN_00353c08(void);
void FUN_00358be8(int, int, int);
void FUN_00358d30(void);
void FUN_00358dc8(void);
void FUN_0035ce60(void);
void FUN_0035cf30(void);
int FUN_0035cf80(void);
void FUN_0035cf88(void);
int FUN_0035cf90(void);
void FUN_0035cf98(void);
int FUN_0035cfa0(void);
void FUN_0035cfa8(void);
void FUN_0035cfb0(void);
void FUN_0035cfb8(void);
void FUN_0035cfc0(void);
void FUN_00365420(void);
int FUN_0036cc28(int);
int FUN_0036cd30(int);
int FUN_0036cf08(int);
int FUN_0036d000(int);
float FUN_0036dea0(float, float);
void FUN_00374a44(void *, const void *, int);
s32 FUN_00374af0(s32, s32, s32);
void FUN_00374ca4(char *, char *);
char *FUN_00374dd4(char *, int);
s32 FUN_003754d8(s32, s32, s32);
void FUN_00375a98(void);
int FUN_00375d50(int, char *, int *, int *);
void FUN_00376b60(void *, int, const char *, void *);
void FUN_00376d38(void);
int FUN_00378eb8(int, char *);
void FUN_0037dc78(void);
void FUN_00380c68(void);
void FUN_00380c88(void);
void FUN_00380ca8(void);
void FUN_00380cc8(void);
void FUN_00380ce8(void);
void FUN_00380d08(void);
void FUN_00380d28(void);
int *FUN_00380dd0(void);
void FUN_00380ec0(int a0, int a1, ...);
char *FUN_00380ef8(char **a0);
void FUN_00380f70(s32 a0, s32 a1);
void FUN_00380fc0(s32 a0, s32 a1);
void FUN_00381088(void);
void FUN_003810a8(void);
void FUN_003810c8(void);
void FUN_003810e8(void);
void FUN_00381110(void);
void FUN_00381130(void);
void FUN_00381150(void);
int *FUN_00381170(void);
char *FUN_003811b0(char *a0);
struct O__FUN_00381290 *FUN_00381290(struct O__FUN_00381290 *a0);
void FUN_003812a8(void *);
void FUN_003814b8(void);
void FUN_00381b98(void *, int);
void FUN_00381bf8(void *, int);
struct E__FUN_00381c50 *FUN_00381c50(struct E__FUN_00381c50 **a0, int a1);
void *FUN_00381c68(void);
int *FUN_00381d38(void);
int *FUN_00382e60(void);
int FUN_00382ef0(void);
float FUN_003837c0(char *a0);
void FUN_003837c8(struct O__FUN_003837c8 *a0, float a1);
void FUN_003837e0(struct O__FUN_003837e0 *a0);
void FUN_00383808(struct O__FUN_00383808 *a0);
void FUN_003838d0(char *a0, int a1);
void FUN_00383b30(char *a0, int a1);
void FUN_00383ba0(char *a0, int a1);
void FUN_00383c08(char *a0, int a1);
void FUN_00383c70(char *a0, int a1);
void FUN_00383d50(char *a0, int a1);
void FUN_00383db0(char *a0, int a1);
void FUN_003841b0(char *a0, int a1);
void FUN_00384330(char *a0, int a1);
void FUN_003843a8(char *a0, int a1);
void FUN_00384560(char *a0, int a1);
struct O__FUN_00384640 *FUN_00384640(struct O__FUN_00384640 *a0);
void FUN_003846b0(void);
void FUN_003846d0(void);
void FUN_003846f0(void);
void FUN_00384710(void);
void FUN_00384730(void);
void FUN_00384750(void);
void FUN_00384770(void);
void FUN_00384790(void);
void FUN_003849d8(s32 a0, s32 a1);
void FUN_00384ab8(void);
void FUN_00384ad8(void);
void FUN_00384af8(void);
void FUN_00384b18(void);
void FUN_00384b38(void);
void FUN_00384b58(void);
void FUN_00384b78(void);
void FUN_00384b98(void);
void FUN_00384bb8(void);
void FUN_00384bd8(void);
void FUN_00384bf8(void);
void FUN_00384c18(void);
void FUN_00384c38(void);
void FUN_00384c58(void);
void FUN_00384c78(void);
void FUN_00384c98(void);
void FUN_00384cb8(void);
void FUN_00384cd8(void);
void FUN_00384cf8(void);
void FUN_00384d18(void);
void FUN_00384d38(void);
void FUN_00384d58(void);
void FUN_00384d78(void);
void FUN_00384d98(void);
void FUN_00384db8(void);
void FUN_00384dd8(void);
void FUN_00384df8(void);
void FUN_00384e18(void);
void FUN_00384e38(void);
void FUN_00384e58(void);
void FUN_00384e78(void);
int *FUN_00384e98(struct Obj__FUN_00384e98 *a0, int a1);
int *FUN_00384ea8(int **a0, int a1);
struct Elem__FUN_00384ec8 *FUN_00384ec8(struct Obj__FUN_00384ec8 *a0, int a1);
void *FUN_00384ee0(void **a0, int a1);
int *FUN_00384f00(struct Obj__FUN_00384f00 *a0, int a1);
int *FUN_00384f10(int **a0, int a1);
void *FUN_00385140(void *, int);
void *FUN_00385198(void *a0, int a1);
s32 FUN_00385280(void *a0, u32 a1);
struct Elem__FUN_003852e8 *FUN_003852e8(struct Obj__FUN_003852e8 *a0, int a1);
void *FUN_00385300(void **a0, int a1);
s32 FUN_00385588(void *a0, u32 a1);
void *FUN_003855f0(void *a0);
void FUN_00385800(void *, int);
void FUN_00385b98(void *, int);
void FUN_00385c68(void *, int);
void FUN_00385de8(char *a0, int a1);
void FUN_00385df0(char *a0, int a1);
int *FUN_00385eb0(void);
int *FUN_00385f48(void);
int *FUN_00385f88(void);
int *FUN_00385fc8(void);
int *FUN_00386008(void);
int *FUN_00386048(void);
struct Obj__FUN_003860d8 *FUN_003860d8(struct Obj__FUN_003860d8 *a0);
s32 FUN_00386488(s32 *a0);
int *FUN_003864e8(void);
void FUN_00386558(char *, int);
struct Elem__FUN_00386610 *FUN_00386610(struct Obj__FUN_00386610 *a0, int a1);
void *FUN_00386628(void **a0, int a1);
int *FUN_003867e0(void);
int *FUN_003869b0(void);
int *FUN_003869f0(void);
int FUN_00386a58(char *a0);
float FUN_00386a60(char *a0);
char *FUN_00386b40(void);
char *FUN_00386b60(void);
char *FUN_00386b88(void);
char *FUN_00386ba8(void);
void FUN_00386bd8(void *);
void FUN_00386c58(void *, int);
int *FUN_00386cf8(void);
int *FUN_00386d90(void);
void FUN_00386dd0(void);
int FUN_00386e98(int, int);
void *FUN_003873e0(struct Obj1__FUN_003873e0 *a0);
struct Obj__FUN_00387a50 *FUN_00387a50(struct Obj__FUN_00387a50 *a0, void *a1);
struct Obj__FUN_00387a88 *FUN_00387a88(struct Obj__FUN_00387a88 *a0, void *a1);
struct Obj__FUN_00387dd8 *FUN_00387dd8(struct Obj__FUN_00387dd8 *a0, void *a1);
struct Obj__FUN_00387fd8 *FUN_00387fd8(struct Obj__FUN_00387fd8 *a0, void *a1);
struct Obj__FUN_00388010 *FUN_00388010(struct Obj__FUN_00388010 *a0, void *a1);
struct Obj__FUN_003881a0 *FUN_003881a0(struct Obj__FUN_003881a0 *a0);
struct Obj__FUN_003881b8 *FUN_003881b8(struct Obj__FUN_003881b8 *a0);
struct Obj__FUN_00388370 *FUN_00388370(struct Obj__FUN_00388370 *a0, struct Obj__FUN_00388370 *a1);
int *FUN_003883d0(void);
int *FUN_00388410(void);
int *FUN_00388450(void);
struct Obj__FUN_00388490 *FUN_00388490(struct Obj__FUN_00388490 *a0);
struct Obj__FUN_003884a8 *FUN_003884a8(struct Obj__FUN_003884a8 *a0);
struct Obj__FUN_003884c0 *FUN_003884c0(struct Obj__FUN_003884c0 *a0);
struct Obj__FUN_003884d8 *FUN_003884d8(struct Obj__FUN_003884d8 *a0);
struct Obj__FUN_003884f0 *FUN_003884f0(struct Obj__FUN_003884f0 *a0);
int *FUN_00388600(void);
int *FUN_00388640(void);
int *FUN_00388680(void);
int *FUN_003886c0(void);
int *FUN_00388700(void);
struct Obj__FUN_00388740 *FUN_00388740(struct Obj__FUN_00388740 *a0);
struct Obj__FUN_00388758 *FUN_00388758(struct Obj__FUN_00388758 *a0);
int *FUN_00388770(void);
int *FUN_003887b0(void);
struct Obj__FUN_00388848 *FUN_00388848(struct Obj__FUN_00388848 *a0);
char *FUN_00388870(char *a0);
struct Obj__FUN_003888d0 *FUN_003888d0(struct Obj__FUN_003888d0 *a0);
struct O__FUN_003888e8 *FUN_003888e8(struct O__FUN_003888e8 *a0);
struct Obj__FUN_00388910 *FUN_00388910(struct Obj__FUN_00388910 *a0);
struct O__FUN_00388948 *FUN_00388948(struct O__FUN_00388948 *a0);
void FUN_00388970(struct Obj__FUN_00388910 *);
void FUN_003889f8(s32 a0, s32 a1);
void FUN_00388a48(void *);
struct Obj__FUN_00388bd0 *FUN_00388bd0(struct Obj__FUN_00388bd0 *a0);
int *FUN_00388be8(void);
int *FUN_00388c28(void);
void FUN_00388c68(void *, struct V__FUN_00197800 *, int, int, int, int, float, float);
struct Obj__FUN_0038aaa8 *FUN_0038aaa8(struct Obj__FUN_0038aaa8 *a0);
int *FUN_0038ab80(void);
struct Obj__FUN_0038abc0 *FUN_0038abc0(struct Obj__FUN_0038abc0 *a0);
int *FUN_0038abe0(void);
int *FUN_0038ac20(void);
int *FUN_0038ac70(void);
int *FUN_0038acb0(void);
void FUN_0038acf0(struct Obj__FUN_0038acf0 *a0, int a1);
void FUN_0038ad80(int a0, struct U__FUN_0038ad80 *a1);
void FUN_0038ae78(void);
void FUN_0038ae98(void);
void FUN_0038aeb8(void);
void FUN_0038aed8(void);
void FUN_0038aef8(void);
void FUN_0038af18(void);
void FUN_0038af38(void);
void FUN_0038af58(void);
void FUN_0038afc8(s32 a0, s32 a1);
struct O__FUN_0038b020 *FUN_0038b020(struct O__FUN_0038b020 *a0);
struct Obj__FUN_0038b038 *FUN_0038b038(struct Obj__FUN_0038b038 *a0);
s32 FUN_0038b050(void *);
struct Obj__FUN_0038b348 *FUN_0038b348(struct Obj__FUN_0038b348 *a0);
struct Obj__FUN_0038b608 *FUN_0038b608(struct Obj__FUN_0038b608 *a0);
struct Obj__FUN_0038b8c8 *FUN_0038b8c8(struct Obj__FUN_0038b8c8 *a0);
int *FUN_0038c610(void);
int *FUN_0038c758(void);
int *FUN_0038c798(void);
int *FUN_0038c7d8(void);
int FUN_0038c868(void);
void FUN_0038c890(struct Obj__FUN_0038c890 *a0, int a1);
void FUN_0038c8c0(struct Obj__FUN_0038c8c0 *a0, int a1);
void FUN_0038c8f0(struct Obj__FUN_0038c8f0 *a0, int a1);
int FUN_0038ca18(struct O__FUN_0038ca18 *a0, struct O__FUN_0038ca18 *a1);
int FUN_0038caa0(struct O__FUN_0038caa0 *a0, struct O__FUN_0038caa0 *a1);
void FUN_0038cd40(void);
void FUN_0038cd60(void);
void FUN_0038cd80(void);
void FUN_0038cda0(void);
void FUN_0038cdc0(void);
void FUN_0038cde0(void);
void FUN_0038ce00(void);
void FUN_0038ce20(void);
void FUN_0038ce40(void);
void FUN_0038ce60(void);
void FUN_0038ce80(void);
void FUN_0038cea0(void);
void FUN_0038cec0(void);
void FUN_0038cee0(void);
void FUN_0038cf00(void);
void FUN_0038cf20(void);
void FUN_0038cf40(void);
void FUN_0038cf60(void);
void FUN_0038cf80(void);
void FUN_0038cfa0(void);
void FUN_0038cfc0(void);
void FUN_0038cfe0(void);
void FUN_0038d000(void);
void FUN_0038d020(void);
struct O__FUN_0038d040 *FUN_0038d040(struct O__FUN_0038d040 *a0);
void FUN_0038d070(s32 a0, s32 a1);
void FUN_0038d260(s32 a0, s32 a1);
struct O__FUN_0038d2a8 *FUN_0038d2a8(struct O__FUN_0038d2a8 *a0);
struct O__FUN_0038d2c0 *FUN_0038d2c0(struct O__FUN_0038d2c0 *a0);
struct O__FUN_0038d2f8 *FUN_0038d2f8(struct O__FUN_0038d2f8 *a0);
struct O__FUN_0038d330 *FUN_0038d330(struct O__FUN_0038d330 *a0);
struct O__FUN_0038d368 *FUN_0038d368(struct O__FUN_0038d368 *a0);
struct O__FUN_0038d3f0 *FUN_0038d3f0(struct O__FUN_0038d3f0 *a0);
struct O__FUN_0038d470 *FUN_0038d470(struct O__FUN_0038d470 *a0);
struct O__FUN_0038d4a8 *FUN_0038d4a8(struct O__FUN_0038d4a8 *a0);
struct O__FUN_0038d580 *FUN_0038d580(struct O__FUN_0038d580 *a0);
struct O__FUN_0038d5b8 *FUN_0038d5b8(struct O__FUN_0038d5b8 *a0);
struct O__FUN_0038de10 *FUN_0038de10(struct O__FUN_0038de10 *a0);
struct O__FUN_0038de28 *FUN_0038de28(struct O__FUN_0038de28 *a0);
struct O__FUN_0038de68 *FUN_0038de68(struct O__FUN_0038de68 *a0);
struct O__FUN_0038dea8 *FUN_0038dea8(struct O__FUN_0038dea8 *a0);
int *FUN_0038dfd0(void);
void FUN_0038e068(struct O__FUN_0038e068 *a0, int a1);
void FUN_0038e0f0(struct O__FUN_0038e0f0 *a0, int a1);
void FUN_0038e1a0(struct O__FUN_0038e1a0 *a0, int a1);
void FUN_0038e230(struct O__FUN_0038e230 *a0, int a1);
int *FUN_0038e260(void);
void FUN_0038e360(char *a0, char *a1, char *a2);
int FUN_0038e810(void);
int *FUN_0038e998(void);
void FUN_0038ead8(void);
void FUN_0038eaf8(void);
void FUN_0038eb18(void);
void FUN_0038eb40(void);
void FUN_0038eb60(void);
void FUN_0038eb80(void);
void FUN_0038eba0(struct Obj__FUN_0038eba0 *a0, int a1);
void FUN_0038eca8(struct Obj__FUN_0038eca8 *a0, int a1);
void FUN_0038edb0(struct Obj__FUN_0038edb0 *a0, int a1);
void FUN_0038eeb8(struct Obj__FUN_0038eeb8 *a0, int a1);
void FUN_0038efc0(struct Obj__FUN_0038efc0 *a0, int a1);
void FUN_0038f0c8(struct Obj__FUN_0038f0c8 *a0, int a1);
void FUN_0038f1d8(struct Obj__FUN_0038f1d8 *a0, int a1);
void FUN_0038f2e0(struct Obj__FUN_0038f2e0 *a0, int a1);
void FUN_0038f448(void);
void FUN_0038f468(void);
void FUN_0038f488(void);
void FUN_0038f4a8(void);
void FUN_0038f4d0(void);
void FUN_0038f4f0(void);
void FUN_0038f510(void);
void FUN_0038f548(struct Obj__FUN_0038f548 *a0, int a1);
void FUN_0038f6a8(struct Obj__FUN_0038f6a8 *a0, int a1);
void FUN_0038f7b0(struct Obj__FUN_0038f7b0 *a0, int a1);
void FUN_0038f8b8(struct Obj__FUN_0038f8b8 *a0, int a1);
void FUN_0038f9c0(struct Obj__FUN_0038f9c0 *a0, int a1);
void FUN_0038fac8(struct Obj__FUN_0038fac8 *a0, int a1);
void FUN_0038fc90(struct Obj__FUN_0038fc90 *a0, int a1);
void FUN_0038fe58(struct Obj__FUN_0038fe58 *a0, int a1);
void FUN_00390020(struct Obj__FUN_00390020 *a0, int a1);
void FUN_00390128(struct Obj__FUN_00390128 *a0, int a1);
void FUN_00390288(s32 a0, s32 a1);
void FUN_003902e8(void);
void FUN_00390310(void);
void FUN_00390330(void);
void FUN_00390350(void);
void FUN_00390370(void);
void FUN_00390390(void);
void FUN_003903b0(void);
void FUN_00390428(struct Obj__FUN_00390428 *a0, int a1);
void FUN_00390530(struct Obj__FUN_00390530 *a0, int a1);
int *FUN_00390638(void);
void FUN_00390678(struct Obj__FUN_00390678 *a0, int a1);
void FUN_00390780(struct Obj__FUN_00390780 *a0, int a1);
void FUN_00390888(struct Obj__FUN_00390888 *a0, int a1);
void FUN_00390990(struct Obj__FUN_00390990 *a0, int a1);
void FUN_00390a98(struct Obj__FUN_00390a98 *a0, int a1);
void FUN_00390bf8(void);
void FUN_00390c18(void);
void FUN_00390c38(void);
void FUN_00390c58(void);
void FUN_00390c78(void);
void FUN_00390c98(void);
void FUN_00390cb8(void);
void FUN_00390cd8(void);
void FUN_00390cf8(struct Obj__FUN_00390cf8 *a0, int a1);
void FUN_00390e00(struct Obj__FUN_00390e00 *a0, int a1);
struct O__FUN_00390f08 *FUN_00390f08(struct O__FUN_00390f08 *a0);
struct O__FUN_00390f20 *FUN_00390f20(struct O__FUN_00390f20 *a0);
void FUN_00390f38(struct Obj__FUN_00390f38 *a0, int a1);
void FUN_003910e8(struct Obj__FUN_003910e8 *a0, int a1);
void FUN_003911f0(struct Obj__FUN_003911f0 *a0, int a1);
void FUN_003912f8(struct Obj__FUN_003912f8 *a0, int a1);
void FUN_00391400(struct Obj__FUN_00391400 *a0, int a1);
void FUN_00391508(struct Obj__FUN_00391508 *a0, int a1);
void FUN_00391610(struct Obj__FUN_00391610 *a0, int a1);
void FUN_00391718(struct Obj__FUN_00391718 *a0, int a1);
void FUN_00391820(struct Obj__FUN_00391820 *a0, int a1);
void FUN_00391980(struct Obj__FUN_00391980 *a0, int a1);
void FUN_00391ae0(struct Obj__FUN_00391ae0 *a0, int a1);
void FUN_00391be8(struct Obj__FUN_00391be8 *a0, int a1);
void FUN_00391cf0(struct Obj__FUN_00391cf0 *a0, int a1);
void FUN_00391df8(struct Obj__FUN_00391df8 *a0, int a1);
void FUN_00391f08(struct Obj__FUN_00391f08 *a0, int a1);
void FUN_00392010(struct Obj__FUN_00392010 *a0, int a1);
void FUN_00392118(struct Obj__FUN_00392118 *a0, int a1);
void FUN_00392220(struct Obj__FUN_00392220 *a0, int a1);
void FUN_00392328(struct Obj__FUN_00392328 *a0, int a1);
void FUN_00392430(struct Obj__FUN_00392430 *a0, int a1);
void FUN_00392538(struct Obj__FUN_00392538 *a0, int a1);
void FUN_00392640(struct Obj__FUN_00392640 *a0, int a1);
void FUN_00392748(struct Obj__FUN_00392748 *a0, int a1);
void FUN_00392850(struct Obj__FUN_00392850 *a0, int a1);
void FUN_003929b0(struct Obj__FUN_003929b0 *a0, int a1);
void FUN_00392ab8(struct Obj__FUN_00392ab8 *a0, int a1);
void FUN_00392bc0(struct Obj__FUN_00392bc0 *a0, int a1);
void FUN_00392cc8(s32 a0, s32 a1);
void FUN_00392d10(struct Obj__FUN_00392d10 *a0, int a1);
void FUN_00392e18(struct Obj__FUN_00392e18 *a0, int a1);
void FUN_00392f20(struct Obj__FUN_00392f20 *a0, int a1);
void FUN_00393080(struct Obj__FUN_00393080 *a0, int a1);
void FUN_00393188(struct Obj__FUN_00393188 *a0, int a1);
void FUN_00393290(struct Obj__FUN_00393290 *a0, int a1);
void FUN_00393398(struct Obj__FUN_00393398 *a0, int a1);
void FUN_003934a0(struct Obj__FUN_003934a0 *a0, int a1);
void FUN_003935a8(struct Obj__FUN_003935a8 *a0, int a1);
void FUN_003936b0(struct Obj__FUN_003936b0 *a0, int a1);
void FUN_003937b8(struct Obj__FUN_003937b8 *a0, int a1);
void FUN_003938c0(struct Obj__FUN_003938c0 *a0, int a1);
void FUN_003939c8(struct Obj__FUN_003939c8 *a0, int a1);
void FUN_00393c48(void);
void FUN_00393c68(void);
void FUN_00393c88(void);
void FUN_00393ca8(void);
void FUN_00393cd0(void);
void FUN_00393cf0(void);
void FUN_00393d10(void);
void FUN_00393d30(struct O__FUN_00393d30 *a0, int a1);
char *FUN_00393d48(char **a0);
struct O__FUN_003941a8 *FUN_003941a8(struct O__FUN_003941a8 *a0);
struct O__FUN_003941c0 *FUN_003941c0(struct O__FUN_003941c0 *a0);
struct O__FUN_003941d8 *FUN_003941d8(struct O__FUN_003941d8 *a0);
struct O__FUN_003941f0 *FUN_003941f0(struct O__FUN_003941f0 *a0);
void FUN_00394208(s32 a0, s32 a1);
void FUN_00394330(struct O__FUN_00394330 *a0, float a1);
float FUN_00394338(char *a0);
void FUN_00394340(struct O__FUN_00394340 *a0, float a1);
void FUN_00394470(void);
void FUN_00394490(void);
void FUN_003944f0(void);
void FUN_00394548(void);
void FUN_00394570(void);
void FUN_00394590(void);
int *FUN_00394648(void);
void FUN_00394728(void);
void FUN_00394748(void);
void FUN_00394768(void);
void FUN_00394788(void);
void FUN_003947a8(void);
void FUN_003947c8(void);
void FUN_003947e8(void);
void FUN_00394808(void);
void FUN_00394880(void);
void FUN_003948a0(void);
void FUN_003948c0(void);
void FUN_003948e0(void);
void FUN_00394900(void);
void FUN_00394920(void);
void FUN_00394948(void);
void FUN_00394b80(void);
void FUN_00394ba0(void);
void FUN_00394bc0(void);
void FUN_00394be0(void);
void FUN_00394c00(void);
void FUN_00394c20(void);
void FUN_00394c40(void);
void FUN_00394c60(void);
struct O__FUN_00394d90 *FUN_00394d90(struct O__FUN_00394d90 *a0);
void FUN_00394da8(void);
void FUN_00394dc8(void);
void FUN_00394e08(void);
void FUN_00394e40(void);
void FUN_00394e78(void);
void FUN_00394eb8(void);
void FUN_00394f08(void);
void FUN_00394f28(void);
void FUN_00394f50(void);
struct O__FUN_00395558 *FUN_00395558(struct O__FUN_00395558 *a0);
struct O__FUN_00395570 *FUN_00395570(struct O__FUN_00395570 *a0);
struct O__FUN_00395588 *FUN_00395588(struct O__FUN_00395588 *a0);
struct O__FUN_003955a0 *FUN_003955a0(struct O__FUN_003955a0 *a0);
struct O__FUN_003955b8 *FUN_003955b8(struct O__FUN_003955b8 *a0);
struct O__FUN_003955d0 *FUN_003955d0(struct O__FUN_003955d0 *a0);
struct O__FUN_003955e8 *FUN_003955e8(struct O__FUN_003955e8 *a0);
struct O__FUN_00395600 *FUN_00395600(struct O__FUN_00395600 *a0);
struct O__FUN_00395618 *FUN_00395618(struct O__FUN_00395618 *a0);
void FUN_00395668(int a0, struct U__FUN_00395668 *a1);
int *FUN_003956d8(void);
int *FUN_00395718(void);
int *FUN_00395758(void);
int *FUN_00395798(void);
int *FUN_003957d8(void);
void FUN_00395870(void);
void FUN_00395890(void);
void FUN_003958b0(void);
void FUN_003958d0(void);
void FUN_003958f8(void);
void FUN_00395918(void);
void FUN_00395938(void);
void FUN_003959b0(void);
void FUN_003959d8(void);
void FUN_00395a08(void);
void FUN_00395a28(void);
void FUN_00395a48(void);
void FUN_00395b50(void);
void FUN_00395b70(void);
void FUN_00395b98(void);
void FUN_00395bb8(void);
void FUN_00397a40(void);
void FUN_00397a60(void);
void FUN_00397a80(void);
void FUN_00397aa0(void);
void FUN_00397ac0(void);
void FUN_00397ae0(void);
void FUN_00397b00(void);
void FUN_00397b20(void);
void FUN_00397b78(void);
void FUN_00397b98(void);
void FUN_00397bb8(void);
void FUN_00397bd8(void);
void FUN_00397bf8(void);
void FUN_00397c18(void);
void FUN_00397c38(void);
void FUN_00397ef8(s32 a0, s32 a1);
void FUN_00397f60(void);
void FUN_00397f88(void);
void FUN_00397fa8(void);
void FUN_00397fd0(void);
void FUN_00397ff0(void);
void FUN_00398010(void);
void FUN_003980d0(void);
void FUN_003980f0(void);
void FUN_00398110(void);
void FUN_00398130(void);
void FUN_00398150(void);
void FUN_00398170(void);
void FUN_00398190(void);
void FUN_003981b0(void);
int *FUN_00398228(void);
int *FUN_003984d0(void);
void FUN_00398b10(s32 a0, s32 a1);
void FUN_00398c60(s32 a0, s32 a1);
void FUN_00398d10(s32 a0, s32 a1);
void FUN_00398dc0(s32 a0, s32 a1);
void FUN_003990c0(void *a0);
char *FUN_00399168(char *a0);
void FUN_00399200(void);
void FUN_00399220(void);
void FUN_00399240(void);
void FUN_00399260(void);
void FUN_00399280(void);
void FUN_003992a0(void);
void FUN_003992c0(void);
void FUN_003992e0(void);
void FUN_00399328(void);
void FUN_00399348(void);
void FUN_00399368(void);
void FUN_00399388(void);
void FUN_003993a8(void);
void FUN_003993c8(void);
void FUN_003993e8(void);
void FUN_00399408(void);
void FUN_00399428(struct O__FUN_00399428 *a0, int a1);
void FUN_00399480(void);
void FUN_003994a0(void);
void FUN_003994c0(void);
void FUN_003994e8(void);
void FUN_00399508(void);
void FUN_00399528(void);
void FUN_00399568(void);
void FUN_00399588(void);
void FUN_003995a8(void);
void FUN_003995c8(void);
void FUN_003995e8(void);
void FUN_00399608(void);
void FUN_00399628(void);
void FUN_00399648(void);
void FUN_00399668(void);
void FUN_00399688(void);
void FUN_003996a8(void);
void FUN_003996c8(void);
void FUN_003996e8(void);
void FUN_00399708(void);
void FUN_00399728(void);
void FUN_00399748(void);
void FUN_00399768(void);
void FUN_00399788(void);
void FUN_003997a8(void);
void FUN_003997c8(void);
void FUN_003997e8(void);
void FUN_00399808(void);
void FUN_00399828(void);
void FUN_00399848(void);
void FUN_00399870(void);
void FUN_00399890(void);
void FUN_003998b0(void);
void FUN_003998d0(void);
void FUN_003998f8(void);
void FUN_00399918(void);
void FUN_00399938(void);
void FUN_00399978(void);
void FUN_00399998(void);
void FUN_003999c0(void);
void FUN_00399a18(void);
void FUN_00399a38(void);
void FUN_00399a58(void);
void FUN_00399a78(void);
void FUN_00399a98(void);
void FUN_00399ab8(void);
void FUN_00399ad8(void);
void FUN_00399af8(void);
void FUN_00399b78(void);
void FUN_00399b98(void);
void FUN_00399bb8(void);
void FUN_00399bd8(void);
void FUN_00399bf8(void);
void FUN_00399c18(void);
void FUN_00399c40(void);
void FUN_00399cc0(void);
void FUN_00399ce0(void);
void FUN_00399d00(void);
void FUN_00399d20(void);
void FUN_00399d40(void);
void FUN_00399d60(void);
void FUN_00399d80(void);
void FUN_00399da0(void);
void FUN_00399dc0(void);
void FUN_00399de0(void);
void FUN_00399e00(void);
void FUN_00399e20(void);
void FUN_00399e40(void);
void FUN_00399e60(void);
void FUN_00399e80(void);
void FUN_0039a510(char *a0, struct V__FUN_0039a510 *a1);
void FUN_0039a550(void);
void FUN_0039a590(void);
void FUN_0039a5c8(void);
void FUN_0039a600(void);
void FUN_0039a640(void);
s32 FUN_0039a790(s32 a0);
void FUN_0039a7f0(void);
void FUN_0039a818(void);
void FUN_0039a848(void);
struct Obj__FUN_0039a9e8 *FUN_0039a9e8(struct Obj__FUN_0039a9e8 *a0);
void FUN_0039aa28(char *a0, int a1);
struct O__FUN_0039ab58 *FUN_0039ab58(struct O__FUN_0039ab58 *a0);
int *FUN_0039b1c0(void);
struct Obj__FUN_0039b200 *FUN_0039b200(struct Obj__FUN_0039b200 *a0);
struct Obj__FUN_0039b218 *FUN_0039b218(struct Obj__FUN_0039b218 *a0);
void FUN_0039b260(void);
void FUN_0039b280(void);
void FUN_0039b2a8(void);
int *FUN_0039b2e8(void);
void FUN_0039b330(s32 *a0, s32 a1);
void FUN_0039b450(void);
void FUN_0039b480(void);
void FUN_0039b4a0(void);
void FUN_0039b628(void);
void FUN_0039b648(void);
void FUN_0039b668(void);
void FUN_0039b688(void);
void FUN_0039b6b0(void);
void FUN_0039b6d0(void);
int *FUN_0039b700(void);
void FUN_0039b928(void);
void FUN_0039b948(void);
void FUN_0039b968(void);
void FUN_0039ba10(void);
int *FUN_0039bbf8(void);
struct Obj__FUN_0039bce8 *FUN_0039bce8(struct Obj__FUN_0039bce8 *a0);
struct Obj__FUN_0039bd20 *FUN_0039bd20(struct Obj__FUN_0039bd20 *a0);
struct Obj__FUN_0039bd58 *FUN_0039bd58(struct Obj__FUN_0039bd58 *a0);
struct Obj__FUN_0039bd90 *FUN_0039bd90(struct Obj__FUN_0039bd90 *a0);
struct Obj__FUN_0039bdc8 *FUN_0039bdc8(struct Obj__FUN_0039bdc8 *a0);
void FUN_0039be10(void);
void FUN_0039be30(void);
void FUN_0039be58(void);
struct Obj__FUN_0039bea8 *FUN_0039bea8(struct Obj__FUN_0039bea8 *a0);
int *FUN_0039bec0(void);
int *FUN_0039bf10(void);
void FUN_0039c600(void);
int *FUN_0039c688(void);
struct Obj__FUN_0039c6c8 *FUN_0039c6c8(struct Obj__FUN_0039c6c8 *a0);
struct Obj__FUN_0039c6e0 *FUN_0039c6e0(struct Obj__FUN_0039c6e0 *a0);
struct Obj__FUN_0039c718 *FUN_0039c718(struct Obj__FUN_0039c718 *a0);
struct Obj__FUN_0039c750 *FUN_0039c750(struct Obj__FUN_0039c750 *a0);
struct Obj__FUN_0039c788 *FUN_0039c788(struct Obj__FUN_0039c788 *a0);
struct Obj__FUN_0039c7c0 *FUN_0039c7c0(struct Obj__FUN_0039c7c0 *a0);
void FUN_0039c808(void);
void FUN_0039c828(void);
void FUN_0039c850(void);
int *FUN_0039c890(void);
void FUN_0039cae0(void);
void FUN_0039cb00(void);
void FUN_0039cb20(void);
void FUN_0039cb40(void);
void FUN_0039cb68(void);
void FUN_0039cb90(void);
void FUN_0039cbb0(void);
void FUN_0039cbd0(void);
void FUN_0039cbf0(void);
void FUN_0039cc10(void);
void FUN_0039cc38(void);
int *FUN_0039d120(void);
int FUN_0039d398(void);
void FUN_0039d3f0(void);
void FUN_0039d460(void);
void FUN_0039d4d0(void);
void FUN_0039d540(void);
void FUN_0039d5b0(void);
void FUN_0039d6b8(void);
void FUN_0039d840(s32 a0, s32 a1);
void FUN_0039eb70(void);
void FUN_0039eb90(void);
void FUN_0039ebb8(void);
struct O__FUN_0039eca0 *FUN_0039eca0(struct O__FUN_0039eca0 *a0);
void FUN_0039ecf0(void);
struct O__FUN_0039ed68 *FUN_0039ed68(struct O__FUN_0039ed68 *a0);
void FUN_0039f420(void);
void FUN_0039f440(void);
void FUN_0039f460(void);
void FUN_0039f480(void);
void FUN_0039f4a0(void);
void FUN_0039f4c0(void);
void FUN_0039f4e0(void);
void FUN_0039f500(void);
void FUN_0039f520(void);
void FUN_0039f540(void);
void FUN_0039f560(void);
void FUN_0039f580(void);
void FUN_0039f5a0(void);
void FUN_0039f5c0(void);
void FUN_0039f5e0(void);
void FUN_0039f600(void);
void FUN_0039f620(void);
void FUN_0039f640(void);
void FUN_0039f660(void);
void FUN_0039f680(void);
void FUN_0039f6a0(void);
void FUN_0039f6c0(void);
void FUN_0039f6e0(void);
void FUN_0039f700(void);
void FUN_0039f720(void);
void FUN_0039f740(void);
void FUN_0039f760(void);
void FUN_0039f780(void);
void FUN_0039f7a0(void);
void FUN_0039f7c0(void);
void FUN_0039f7e0(void);
void FUN_0039f800(void);
void FUN_0039f820(void);
void FUN_0039f840(void);
void FUN_0039f860(void);
void FUN_0039f880(void);
void FUN_0039f8a0(void);
void FUN_0039f8c0(void);
void FUN_0039f8e0(void);
void FUN_0039f900(void);
void FUN_0039f920(void);
void FUN_0039f940(void);
void FUN_0039f960(void);
void FUN_0039f980(void);
void FUN_0039f9a0(void);
void FUN_0039f9c0(void);
void FUN_0039f9e0(void);
void FUN_0039fa00(void);
void FUN_0039fa20(void);
void FUN_0039fa40(void);
void FUN_0039fa60(void);
void FUN_0039fa80(void);
void FUN_0039faa0(void);
void FUN_0039fac0(void);
void FUN_0039fae0(void);
int *FUN_0039fbd0(void);
void FUN_0039fc10(struct O__FUN_0039fc10 *a0, int a1);
s32 FUN_0039fda8(s32 a0);
s32 FUN_0039fde0(s32 a0);
s32 FUN_0039fe68(s32 a0);
void FlushCache(int);
void func_00100518(void);
int func_00100BA0(void);
int func_00100BB0(void *a0, struct Arg__func_00100BB0 *a1);
int func_00100D80(void);
int func_00100DE0(void);
int func_00100DE8(void);
int func_00100DF0(void);
int func_00100DF8(void);
int func_00100F38(void);
int func_00101538(void);
int func_00101540(void *a0, struct Args__func_00101540 *a1);
int func_00101810(void);
int func_00101818(void);
int func_00101820(void);
int func_00101828(void);
int func_00101830(void);
int func_00101838(void);
int func_00101840(void);
int func_00101848(void);
int func_00101850(void);
int func_00101858(void);
int func_00101860(void);
int func_00101868(void);
int func_00101870(void);
int func_00101878(void);
int func_001018D0(void);
int func_001019F0(void);
int func_00101A00(void);
int func_00101A08(void);
int func_00101A10(void);
int func_00101AD8(void);
int func_00101E10(void);
int func_00101E18(void);
int func_00101E20(void);
int func_00102098(void);
int func_001020A0(void);
int func_00102168(void);
int func_00102298(void);
int func_001022A0(void);
int func_001022A8(void *a0, struct Arg__func_001022A8 *a1);
void func_001023B8(void);
int func_00102B78(void);
int func_00102C08(void);
int func_00102C10(void);
int func_00102C18(void);
int func_00102C20(void);
int func_00102C88(void);
int func_00102C90(void);
int func_00102C98(void);
int func_00102CA0(void);
int func_00102CA8(void);
int func_00102CE0(void);
int func_00102CE8(void);
int func_00102D20(void);
int func_00102D28(void);
unsigned int func_00102DF0(void);
int func_00102ED0(void);
int func_00102F18(void);
int func_00102F20(void *a0, struct Arg__func_00102F20 *a1);
int func_00102FD0(void);
int func_00103018(void);
int func_00103220(void);
int func_00103568(void *a0, struct Arg__func_00103568 *a1);
int func_001036C8(void);
int func_001036D0(void);
int func_001036D8(void);
int func_00103728(void *a0, struct Arg__func_00103728 *a1);
int func_00103738(void);
int func_00103820(void);
int func_00111AC0(struct Obj__func_00111AC0 *a0, char *a1);
void func_00115218(void);
int func_0011BA38(char *a0, char *a1);
void func_0011DAB0(int a0, struct Obj__func_0011DAB0 *a1);
void func_0011E030(void);
void func_00121390(void);
int func_00121F80(void);
void func_00123E68(void);
void func_00124108(void);
void func_001255B0(void);
void func_00129488(void);
void func_0012AF58(void);
void func_0012B7E0(void);
void func_0012BD08(struct A__func_0012BD08 *a0, struct B__func_0012BD08 *a1);
void func_0012C1E8(void);
void func_0012CAF0(void);
void func_0012D380(void);
void func_0012D750(void);
int func_0012E1B0(void);
void func_0012E1B8(struct A__func_0012E1B8 *a0, struct B__func_0012E1B8 *a1);
void func_0012E2E8(struct Obj__func_0012E2E8 *a0);
void func_00136790(void);
int func_00136798(void);
void func_0013A2D8(void);
int func_0013BDE0(void);
int func_0013BFA8(void);
int func_0013CB10(void);
int func_0013D938(void);
void func_0013E158(void);
int func_0013F7A0(struct Obj__func_0013F7A0 *a0);
int func_0013F7B0(struct Obj__func_0013F7B0 *a0);
int func_0013F7C0(struct Obj__func_0013F7C0 *a0);
int func_0013F7D0(struct Obj__func_0013F7D0 *a0);
int func_0013F7E0(struct Obj__func_0013F7E0 *a0);
int func_0013F7F0(struct Obj__func_0013F7F0 *a0, struct Obj__func_0013F7F0 *a1);
void func_0013F800(char *a0, struct Target__func_0013F800 *a1);
int func_0014FEC0(int a0, int *a1);
void func_0015B970(struct Obj__func_0015B970 *a0, int a1);
int func_0015E750(struct Key__func_0015E750 *a0);
void func_00167EC8(void);
void func_00169DD0(void);
char *func_0016BCD0(char *a0);
int func_0016CD58(char *a0, int a1, int a2);
int func_0016CD90(char *a0, int a1);
int func_0016E958(char *a0, int a1);
void func_00171D88(void);
void func_0017C2A0(void);
void func_0017CB50(char *a0, int a1);
int func_00181AC0(unsigned char *a0, unsigned char *a1);
void func_00188958(void);
void func_00188960(void);
void func_00188968(void);
void func_00188970(void);
int func_00188978(void);
void func_00188988(void);
int func_00188990(void);
int func_00188998(void);
int func_001889C8(void);
void func_001889D0(void);
int func_00188F58(struct Obj__func_00188F58 *a0);
void func_00189238(struct Obj__func_00189238 *a0, int a1);
int func_00189270(struct Obj__func_00189270 *a0);
int func_00189278(struct Obj__func_00189278 *a0);
void func_00189280(struct Obj__func_00189280 *a0, int a1);
void func_00189288(struct Obj__func_00189288 *a0, int a1);
void func_0019CA30(struct O__func_0019CA30 *a0, int a1);
char *func_0019CD60(char *a0);
int func_0019CD68(struct O__func_0019CD68 *a0);
char *func_0019CF38(void);
void func_001A7588(void *a0, s32 a1);
char *func_001A84C0(char *a0, unsigned int a1);
void func_001B36E8(void);
void func_001B3AF0(struct O__func_001B3AF0 *a0, int a1);
int func_001B6B90(float *a0);
void func_001C7738(void);
void func_001CC720(struct O__func_001CC720 *a0, float a1);
float func_001CC740(struct O__func_001CC740 *a0);
float func_001CC790(struct O__func_001CC790 *a0);
int func_001D10E8(Obj__func_001D10E8 *a0, int a1);
int func_001D2188(int a0, int a1);
int func_001D3E08(int a0, int a1);
int func_001D5030(void);
int func_001D5828(int a0, int a1);
int func_001D6598(int a0, int a1);
int func_001D7C68(int a0, int a1);
int func_001D9200(int a0, int a1);
int func_001D9650(int a0, int a1);
int func_001DA0B0(int a0, int a1);
void func_001DA158(struct O__func_001DA158 *a0);
int func_001DBC48(int a0, int a1);
void func_001DC638(struct O__func_001DC638 *a0);
int func_001DD468(int a0, int a1);
void func_001DDB50(void);
int func_001DDB80(int a0, int a1);
int func_001DDC28(struct O__func_001DDC28 *a0, int a1);
void func_001E02E0(char *a0);
int func_001E2888(int *a0, int *a1);
void func_001E31D0(struct O__func_001E31D0 *a0, int a1);
int func_001E3690(struct O__func_001E3690 *a0);
int func_001E5D48(struct O__func_001E5D48 *a0, int a1);
void func_001E6460(void);
void func_001E6EB8(void);
void func_001E6EC0(struct A__func_001E6EC0 *a0, struct B__func_001E6EC0 *a1);
void func_001E7308(void);
void func_001E7418(void);
void func_001E7420(void);
void func_001EAA68(struct A__func_001EAA68 *a0, struct B__func_001EAA68 *a1);
void func_001EC908(struct A__func_001EC908 *a0, struct B__func_001EC908 *a1);
void func_001ECBF0(void);
void func_001ECE28(void);
void func_001EE740(struct A__func_001EE740 *a0, struct B__func_001EE740 *a1);
void func_001F0F00(void);
void func_001F0F08(void);
void func_001F1340(void);
void func_001F1430(void);
void func_001F1438(void);
void func_001F31C8(void);
void func_001F31D0(void);
void func_001F31D8(struct A__func_001F31D8 *a0, struct B__func_001F31D8 *a1);
void func_001F38C0(struct A__func_001F38C0 *a0, struct B__func_001F38C0 *a1);
void func_001F3BD8(void);
void func_001F91A8(void);
void func_001FB448(void);
void func_001FDC40(void);
void func_00203190(void);
void func_00203858(void);
void func_00204D10(void);
void func_00207FB0(void);
void func_0020DD28(void);
void func_0020EF10(void);
void func_002178C8(void);
void func_00219CB0(void);
void func_0021ACF8(void);
void func_0021BDF0(void);
void func_0021DB70(void);
void func_0021E650(void);
void func_0021EC58(void);
void func_0021F1F0(void);
void func_00221758(void);
void func_00223B50(void);
void func_002266B0(void);
void func_00226B40(void);
void func_00228990(void);
void func_0022A2B8(void);
void func_0022A9F0(void);
void func_0022F190(void);
void func_0022F5C8(void);
void func_0022FE18(void);
void func_002340D0(void);
void func_00239B68(void);
void func_0023B500(void);
void func_0023C8B0(void);
void func_0023D4A8(void);
void func_0023F098(void);
void func_0023FAE0(void);
void func_00240818(void);
void func_00242C30(void);
void func_00243AF0(void);
void func_00244368(void);
void func_00245320(void);
void func_00246608(void);
void func_00246AF8(void);
void func_00247E20(void);
void func_0024A3B8(void);
void func_0024CA10(void);
void func_00252088(void);
int func_00263C58(void);
int func_00263C60(void);
int func_00263C68(void);
int func_00263C70(void);
void func_00264C28(void);
void func_00266058(struct O__func_00266058 *a0);
void func_00266090(struct O__func_00266090 *a0);
void func_00266168(void);
void func_00266170(void);
int func_00266178(void);
void func_00266200(struct O__func_00266200 *a0);
int func_00266920(struct O__func_00266920 *a0);
void func_00266928(void);
s32 func_00266A70(void *a0);
int func_00266B30(struct O__func_00266B30 *a0);
void func_00266C68(struct O__func_00266C68 *a0);
void func_002674C0(struct O__func_002674C0 *a0, int a1);
int func_002674D0(struct O__func_002674D0 *a0);
void func_00267D78(struct O__func_00267D78 *a0);
void func_002682E8(struct O__func_002682E8 *a0, int a1);
int func_002682F8(struct O__func_002682F8 *a0);
int func_0026A5A8(void);
int func_0026A5B0(void);
int func_0026F728(void);
int func_00273EB8(char *a0);
int func_00273EC8(struct O__func_00273EC8 *a0);
char *func_00273ED0(struct O__func_00273ED0 *a0);
void func_00273FA0(void);
void func_00273FA8(void);
void func_00273FB0(void);
void func_00273FB8(void);
void func_00273FC0(void);
int func_00273FC8(void);
void func_00274480(void *a0, s16 a1);
void func_00275E18(int a0, int a1, struct V__func_00275E18 *a2);
void func_00276C78(void);
void func_00276DB0(void);
f32 func_00276DC0(void *a0);
void func_00276DC8(struct O__func_00276DC8 *a0, int a1);
int func_00276DE0(void);
void func_00276E48(void);
void func_00278368(void);
int func_00278370(void);
void func_00278378(void);
struct O__func_00278380 *func_00278380(struct O__func_00278380 *a0);
void func_00278398(void);
void func_002783A0(void);
int func_002783A8(void);
int func_00278418(void);
void func_00278420(void);
void func_00278428(void);
struct Obj__func_00278430 *func_00278430(struct Obj__func_00278430 *a0);
void func_00278448(void);
float func_00278450(void);
void func_00278460(void);
float func_00278468(void);
void func_00278488(void);
int func_00278490(void);
void func_00278498(void);
void func_00278508(void);
void func_00278510(void);
int func_00278518(void);
void func_00278520(void);
char *func_00278528(void);
void func_00278538(void);
void func_00278540(void);
int func_00278548(void);
int func_00278550(void);
void func_002785C0(void);
char *func_002785C8(void);
void func_002785D8(void);
void func_002785E0(void);
void func_002785E8(void);
int func_002785F0(void);
void func_002785F8(void);
int func_00278600(void);
void func_00278608(void);
void func_00278610(void);
void func_00278618(void);
void func_00278688(void);
void func_00278690(void);
void func_00278698(void);
void func_002786A0(void);
float func_002786A8(void);
int func_002786B8(void);
int func_002786C0(void);
struct Obj__func_002786C8 *func_002786C8(struct Obj__func_002786C8 *a0);
int func_002786E0(void);
int func_002786E8(void);
char *func_002786F0(void);
void func_00278768(void);
float func_00278770(void);
void func_00278780(void);
float func_00278788(void);
void func_00278798(void);
int func_002787A0(void);
void func_002787A8(void);
float func_002787B0(void);
void func_002787C0(void);
char *func_002787C8(void);
void func_002787D8(void);
float func_002787E0(void);
void func_002787F0(void);
float func_002787F8(void);
void func_00278808(void);
float func_00278810(void);
void func_00278820(void);
int func_00278828(void);
void func_00278830(void);
int func_00278838(void);
void func_00278840(void);
void func_002788B0(void);
void func_002788B8(void);
int func_002788C0(void);
void func_002788C8(void);
char *func_002788D0(void);
void func_002788E0(void);
char *func_002788E8(void);
char *func_002788F8(void);
void func_00278908(void);
int func_00278910(void);
void func_00278918(void);
int func_00278920(void);
void func_00278928(void);
int func_00278930(void);
void func_00278938(void);
int func_00278940(void);
void func_002789B0(void);
void func_002789B8(void);
void func_002789C0(void);
void func_002789C8(void);
int func_002789D0(void);
int func_002789D8(void);
void func_002789E0(void);
int func_002789E8(void);
void func_002789F0(void);
char *func_002789F8(void);
int func_00278A08(void);
int func_00278A10(void);
void func_00278A18(void);
void func_00278A20(void);
char *func_00278A28(void);
void func_00278AA0(void);
void func_00278AA8(void);
void func_00278AB0(void);
char *func_00278AB8(void);
char *func_00278AC8(void);
void func_00278AD8(void);
int func_00278AE0(void);
void func_00278AE8(void);
int func_00278AF0(void);
void func_00278AF8(void);
void func_00278B68(void);
void func_00278B70(void);
void func_00278B78(void);
void func_00278B80(void);
void func_00278B88(void);
int func_00278B90(void);
char *func_00278B98(void);
char *func_00278BA8(void);
char *func_00278BB8(void);
char *func_00278BC8(void);
char *func_00278BD8(void);
char *func_00278BE8(void);
char *func_00278BF8(void);
char *func_00278C70(void);
void func_00278C80(void);
int func_00278C88(void);
void func_00278C90(void);
void func_00278C98(void);
int func_00278CA0(void);
void func_00278CA8(void);
int func_00278CB0(void);
void func_00278CB8(void);
int func_00278CC0(void);
void func_00278D30(void);
int func_00278D38(void);
void func_00278D40(void);
int func_00278D48(void);
void func_00278D50(void);
int func_00278D58(void);
void func_00278D60(void);
int func_00278D68(void);
void func_00278D70(void);
int func_00278D78(void);
void func_00278D80(void);
int func_00278D88(void);
void func_00278D90(void);
int func_00278D98(void);
void func_00278DA0(void);
float func_00278DA8(void);
void func_00278DB8(void);
float func_00278DC0(void);
void func_00278DD0(void);
void func_00278E40(void);
float func_00278E48(void);
void func_00278E58(void);
int func_00278E60(void);
void func_00278E68(void);
int func_00278E70(void);
void func_00278E78(void);
float func_00278E80(void);
void func_00278E90(void);
float func_00278E98(void);
void func_00278EA8(void);
int func_00278EB0(void);
void func_00278EB8(void);
struct P__func_00278EC0 *func_00278EC0(struct P__func_00278EC0 *a0);
int func_00278F38(void);
int func_00278F40(void);
int func_00278F48(void);
int func_00278F50(void);
int func_00278F58(void);
void func_00278F60(void);
int func_00278F68(void);
void func_00278F70(void);
void func_00278F78(void);
void func_00278F80(void);
float func_00278F88(void);
void func_00278F98(void);
void func_0027E178(void);
void func_0027E180(void);
void func_0027E188(void);
void func_00283068(void);
void func_00283698(void);
void func_00283718(void);
void func_00283ED8(void);
void func_00285088(void);
void func_00285978(void);
void func_00285BE0(void);
void func_00285C70(void);
void func_00286068(void);
void func_002891C8(void);
void func_00289450(void);
void func_0028B2A8(void);
void func_0028B2B0(void);
void func_0028B668(void);
void func_0028C260(void);
void func_0028C5F0(void);
void func_0028D740(void);
void func_0028DEB8(void);
void func_0028ECB8(void);
void func_0028F7D8(void);
void func_00290298(void);
void func_00290830(void);
void func_00290898(struct Obj__func_00290898 *a0);
void func_00290A10(void);
void func_00291BE0(void);
void func_00291F50(void);
void func_00293078(void);
void func_00293080(void);
void func_002930E0(void);
void func_00293388(void);
void func_00293390(void);
void func_002934E0(void);
void func_00293738(void);
void func_00293740(struct Obj__func_00293740 *a0);
void func_00293840(void);
void func_00293AA0(void);
void func_00293C30(void);
void func_00296338(void);
int func_002A00C0(void);
void func_002A00C8(void);
int func_002A00D0(void);
int func_002A00D8(void);
int func_002A6B90(void *a0, char *a1);
void func_002A7170(void);
int func_002A7D90(struct Obj__func_002A7D90 *a0, int *a1);
void func_002A8300(void);
void func_002A85F0(void);
void func_002A8E90(void);
int func_002ABA60(struct O__func_002ABA60 *a0);
void func_002AD368(void);
int func_002AD930(void);
void func_002B09F8(void);
int func_002B4220(void);
void func_002B50A0(void);
void func_002B5410(struct O__func_002B5410 *a0, int a1);
void func_002B6B98(void);
int func_002B6BA0(void);
float func_002B7B00(struct O__func_002B7B00 *a0);
unsigned char func_002B7B10(struct O__func_002B7B10 *a0);
void func_002B7B18(struct O__func_002B7B18 *a0, int a1);
char *func_002B8768(void *a0);
int func_002B9630(struct O__func_002B9630 *a0);
void func_002B9660(struct Obj__func_002B9660 *a0, int a1);
int func_002B9668(struct O__func_002B9668 *a0);
int func_002B9F20(struct O__func_002B9F20 *a0, unsigned short a1);
int func_002BA008(struct O__func_002BA008 *a0);
char *func_002BA010(void *a0);
void func_002BA0D8(struct O__func_002BA0D8 *a0);
float func_002BA120(struct S__func_002BA120 *a0);
void func_002BA160(struct S__func_002BA160 *a0, float a1);
unsigned short func_002BA170(struct O__func_002BA170 *a0);
void func_002BA178(struct O__func_002BA178 *a0, int a1);
void func_002BA198(struct S__func_002BA198 *a0, float a1);
void func_002BA1B0(char *a0, char *a1);
float func_002BA1D0(struct S__func_002BA1D0 *a0);
void func_002BA208(struct S__func_002BA208 *a0, float a1);
float func_002BA228(struct S__func_002BA228 *a0);
void func_002BA248(struct S__func_002BA248 *a0, float a1);
void func_002BA288(struct S__func_002BA288 *a0, float a1);
char func_002BA2A8(struct O__func_002BA2A8 *a0);
void func_002BA2B0(struct O__func_002BA2B0 *a0, int a1);
char func_002BA2B8(struct O__func_002BA2B8 *a0);
void func_002BA2C0(struct O__func_002BA2C0 *a0, int a1);
int func_002BA9D8(struct O__func_002BA9D8 *a0);
unsigned char func_002BAA28(struct O__func_002BAA28 *a0);
void func_002BAA30(struct O__func_002BAA30 *a0, int a1);
unsigned short func_002BAA38(struct O__func_002BAA38 *a0);
void func_002BAA40(struct O__func_002BAA40 *a0, unsigned short a1);
unsigned short func_002BAA70(struct O__func_002BAA70 *a0);
int func_002BCF08(struct O__func_002BCF08 *a0);
void func_002BCF88(void);
void func_002BCF90(void);
void func_002BCF98(void);
void func_002BCFA0(void);
int func_002BCFA8(void);
void func_002BCFB0(void);
int func_002BCFB8(void);
void func_002BCFC0(void);
int func_002BCFC8(void);
char *func_002BCFD0(void);
int func_002BCFE0(void);
int func_002BCFE8(void);
int func_002BD070(struct O__func_002BD070 *a0);
unsigned short func_002BD798(struct O__func_002BD798 *a0);
unsigned short func_002BD7A0(struct O__func_002BD7A0 *a0);
void func_002BD7A8(struct O__func_002BD7A8 *a0, int a1);
void func_002BD7B0(struct O__func_002BD7B0 *a0, int a1);
void func_002BD908(struct O__func_002BD908 *a0);
void func_002BF0D0(struct O__func_002BF0D0 *a0, int a1);
int func_002BF0E0(struct O__func_002BF0E0 *a0);
char *func_002BF0F8(struct O__func_002BF0F8 *a0);
char *func_002BF118(void *a0);
char *func_002BF120(void *a0);
char *func_002BF128(void *a0);
void func_002BF1F8(void);
void func_002BF200(void);
void func_002BF208(void);
void func_002BF210(void);
void func_002BF218(struct O__func_002BF218 *a0, int a1);
int func_002BF220(struct O__func_002BF220 *a0);
void func_002BF2E8(void);
void func_002BF358(void);
void func_002BF360(void);
void func_002BF368(void);
int func_002BF370(void);
void func_002BF408(struct O__func_002BF408 *a0);
int func_002BF4A8(struct Obj_func_002BF4A8__func_002BF4A8 *a0);
int func_002BF4F8(struct Obj_func_002BF4F8__func_002BF4F8 *a0);
void func_002BF500(struct S__func_002BF500 *a0, int a1);
float func_002BF528(struct S__func_002BF528 *a0);
char *func_002BF6F0(char *a0);
void func_002BF798(struct S__func_002BF798 *a0, int a1);
void func_002BF948(struct S__func_002BF948 *a0, int a1);
int func_002BF950(struct Obj_func_002BF950__func_002BF950 *a0);
void func_002BFA68(struct S__func_002BFA68 *a0);
void func_002C09B8(char *a0, int a1);
void func_002C09E0(char *a0, int a1);
void func_002C1478(void);
int func_002C57A8(struct S__func_002C57A8 *a0, int a1);
void func_002E0510(void);
void func_002E11A0(void);
int func_002E77A8(struct S__func_002E77A8 *a0, int a1);
int func_002F2F68(struct S__func_002F2F68 *a0, int a1);
void func_002F61A8(void);
int func_002F61B0(void);
int func_002FAB68(void);
void func_002FB6B0(void);
void func_002FB6B8(void);
void func_002FB768(void);
void func_002FC008(void);
void func_002FC010(void);
void func_002FC948(struct S__func_002FC948 *a0);
void func_002FD018(struct S__func_002FD018 *a0);
void func_002FDB60(void);
void func_002FE710(void);
void func_00303668(void);
void func_00303EF8(void);
int func_00305A10(void);
void func_00308360(void);
void func_003086D0(void);
void func_00308808(void);
void func_00308CF8(void);
void func_00309468(void);
int func_0030A800(void);
void func_0030BF38(void);
void func_0030C020(void);
void func_0030CDF0(void);
void func_0030CDF8(void);
int func_0030CE00(void);
void func_0030D560(void);
void func_0030E588(void);
void func_0030E680(void);
void func_0030E710(void);
void func_0030E718(void);
void func_0030E720(void);
void func_0030EA10(void);
void func_0030EAD8(void);
void func_0030F3D8(void);
void func_0030F3E0(void);
void func_0030F3E8(void);
int func_00313910(void);
void func_00318488(void);
int func_00318490(void);
void func_00319DC8(void);
int func_0031E580(int a0, float *a1);
void func_003220C0(void);
int func_00322C08(void);
int func_003263D8(int a0, float *a1);
int func_003263F0(int a0, float *a1);
int func_00326408(int a0, float *a1);
int func_00326420(int a0, float *a1);
int func_00326580(int a0, float *a1);
int func_003268F8(int a0, float *a1);
void func_00326FB0(void);
void func_00327B18(int a0, int *a1, int *a2);
void func_0033B9D0(struct O__func_0033B9D0 *a0, int a1);
void func_0033BFA0(struct O__func_0033BFA0 *a0, float a1, float a2);
void func_0033C0A0(void);
void func_0033D060(void);
void func_0033F610(void);
struct O__func_003460C8 *func_003460C8(struct O__func_003460C8 *a0);
struct O__func_00346160 *func_00346160(struct O__func_00346160 *a0);
int func_003461E8(char *a0);
void func_00346FD0(void);
void func_00347040(void);
short func_00347488(char *a0);
struct O__func_00348610 *func_00348610(struct O__func_00348610 *a0);
struct O__func_003486A8 *func_003486A8(struct O__func_003486A8 *a0);
void func_0035FA10(void);
void func_0035FA18(void);
void func_0035FA20(void);
void func_0035FA28(void);
void func_0035FA30(void);
int func_00364668(void);
int func_00364670(void);
int func_00364678(void);
int func_00375D48(void);
void func_00380C48(void);
char *func_00381108(char *a0);
void func_00383830(void);
int func_00383838(void);
int func_00383840(void);
int func_00383848(void);
int func_00383850(void);
int func_00383858(void);
int func_00383860(void);
int func_00383868(void);
int func_00383870(void);
int func_00383878(void);
int func_00383880(void);
int func_00383888(void);
int func_00383890(void);
int func_00383898(void);
int func_003838A0(void);
int func_003838A8(void);
void func_003838C0(void);
void func_003838C8(void);
void func_00383928(void);
int func_00383930(void);
void func_00383938(void);
void func_00383940(void);
int func_00383948(void);
void func_00383950(void);
void func_00383958(void);
void func_00383960(void);
int func_00383968(void);
void func_00383970(void);
void func_00383978(void);
void func_00383988(void);
void func_00383990(void);
void func_00383998(void);
void func_003839A0(void);
void func_003839A8(void);
void func_003839B0(void);
void func_003839B8(void);
void func_003839C0(void);
int func_003839C8(void);
int func_003839D0(void);
void func_003839D8(void);
void func_003839E0(void);
void func_003839E8(void);
int func_003839F0(void);
void func_003839F8(void);
void func_00383A00(void);
void func_00383A08(void);
void func_00383A10(void);
int func_00383A18(char *a0);
int func_00383A20(struct Key__func_00383A20 *a0);
void func_00383A28(void);
void func_00383A30(void);
void func_00383A38(void);
void func_00383A40(void);
void func_00383AB0(void);
void func_00383AB8(void);
void func_00383AC0(void);
void func_00383AC8(void);
void func_00383B18(void);
void func_00383B20(void);
void func_00383B28(void);
void func_00383B88(void);
void func_00383B90(void);
void func_00383B98(void);
void func_00383BF8(void);
void func_00383C00(void);
void func_00383C60(void);
void func_00383C68(void);
void func_00383CC8(void);
void func_00383CD0(void);
void func_00383CD8(void);
void func_00383CE8(char *a0, int a1);
void func_00383D40(void);
void func_00383D48(void);
void func_00383DA8(void);
void func_00383E08(void);
int func_00383E10(void);
void func_00383E18(void);
void func_00383E20(void);
void func_00383E28(void);
void func_00383E30(void);
void func_00383E38(void);
void func_00383E40(void);
void func_00383E48(void);
void func_00383E50(void);
void func_00383E58(void);
void func_00383E60(void);
void func_00383E68(void);
void func_00383E70(void);
void func_00383E78(void);
void func_00383E80(void);
void func_00383E88(void);
void func_00383E90(void);
void func_00383E98(void);
void func_00383EA0(void);
void func_00383EA8(void);
int func_00383EB0(struct O__func_00383EB0 *a0);
int func_00383EB8(struct O__func_00383EB8 *a0);
void func_00383EC0(struct O__func_00383EC0 *a0, int a1);
void func_00383EC8(struct O__func_00383EC8 *a0, int a1);
void func_00383ED0(struct O__func_00383ED0 *a0);
void func_00383EE0(struct Obj__func_00383EE0 *a0, float a1);
float func_00383EE8(struct O__func_00383EE8 *a0);
void func_00383EF0(struct O__func_00383EF0 *a0);
int func_00383F00(struct O__func_00383F00 *a0);
int func_00383F08(struct O__func_00383F08 *a0);
void func_00383F10(struct O__func_00383F10 *a0, int a1);
void func_00383F18(struct O__func_00383F18 *a0, int a1);
void func_00383F20(struct O__func_00383F20 *a0, int a1);
void func_00383F28(struct O__func_00383F28 *a0);
float func_00383F38(struct O__func_00383F38 *a0);
void func_00383F40(struct O__func_00383F40 *a0, float a1);
float func_00383F48(struct O__func_00383F48 *a0);
void func_00383F50(struct O__func_00383F50 *a0);
void func_00383F60(void);
void func_00383F68(void);
void func_00383F70(void);
void func_00383F78(void);
void func_00383F80(void);
void func_00383F88(void);
void func_00383F90(void);
void func_00383FA0(void);
void func_00383FA8(void);
void func_00383FB0(void);
void func_00383FC0(void);
void func_00383FC8(void);
void func_00383FD0(void);
void func_00383FE0(void);
void func_00383FE8(void);
void func_00383FF0(void);
void func_00384000(void);
void func_00384008(void);
void func_00384010(void);
void func_00384020(void);
void func_00384028(void);
void func_00384038(void);
void func_00384040(void);
void func_00384048(void);
void func_00384058(void);
void func_00384060(void);
void func_00384068(void);
void func_00384078(void);
void func_00384080(void);
void func_00384088(void);
void func_00384090(void);
void func_003840A8(void);
void func_003840B0(void);
void func_003840C8(void);
void func_003840D0(void);
void func_003840D8(void);
void func_003840F0(void);
void func_003840F8(void);
void func_00384160(void);
void func_00384168(void);
void func_00384170(void);
void func_00384178(void);
void func_00384180(void);
void func_00384188(void);
void func_003841A0(void);
void func_003841A8(void);
void func_00384208(void);
int func_00384210(void);
void func_00384218(void);
void func_00384220(void);
void func_00384228(void);
void func_00384230(void);
void func_00384238(void);
void func_00384240(void);
void func_00384248(void);
void func_00384250(void);
void func_00384258(void);
void func_00384260(void);
void func_00384268(void);
void func_00384280(void);
void func_00384288(void);
void func_00384290(void);
void func_00384298(void);
void func_003842A0(void);
void func_003842A8(void);
void func_003842B0(void);
void func_00384318(void);
void func_00384320(void);
void func_00384328(void);
void func_00384388(void);
void func_00384390(void);
void func_00384398(void);
void func_003843A0(void);
void func_00384400(void);
void func_00384408(void);
void func_00384410(void);
void func_00384418(void);
void func_00384420(void);
void func_00384428(void);
void func_00384430(void);
void func_00384438(void);
void func_00384440(void);
void func_00384448(void);
void func_00384450(void);
void func_00384458(void);
void func_00384460(void);
void func_00384468(void);
void func_00384470(void);
void func_00384478(void);
void func_00384480(void);
void func_00384488(void);
int func_00384490(void);
void func_00384498(void);
void func_003844A0(void);
void func_003844A8(void);
int func_003844B0(void);
void func_003844B8(void);
void func_003844C0(void);
void func_003844C8(void);
void func_003844D0(void);
void func_003844D8(void);
int func_003844E0(void);
void func_003844E8(void);
void func_003844F0(void);
void func_003844F8(void);
int func_00384500(void);
void func_00384508(void);
void func_00384510(void);
void func_00384518(void);
void func_00384520(void);
void func_00384528(void);
void func_00384530(void);
void func_00384538(void);
void func_00384540(void);
int func_00384548(void);
void func_00384550(void);
void func_00384558(void);
void func_003845B8(void);
void func_003845C0(void);
void func_003845C8(void);
void func_003845D0(void);
void func_003845D8(void);
void func_003845E0(void);
void func_003845E8(void);
void func_003845F0(void);
void func_003845F8(void);
void func_00384600(void);
void func_00384608(void);
void func_00384610(void);
int func_00384618(void);
void func_00384620(void);
void func_00384628(void);
void func_00384630(void);
void func_00384638(void);
void func_00384A98(void);
int func_00386A30(char *a0);
int func_00386A38(char *a0, int a1);
void func_00386A48(char *a0, int a1);
int func_00386A68(char *a0);
void func_00386A78(void);
char *func_00386A98(void);
int func_00386AA8(void);
int func_00386AB0(void);
int func_00386AB8(void);
void func_00386AC8(void);
char *func_00386AE8(void);
int func_00386AF8(void);
int func_00386B00(void);
int func_00386B08(void);
char *func_00386B18(void);
int func_00386B28(void);
int func_00386B30(void);
char *func_00386B38(char *a0);
int func_00386B70(void);
int func_00386B78(void);
char *func_00386B80(char *a0);
int func_00386BB8(void);
int func_00386BC0(void);
int func_00386BC8(void);
void func_003873D8(void);
char *func_00387420(char *a0);
void func_003883A0(struct Obj__func_003883A0 *a0, int a1);
int func_003883B0(void);
void func_003883B8(void);
void func_003883C0(void);
void func_003883C8(void);
short func_00388878(char *a0);
float func_00388880(char *a0);
float func_00388888(char *a0);
void func_00388890(char *a0, float a1);
float func_00388898(struct O__func_00388898 *a0);
float func_003888A0(void);
void func_003888B0(void);
int func_003888C8(void);
int func_0038AC60(char *a0);
int func_0038AC68(struct O__func_0038AC68 *a0);
int func_0038AD50(void);
int func_0038AD58(struct Obj__func_0038AD58 *a0, int a1);
int func_0038AD70(void);
int func_0038AD78(void);
void func_0038ADA8(void);
int func_0038C970(struct Obj__func_0038C970 *a0, struct Obj__func_0038C970 *a1);
void func_0038C988(struct O__func_0038C988 *a0, struct O__func_0038C988 *a1);
void func_0038CA40(struct O__func_0038CA40 *a0, struct O__func_0038CA40 *a1);
void func_0038CAC8(struct O__func_0038CAC8 *a0, struct O__func_0038CAC8 *a1);
void func_0038CAD8(struct O__func_0038CAD8 *a0);
float func_0038CAE0(struct O__func_0038CAE0 *a0);
void func_0038CAE8(struct O__func_0038CAE8 *a0, float a1);
int func_0038CAF8(void);
int func_0038CB00(struct O__func_0038CB00 *a0);
char *func_0038D1E0(void);
char *func_0038D1F0(void);
char *func_0038D200(void);
char *func_0038D210(void);
char *func_0038D220(void);
char *func_0038D230(void);
char *func_0038D240(void);
char *func_0038D250(void);
int func_0038D7B8(void);
void func_0038D920(void);
void func_0038D980(void);
void func_0038DB48(void);
int func_0038DFB0(struct O__func_0038DFB0 *a0);
void func_0038E8C0(void);
void func_0038E8C8(void);
void func_0038E8D0(void);
void func_0038E8E8(void);
void func_0038E8F0(void);
void func_0038E8F8(void);
void func_0038E900(void);
void func_0038E908(void);
void func_0038E910(void);
void func_0038E918(void);
void func_0038E920(void);
int func_0038E928(void);
void func_0038E930(void);
void func_0038E938(void);
void func_0038E940(void);
void func_0038E948(void);
int *func_0038E958(void);
char *func_0038EB38(char *a0);
int func_0038F1D0(int a0, int a1);
int func_0038F440(void);
char *func_0038F4C8(char *a0);
char *func_00390308(char *a0);
int func_00391F00(void);
char *func_00393BC8(void);
char *func_00393BD8(void);
char *func_00393BE8(void);
char *func_00393BF8(void);
char *func_00393C08(void);
char *func_00393C18(void);
char *func_00393C28(void);
char *func_00393C38(void);
char *func_00393CC8(char *a0);
void func_00393E18(void);
void func_00393E20(void);
void func_00393E28(void);
void func_00393E30(void);
void func_00394250(struct O__func_00394250 *a0);
void func_00394270(struct O__func_00394270 *a0, float a1);
float func_00394278(char *a0);
void func_00394280(struct O__func_00394280 *a0, short a1);
short func_00394288(struct O__func_00394288 *a0);
void func_00394290(struct O__func_00394290 *a0, long a1);
long func_00394298(struct O__func_00394298 *a0);
void func_003942A0(struct O__func_003942A0 *a0, float a1);
float func_003942A8(struct O__func_003942A8 *a0);
void func_003942B0(struct O__func_003942B0 *a0, float a1);
float func_003942B8(struct O__func_003942B8 *a0);
void func_003942C0(void);
int func_003942C8(void);
void func_003942D0(void);
struct P__func_003942D8 *func_003942D8(struct P__func_003942D8 *a0);
void func_003942E8(struct O__func_003942E8 *a0);
void func_003942F8(void);
float func_00394300(void);
void func_00394310(void);
int func_00394318(void);
void func_00394320(void);
int func_00394328(void);
float func_00394348(char *a0);
void func_00394350(void);
int func_00394358(void);
void func_00394360(void);
struct P__func_00394368 *func_00394368(struct P__func_00394368 *a0);
char *func_00394378(char *a0);
char *func_00394380(char *a0);
char *func_00394388(char *a0);
char *func_00394390(char *a0);
char *func_00394398(char *a0);
char *func_003943A0(char *a0);
char *func_003943A8(char *a0);
void func_003943B0(struct O__func_003943B0 *a0);
void func_003943B8(void);
float func_003943C0(void);
void func_003943D0(void);
int func_003943D8(void);
void func_003943E0(void);
int func_003943E8(void);
void func_003943F0(void);
float func_003943F8(void);
void func_00394408(void);
float func_00394410(void);
void func_00394420(struct O__func_00394420 *a0, unsigned char a1);
unsigned char func_00394428(struct O__func_00394428 *a0);
void func_00394430(void);
struct P__func_00394438 *func_00394438(struct P__func_00394438 *a0);
void func_00394448(void);
void func_00394450(void);
void func_00394458(void);
char *func_00394460(char *a0);
char *func_00394468(char *a0);
char *func_003944B0(char *a0);
char *func_003944B8(char *a0);
char *func_003944C0(char *a0);
char *func_003944C8(char *a0);
char *func_003944D0(char *a0);
char *func_003944D8(char *a0);
char *func_003944E0(char *a0);
char *func_003944E8(char *a0);
char *func_00394528(char *a0);
void func_00394530(void);
void func_00394538(void);
void func_00394540(void);
char *func_00394568(char *a0);
char *func_003945B0(char *a0);
char *func_003945B8(char *a0);
char *func_003945C0(char *a0);
char *func_003945C8(char *a0);
void func_003945D0(void);
void func_003945D8(void);
void func_003945E0(void);
char *func_003945E8(void);
char *func_003945F8(char *a0);
char *func_00394600(void);
char *func_00394610(void);
char *func_00394620(char *a0);
char *func_00394628(void);
char *func_00394638(char *a0);
char *func_00394640(char *a0);
char *func_00394940(char *a0);
char *func_00394A20(void);
char *func_00394A30(char *a0);
char *func_00394A38(void);
char *func_00394A48(char *a0);
char *func_00394A50(char *a0);
char *func_00394A58(void);
char *func_00394A68(char *a0);
char *func_00394A70(char *a0);
char *func_00394E00(char *a0);
char *func_00394EB0(char *a0);
void func_00394EF0(void);
char *func_00394EF8(char *a0);
char *func_00394F00(char *a0);
char *func_00394F48(char *a0);
char *func_00394F70(char *a0);
void func_00394F78(struct O__func_00394F78 *a0);
void func_00394F90(struct O__func_00394F90 *a0, float a1);
float func_00394F98(char *a0);
void func_00394FA0(struct O__func_00394FA0 *a0, int a1);
s16 func_00394FA8(void *a0);
void func_00394FB0(char *a0, long a1);
long func_00394FB8(char *a0);
void func_00394FC0(char *a0, float a1);
float func_00394FC8(char *a0);
void func_00394FD0(char *a0, float a1);
float func_00394FD8(char *a0);
void func_00394FE0(void);
int func_00394FE8(void);
void func_00394FF0(char *a0, struct P__func_00394FF0 *a1);
struct P__func_00395008 *func_00395008(struct P__func_00395008 *a0, char *a1);
char *func_00395020(char *a0);
void func_00395630(void);
void func_00395638(void);
void func_00395640(void);
void func_00395648(void);
struct O__func_00395650 *func_00395650(struct O__func_00395650 *a0);
void func_00395690(void);
void func_00395698(void);
void func_003956A0(void);
void func_003956A8(void);
void func_003956B0(void);
int func_003956B8(void);
void func_003956C0(void);
void func_003956C8(void);
void func_003956D0(void);
char *func_003958F0(char *a0);
s32 func_003959D0(s32 a0);
s32 func_003959F8(s32 a0);
char *func_00395A00(char *a0);
void func_00395B28(void);
char *func_00395B48(char *a0);
char *func_00395B90(char *a0);
s32 func_00395BD8(s32 a0);
void func_00396AB0(void);
void func_00396EF8(void);
void func_00396F00(void);
void func_00396F08(void);
void func_00397B58(void);
char *func_00397F80(char *a0);
s32 func_00397FC8(s32 a0);
char *func_00399128(void);
char *func_00399138(void);
char *func_00399148(void);
char *func_00399158(void);
char *func_00399170(void);
char *func_00399180(void);
char *func_00399190(void);
char *func_00399308(void);
char *func_00399318(void);
void func_00399460(void);
char *func_003994E0(char *a0);
s32 func_00399548(s32 a0);
s32 func_00399558(s32 a0);
void func_00399560(void);
s32 func_00399868(s32 a0);
char *func_003998F0(char *a0);
s32 func_00399968(s32 a0);
char *func_00399970(char *a0);
s32 func_003999B8(s32 a0);
s32 func_003999E0(s32 a0);
char *func_003999E8(char *a0);
s32 func_00399A00(void *a0);
s32 func_00399A08(s32 a0);
s32 func_00399A10(s32 a0);
char *func_00399C38(char *a0);
void func_00399CB8(void);
char *func_00399EA0(char *a0);
float func_0039A4D8(void);
void func_0039A4E8(void);
struct V__func_0039A4F0 *func_0039A4F0(struct V__func_0039A4F0 *a0, char *a1);
s32 func_0039A588(s32 a0);
s32 func_0039A638(s32 a0);
s32 func_0039A678(s32 a0);
char *func_0039A680(char *a0);
char *func_0039A688(void);
char *func_0039A698(void);
char *func_0039A6A8(void);
char *func_0039A6B8(void);
char *func_0039A6C8(void);
float func_0039A6D8(char *a0);
void func_0039A6E0(struct O__func_0039A6E0 *a0, float a1);
char *func_0039A6E8(void);
char *func_0039A6F8(void);
char *func_0039A708(void);
char *func_0039A718(void);
char *func_0039A728(char *a0);
char *func_0039A730(void);
char *func_0039A740(void);
s32 func_0039A750(s32 a0);
char *func_0039A758(char *a0);
s32 func_0039A760(s32 a0);
s32 func_0039A768(s32 a0);
s32 func_0039A770(s32 a0);
s32 func_0039A778(s32 a0);
s32 func_0039A780(s32 a0);
s32 func_0039A788(s32 a0);
s32 func_0039A810(s32 a0);
s32 func_0039A838(s32 a0);
char *func_0039A840(char *a0);
s32 func_0039A868(s32 a0);
s32 func_0039A870(s32 a0);
s32 func_0039AA20(void *a0);
void func_0039AA80(void);
int func_0039AA88(void);
void func_0039AA90(void);
void func_0039AA98(void);
int func_0039AAA0(void);
s32 func_0039ADD0(s32 a0);
s32 func_0039B078(s32 a0);
char *func_0039B080(void);
char *func_0039B090(void);
char *func_0039B0A0(void);
s32 func_0039B0B0(s32 a0);
char *func_0039B0B8(void);
s32 func_0039B0C8(s32 a0);
s32 func_0039B0D0(s32 a0);
char *func_0039B0E0(void);
char *func_0039B0F0(void);
char *func_0039B100(void);
char *func_0039B110(void);
char *func_0039B120(void);
char *func_0039B130(void);
char *func_0039B140(void);
char *func_0039B150(void);
s32 func_0039B250(s32 a0);
s32 func_0039B258(s32 a0);
s32 func_0039B2A0(s32 a0);
s32 func_0039B2C8(s32 a0);
s32 func_0039B2D0(s32 a0);
void func_0039B328(void);
char *func_0039B440(char *a0);
s32 func_0039B448(s32 a0);
s32 func_0039B470(s32 a0);
char *func_0039B478(char *a0);
char *func_0039B4C0(char *a0);
char *func_0039B6A8(char *a0);
char *func_0039B6F0(char *a0);
void func_0039BA68(void);
void func_0039BA70(void);
char *func_0039BE00(char *a0);
s32 func_0039BE08(s32 a0);
s32 func_0039BE50(s32 a0);
s32 func_0039BE78(s32 a0);
s32 func_0039BE80(s32 a0);
void func_0039BF00(void);
void func_0039BF08(s32 *a0, s32 a1);
void func_0039C1F0(void);
s32 func_0039C5F8(s32 a0);
int func_0039C620(void);
s32 func_0039C7F8(s32 a0);
char *func_0039C800(char *a0);
s32 func_0039C848(s32 a0);
s32 func_0039C870(s32 a0);
s32 func_0039C878(s32 a0);
void func_0039C8D0(void);
void func_0039C8D8(s32 *a0, s32 a1);
char *func_0039CB60(char *a0);
s32 func_0039CB88(s32 a0);
s32 func_0039CC30(s32 a0);
s32 func_0039CC58(s32 a0);
s32 func_0039CC60(s32 a0);
void func_0039CCE0(void);
void func_0039CCE8(void);
void func_0039CCF0(void);
void func_0039CE78(void);
void func_0039D110(void);
void func_0039D118(void);
void func_0039D710(void);
void func_0039E230(void);
void func_0039E238(void);
void func_0039EB38(void);
void func_0039EB40(void);
s32 func_0039EB68(s32 a0);
char *func_0039EBB0(char *a0);
s32 func_0039EBD8(s32 a0);
char *func_0039EBE0(char *a0);
void func_0039F400(void);
int func_0039FBC8(void);
void func_0039FC50(void);
void func_0039FC58(void);
void func_0039FC60(void);
void func_0039FC68(void);
void func_0039FC70(void);
void func_0039FC78(void);
void func_0039FC80(void);
void func_0039FC88(void);
void func_0039FC90(void);
void func_0039FC98(void);
void func_0039FCA0(void);
void func_0039FCA8(void);
void func_0039FCB0(void);
void func_0039FCB8(void);
int func_0039FCC0(void);
int func_0039FCC8(void);
int func_0039FCD0(void);
int func_0039FCD8(void);
int func_0039FCE0(void);
int func_0039FCE8(void);
void func_0039FCF0(void);
void func_0039FCF8(void);
void func_0039FD00(void);
void func_0039FD08(void);
void func_0039FD10(void);
void func_0039FD18(void);
void func_0039FD20(void);
void func_0039FD28(void);
void func_0039FD88(struct O__func_0039FD88 *a0, int a1);
void func_0039FD90(struct O__func_0039FD90 *a0, int a1);
int func_0039FEF0(struct O__func_0039FEF0 *a0);
