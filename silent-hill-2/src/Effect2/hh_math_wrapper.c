#include "sh2_common.h"

float HH_MathWrapper_Sqrtf(float Value) {
    // 2.4 doesn't have `#pragma fastmath`
    asm volatile(
        "sqrt.s %0, %0" 
        : "=f"(Value)
    );

    return Value;
}

const static float fact9 = 1*2*3*4*5*6*7*8*9;
const static float fact8 = 1*2*3*4*5*6*7*8;
const static float fact7 = 1*2*3*4*5*6*7;
const static float fact6 = 1*2*3*4*5*6;
const static float fact5 = 1*2*3*4*5;
const static float fact4 = 1*2*3*4;
const static float fact3 = 1*2*3;
const static float fact2 = 1*2;

float HH_MathWrapper_Sinf(float x) {
    float x2 = x * x;
    float x3 = x2 * x;
    float x5 = x3 * x2;
    float x7 = x5 * x2;
    float x9 = x7 * x2;
    float result = x 
        + (-1.0f / fact3) * x3 + (1.0f / fact5) * x5
        + (-1.0f / fact7) * x7 + (1.0f / fact9) * x9;
    return result;
}

float HH_MathWrapper_Cosf(float x) {
    float x2 = x * x;
    float x4 = x2 * x2;
    float x6 = x4 * x2;
    float x8 = x6 * x2;
    float result = 1 
        + (-1.0f / fact2) * x2 + (1.0f / fact4) * x4
        + (-1.0f / fact6) * x6 + (1.0f / fact8) * x8;
    return result;
}
