/* Hypothesis: stores one side of a 2D vector and refreshes the cached length. */
#include "../include/common.h"

typedef struct Span {
    char pad_00[0x3B4];
    f32 x;
    f32 y;
    f32 length;
} Span;

JLH_ASSERT_OFFSET(Span, x, 0x3B4);
JLH_ASSERT_OFFSET(Span, length, 0x3BC);

extern f32 sqrtf(f32);

void FUN_00113170(Span *self, f32 y)
{
    self->y = y;
    self->length = sqrtf(self->x * self->x + self->y * self->y);
}
