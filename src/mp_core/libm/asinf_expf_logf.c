#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern float func_00135E08(float);
extern float func_00136B80(float);
extern float func_0011FCE8(float, s32);
extern const float mp_powf_centers[];
extern const float mp_powf_log_high[];
extern const float mp_powf_log_low[];

extern float mp_log10f_small_result;
/* expf and powf load FLT_MAX from different read-only pools. */
extern const float mp_expf_overflow;
extern float mp_expf_rounding[];
extern float mp_expf_ln2_high[];
extern float mp_expf_ln2_low[];
extern float mp_logf_small_result;
extern const float mp_powf_overflow;
extern float func_00134EB0(float);

/* localdecomp:start func_001348B8 */
/* asinf: Return the inverse sine of value in radians. For magnitudes above one half use a
 * half angle reduction to keep the polynomial argument small. */
float func_001348B8(float value)
{
    float reduced, ratio, numerator, denominator, correction, remainder, root;
    s32 bits, magnitude;

    do {
        union { float value; u32 bits; } input;
        input.value = value;
        bits = input.bits;
    } while (0);
    magnitude = bits & 0x7fffffff;
    if (magnitude == 0x3f800000) {
        return value * 1.5707962513e+00f + value * 7.5497894159e-08f;
    } else if (magnitude > 0x3f800000) {
        return (value - value) / (value - value);
    } else if (magnitude < 0x3f000000) {
        if (magnitude < 0x32000000) {
            if (1.000e+30f + value > 1.0f)
                return value;
        } else {
            reduced = value * value;
            numerator = reduced * (1.6666667163e-01f + reduced * (-3.2556581497e-01f + reduced * (2.0121252537e-01f + reduced * (-4.0055535734e-02f + reduced * (7.9153501429e-04f + reduced * 3.4793309169e-05f)))));
            denominator = 1.0f + reduced * (-2.4033949375e+00f + reduced * (2.0209457874e+00f + reduced * (-6.8828397989e-01f + reduced * 7.7038154006e-02f)));
            ratio = numerator / denominator;
            return value + value * ratio;
        }
    }
    ratio = 1.0f - func_00136B80(value);
    reduced = ratio * (float)0.5;
    numerator = reduced * (1.6666667163e-01f + reduced * (-3.2556581497e-01f + reduced * (2.0121252537e-01f + reduced * (-4.0055535734e-02f + reduced * (7.9153501429e-04f + reduced * 3.4793309169e-05f)))));
    denominator = 1.0f + reduced * (-2.4033949375e+00f + reduced * (2.0209457874e+00f + reduced * (-6.8828397989e-01f + reduced * 7.7038154006e-02f)));
    root = func_00135E08(reduced);
    if (magnitude >= 0x3F79999A) {
        ratio = numerator / denominator;
        reduced = 1.5707962513e+00f - ((float)2.0 * (root + root * ratio) - 7.5497894159e-08f);
    } else {
        s32 truncated;
        ratio = root;
        do {
            union { float value; u32 bits; } input;
            input.value = ratio;
            truncated = input.bits;
        } while (0);
        do {
            union { float value; u32 bits; } output;
            output.bits = truncated & 0xfffff000;
            ratio = output.value;
        } while (0);
        correction = (reduced - ratio * ratio) / (root + ratio);
        remainder = numerator / denominator;
        numerator = (float)2.0 * root * remainder - (7.5497894159e-08f - (float)2.0 * correction);
        denominator = 7.8539818525e-01f - (float)2.0 * ratio;
        reduced = 7.8539818525e-01f - (numerator - denominator);
    }
    if (bits > 0)
        return reduced;
    else
        return -reduced;
}
/* localdecomp:end func_001348B8 */
/* localdecomp:start func_00134C58 */
/* expf: Return the single precision exponential of value. Subtract a multiple of log two
 * before approximating the residual and restoring the exponent. */
float func_00134C58(float value) {
    float result, high, low, correction, square;
    s32 scale, negative, bits;
    u32 magnitude;

    do {
        union { float value; u32 bits; } input;
        input.value = value;
        bits = input.bits;
    } while (0);
    negative = (bits >> 31) & 1;
    magnitude = bits & 0x7FFFFFFF;

    if (bits > 0x42B2D4FC) {
        return mp_expf_overflow;
    }
    if (bits < 0 && magnitude > 0x42AEAC50) {
        return 7.8886090522e-31f * 7.8886090522e-31f;
    }

    if (magnitude > 0x3EB17218) {
        if (magnitude < 0x3F851592) {
            high = value - mp_expf_ln2_high[negative];
            low = mp_expf_ln2_low[negative];
            scale = 1 - negative - negative;
        } else {
            scale = 1.4426950216e+00f * value + mp_expf_rounding[negative];
            square = scale;
            high = value - square * mp_expf_ln2_high[0];
            low = square * mp_expf_ln2_low[0];
        }
        value = high - low;
    } else if (magnitude < 0x31800000) {
        if (1.0e+30f + value > 1.0f) {
            return 1.0f + value;
        }
    } else {
        scale = 0;
    }

    square = value * value;
    correction = value - square * (1.6666667163e-01f + square * (-2.7777778450e-03f + square * (6.6137559770e-05f + square * (-1.6533901999e-06f + square * 4.1381369442e-08f))));
    if (scale == 0) {
        return 1.0f - ((value * correction) / (correction - (float)2.0) - value);
    } else {
        result = 1.0f - ((low - (value * correction) / ((float)2.0 - correction)) - high);
    }
    if (scale >= -125) {
        u32 resultBits;
        do {
            union { float value; u32 bits; } input;
            input.value = result;
            resultBits = input.bits;
        } while (0);
        do {
            union { float value; u32 bits; } output;
            output.bits = resultBits + (scale << 23);
            result = output.value;
        } while (0);
        return result;
    } else {
        u32 resultBits;
        do {
            union { float value; u32 bits; } input;
            input.value = result;
            resultBits = input.bits;
        } while (0);
        do {
            union { float value; u32 bits; } output;
            output.bits = resultBits + ((scale + 100) << 23);
            result = output.value;
        } while (0);
        return result * 7.8886090522e-31f;
    }
}
/* localdecomp:end func_00134C58 */
TEXT_FILL(1);
/* localdecomp:start func_00134EB0 */
/* logf: Return the natural logarithm of value. Reduce the mantissa around one and add the
 * exponent contribution in two parts. */
float func_00134EB0(float value) {
    float halfSquare, fraction, ratio, square, remainder, fourth, evenTerms, oddTerms, scale;
    s32 exponent, bits, lowerTest, upperTest;

    do {
        union { float value; u32 bits; } input;
        input.value = value;
        bits = input.bits;
    } while (0);
    exponent = 0;
    if ((bits & 0x7FFFFFFF) < 0x00800000) {
        return mp_logf_small_result;
    }
    if (bits < 0) {
        return (value - value) / 0.0f;
    }
    exponent += (bits >> 23) - 127;
    bits &= 0x007FFFFF;
    lowerTest = (bits + (0x95F64 << 3)) & 0x800000;
    do {
        union { float value; u32 bits; } output;
        output.bits = bits | (lowerTest ^ 0x3F800000);
        value = output.value;
    } while (0);
    exponent += (lowerTest >> 23);
    fraction = value - (float)1.0;
    if ((0x007FFFFF & (15 + bits)) < 16) {
        if (fraction == 0.0f) {
            if (exponent == 0) {
                return 0.0f;
            } else {
                scale = (float)exponent;
                return scale * 6.9313812256e-01f + scale * 9.0580006145e-06f;
            }
        }
        remainder = fraction * fraction * ((float)0.5 - (float)0.33333333333333333 * fraction);
        if (exponent == 0) {
            return fraction - remainder;
        } else {
            scale = (float)exponent;
            return scale * 6.9313812256e-01f - ((remainder - scale * 9.0580006145e-06f) - fraction);
        }
    }
    ratio = fraction / ((float)2.0 + fraction);
    scale = (float)exponent;
    square = ratio * ratio;
    lowerTest = bits - (0x6147A << 3);
    fourth = square * square;
    upperTest = (0x6B851 << 3) - bits;
    evenTerms = fourth * (4.0000000596e-01f + fourth * (2.2222198546e-01f + fourth * 1.5313838422e-01f));
    oddTerms = square * (6.6666668653e-01f + fourth * (2.8571429849e-01f + fourth * (1.8183572590e-01f + fourth * 1.4798198640e-01f)));
    lowerTest |= upperTest;
    remainder = oddTerms + evenTerms;
    if (lowerTest > 0) {
        halfSquare = (float)0.5 * fraction * fraction;
        if (exponent == 0) {
            return fraction - (halfSquare - ratio * (halfSquare + remainder));
        } else {
            return scale * 6.9313812256e-01f - ((halfSquare - (ratio * (halfSquare + remainder) + scale * 9.0580006145e-06f)) - fraction);
        }
    } else {
        if (exponent == 0) {
            return fraction - ratio * (fraction - remainder);
        } else {
            return scale * 6.9313812256e-01f - ((ratio * (fraction - remainder) - scale * 9.0580006145e-06f) - fraction);
        }
    }
}
/* localdecomp:end func_00134EB0 */
/* localdecomp:start func_00135190 */
/* log10f: Return the base ten logarithm of value by separating the binary exponent and
 * applying the natural logarithm to the reduced mantissa. */
float func_00135190(float value) {
    float scale, result;
    s32 sign, exponent, bits;
    do {
        union { float value; u32 bits; } input;
        input.value = value;
        bits = input.bits;
    } while (0);
    exponent = 0;
    if ((bits & 0x7FFFFFFF) < 0x00800000) {
        return mp_log10f_small_result;
    }
    if (bits < 0) {
        return (value - value) / 0.0f;
    }
    exponent += (bits >> 23) - 127;
    sign = ((u32)exponent & 0x80000000) >> 31;
    bits = (bits & 0x007FFFFF) | ((0x7F - sign) << 23);
    scale = (float)(exponent + sign);
    do {
        union { float value; u32 bits; } output;
        output.bits = bits;
        value = output.value;
    } while (0);
    result = scale * 7.9034151668e-07f + 4.3429449201e-01f * func_00134EB0(value);
    return result + scale * 3.0102920532e-01f;
}
/* localdecomp:end func_00135190 */
TEXT_FILL(1);
/* localdecomp:start func_00135278 */
/* powf: Return base raised to power in single precision. Check integer parity for negative
 * bases and rebuild the result from the scaled binary logarithm. */
float func_00135278(float base, float power)
{
        float result,magnitude,logHigh,logLow,productHigh,productLow;
        float powerHigh,logMain,logTail,correction,signOrRatio,reduced,numerator,reciprocal,residual;
        s32 index,highWord,interval,integerKind,scale;
        s32 baseBits,powerBits,baseMagnitude,powerMagnitude,sign;

        do { union { float value; u32 bits; } input; input.value = base; baseBits = input.bits; } while (0);
        do { union { float value; u32 bits; } input; input.value = power; powerBits = input.bits; } while (0);
        baseMagnitude = baseBits&0x7fffffff;  powerMagnitude = powerBits&0x7fffffff;

    /* y==zero: x**0 = 1 */
        if(powerMagnitude<0x00800000) return 1.0f;

    /* no NaN test: this libm is built with _FLT_LARGEST_EXPONENT_IS_NORMAL */

    /* determine if y is an odd int when x < 0
     * yisint = 0       ... y is not an integer
     * yisint = 1       ... y is an odd int
     * yisint = 2       ... y is an even int
     */
        integerKind  = 0;
        if(baseBits<0) {
            if(powerMagnitude>=0x4b800000) integerKind = 2; /* even integer y */
            else if(powerMagnitude>=0x3f800000) {
                interval = (powerMagnitude>>23)-0x7f;         /* exponent */
                highWord = powerMagnitude>>(23-interval);
                if((highWord<<(23-interval))==powerMagnitude) integerKind = 2-(highWord&1);
            }
        }

    /* special value of y */
        if(powerMagnitude==0x3f800000) {    /* y is  +-1 */
            if(powerBits<0) return 1.0f/base; else return base;
        }
        if(powerBits==0x40000000) return base*base; /* y is  2 */
        if(powerBits==0x3f000000) {    /* y is  0.5 */
            if(baseBits>=0)   /* x >= +0 */
            return func_00135E08(base);
        }

        magnitude   = func_00136B80(base);
    /* special value of x */
        if(baseMagnitude<0x00800000||baseMagnitude==0x3f800000){
            result = magnitude;                     /*x is +-0,+-inf,+-1*/
            if(powerBits<0) result = 1.0f/result;        /* z = (1/|x|) */
            if(baseBits<0) {
                if(((baseMagnitude-0x3f800000)|integerKind)==0) {
                    result = (result-result)/(result-result); /* (-1)**non-int is NaN */
                } else if(integerKind==1)
                    result = -result;             /* (x<0)**odd = -(|x|**odd) */
            }
            return result;
        }

    /* (x<0)**(non-int) is NaN */
        if(((((u32)baseBits>>31)-1)|integerKind)==0) return (base-base)/(base-base);

    /* |y| is huge */
        if(powerMagnitude>0x4d000000) { /* if |y| > 2**27 */
        /* over/underflow if x is not close to one */
            if(baseMagnitude<0x3f7ffff8) return (powerBits<0)? mp_powf_overflow:1.0e-30f*1.0e-30f;
            if(baseMagnitude>0x3f800007) return (powerBits>0)? mp_powf_overflow:1.0e-30f*1.0e-30f;
        /* now |1-x| is tiny <= 2**-20, suffice to compute
           log(x) by x-x^2/2+x^3/3-x^4/4 */
            reduced = base-1;            /* t has 20 trailing zeros */
            residual = (reduced*reduced)*((float)0.5-reduced*((float)0.333333333333-reduced*(float)0.25));
            numerator = 1.4426879883e+00f*reduced;    /* ivln2_h has 16 sig. bits */
            reciprocal = reduced*7.0526075433e-06f-residual*1.4426950216e+00f;
            logMain = numerator+reciprocal;
            do { union { float value; u32 bits; } input; input.value = logMain; sign = input.bits; } while (0);
            do { union { float value; u32 bits; } output; output.bits = sign&0xfffff000; logMain = output.value; } while (0);
            logTail = reciprocal-(logMain-numerator);
        } else {
            float ratioSquared,ratioHigh,ratioLow,sumHigh,sumLow;
            scale = 0;
            scale  += ((baseMagnitude)>>23)-0x7f;
            highWord  = baseMagnitude&0x007fffff;
        /* determine interval */
            baseMagnitude = highWord|0x3f800000;          /* normalize ix */
            if(highWord<=0x1cc471) interval=0;        /* |x|<sqrt(3/2) */
            else if(highWord<0x5db3d7) interval=1;    /* |x|<sqrt(3)   */
            else {interval=0;scale+=1;baseMagnitude -= 0x00800000;}
            do { union { float value; u32 bits; } output; output.bits = baseMagnitude; magnitude = output.value; } while (0);

        /* compute s = s_h+s_l = (x-1)/(x+1) or (x-1.5)/(x+1.5) */
            numerator = magnitude-mp_powf_centers[interval];               /* bp[0]=1.0, bp[1]=1.5 */
            reciprocal = 1.0f/(magnitude+mp_powf_centers[interval]);
            signOrRatio = numerator*reciprocal;
            ratioHigh = signOrRatio;
            do { union { float value; u32 bits; } input; input.value = ratioHigh; sign = input.bits; } while (0);
            do { union { float value; u32 bits; } output; output.bits = sign&0xfffff000; ratioHigh = output.value; } while (0);
        /* t_h=ax+bp[k] High */
            do { union { float value; u32 bits; } output; output.bits = ((baseMagnitude>>1)|0x20000000)+0x0040000+(interval<<21); sumHigh = output.value; } while (0);
            sumLow = magnitude - (sumHigh-mp_powf_centers[interval]);
            ratioLow = reciprocal*((numerator-ratioHigh*sumHigh)-ratioHigh*sumLow);
        /* compute log(ax) */
            ratioSquared = signOrRatio*signOrRatio;
            correction = ratioSquared*ratioSquared*(6.0000002384e-01f+ratioSquared*(4.2857143283e-01f+ratioSquared*(3.3333334327e-01f+ratioSquared*(2.7272811532e-01f+ratioSquared*(2.3066075146e-01f+ratioSquared*2.0697501302e-01f)))));
            correction += ratioLow*(ratioHigh+signOrRatio);
            ratioSquared  = ratioHigh*ratioHigh;
            sumHigh = (float)3.0+ratioSquared+correction;
            do { union { float value; u32 bits; } input; input.value = sumHigh; sign = input.bits; } while (0);
            do { union { float value; u32 bits; } output; output.bits = sign&0xfffff000; sumHigh = output.value; } while (0);
            sumLow = correction-((sumHigh-(float)3.0)-ratioSquared);
        /* u+v = s*(1+...) */
            numerator = ratioHigh*sumHigh;
            reciprocal = ratioLow*sumHigh+sumLow*signOrRatio;
        /* 2/(3log2)*(s+...) */
            productHigh = numerator+reciprocal;
            do { union { float value; u32 bits; } input; input.value = productHigh; sign = input.bits; } while (0);
            do { union { float value; u32 bits; } output; output.bits = sign&0xfffff000; productHigh = output.value; } while (0);
            productLow = reciprocal-(productHigh-numerator);
            logHigh = 9.6179199219e-01f*productHigh;                /* cp_h+cp_l = 2/(3*log2) */
            logLow = 4.7017383622e-06f*productHigh+productLow*9.6179670095e-01f+mp_powf_log_low[interval];
        /* log2(ax) = (s+..)*2/(3*log2) = n + dp_h + z_h + z_l */
            reduced = (float)scale;
            logMain = (((logHigh+logLow)+mp_powf_log_high[interval])+reduced);
            do { union { float value; u32 bits; } input; input.value = logMain; sign = input.bits; } while (0);
            do { union { float value; u32 bits; } output; output.bits = sign&0xfffff000; logMain = output.value; } while (0);
            logTail = logLow-(((logMain-reduced)-mp_powf_log_high[interval])-logHigh);
        }

        signOrRatio = 1.0f; /* s (sign of result -ve**odd) = -1 else = 1 */
        if(((((u32)baseBits>>31)-1)|(integerKind-1))==0)
            signOrRatio = -1.0f;  /* (-ve)**(odd int) */

    /* split up y into y1+y2 and compute (y1+y2)*(t1+t2) */
        do { union { float value; u32 bits; } input; input.value = power; sign = input.bits; } while (0);
        do { union { float value; u32 bits; } output; output.bits = sign&0xfffff000; powerHigh = output.value; } while (0);
        productLow = (power-powerHigh)*logMain+power*logTail;
        productHigh = powerHigh*logMain;
        result = productLow+productHigh;
        do { union { float value; u32 bits; } input; input.value = result; highWord = input.bits; } while (0);
        index = highWord&0x7fffffff;
        if (highWord>0) {
            if (index>0x43010000)
                return signOrRatio*1.0e30f*1.0e30f;                       /* overflow */
            else if (index==0x43010000)
                if(productLow+4.2995665694e-08f>result-productHigh) return signOrRatio*1.0e30f*1.0e30f;       /* overflow */
        } else {
            if (index>0x42fc0000)
                return signOrRatio*1.0e-30f*1.0e-30f;                     /* underflow */
            else if (index==0x42fc0000)
                if(productLow<=result-productHigh) return signOrRatio*1.0e-30f*1.0e-30f;      /* underflow */
        }
    /*
     * compute 2**(p_h+p_l)
     */
        interval = (index>>23)-0x7f;
        scale = 0;
        if(index>0x3f000000) {              /* if |z| > 0.5, set n = [z+0.5] */
            scale = highWord+(0x00800000>>(interval+1));
            interval = ((scale&0x7fffffff)>>23)-0x7f;      /* new k for n */
            do { union { float value; u32 bits; } output; output.bits = scale&~(0x007fffff>>interval); reduced = output.value; } while (0);
            scale = ((scale&0x007fffff)|0x00800000)>>(23-interval);
            if(highWord<0) scale = -scale;
            productHigh -= reduced;
        }
        reduced = productLow+productHigh;
        do { union { float value; u32 bits; } input; input.value = reduced; sign = input.bits; } while (0);
        do { union { float value; u32 bits; } output; output.bits = sign&0xfffff000; reduced = output.value; } while (0);
        numerator = reduced*6.93145752e-01f;
        reciprocal = (productLow-(reduced-productHigh))*6.9314718246e-01f+reduced*1.42860654e-06f;
        result = numerator+reciprocal;
        residual = reciprocal-(result-numerator);
        reduced  = result*result;
        logMain  = result - reduced*(1.6666667163e-01f+reduced*((-2.7777778450e-03f)+reduced*(6.6137559770e-05f+reduced*((-1.6533901999e-06f)+reduced*4.1381369442e-08f))));
        correction  = (result*logMain)/(logMain-2.0f)-(residual+result*residual);
        result  = 1.0f-(correction-result);
        do { union { float value; u32 bits; } input; input.value = result; highWord = input.bits; } while (0);
        highWord += (scale<<23);
        if((highWord>>23)<=0) result = func_0011FCE8(result,(int)scale);     /* subnormal output */
        else do { union { float value; u32 bits; } output; output.bits = highWord; result = output.value; } while (0);
        return signOrRatio*result;
}
/* localdecomp:end func_00135278 */

typedef union {
    f32 value;
    u32 word;
} FloatBits_135A58;

extern s32 mp_two_over_pi_chunks[];
extern s32 mp_half_pi_high_bits[];
extern f32 func_00136B80(f32);
extern s32 reduce_large_half_pi_f(f32 *, f32 *, s32, s32, s32, const s32 *);

/* localdecomp:start reduce_half_pi_f */
/* reduce_half_pi_f: Reduce value by multiples of pi over two. Store a two part remainder and
 * return the signed multiple, retaining only its low bits for very large inputs. */
s32 reduce_half_pi_f(f32 value, f32 *remainder) {
    f32 leading, tail, correction, reduced, multiple;
    f32 chunks[3];
    s32 index, exponent, quadrant, magnitude, bits;
    s32 scale, count;

    do {
        FloatBits_135A58 input;
        input.value = value;
        bits = input.word;
    } while (0);
    magnitude = bits & 0x7fffffff;
    if (magnitude <= 0x3f490fd8) {
        remainder[0] = value;
        remainder[1] = 0;
        return 0;
    }
    if (magnitude < 0x4016cbe4) {
        if (bits > 0) {
            leading = value - 1.5707855225e+00f;
            if ((magnitude & 0xfffffff0) != 0x3fc90fd0) {
                remainder[0] = leading - 1.0804334124e-05f;
                remainder[1] = (leading - remainder[0]) - 1.0804334124e-05f;
            } else {
                leading -= 1.0804273188e-05f;
                remainder[0] = leading - 6.0770999344e-11f;
                remainder[1] = (leading - remainder[0]) - 6.0770999344e-11f;
            }
            return 1;
        } else {
            leading = value + 1.5707855225e+00f;
            if ((magnitude & 0xfffffff0) != 0x3fc90fd0) {
                remainder[0] = leading + 1.0804334124e-05f;
                remainder[1] = (leading - remainder[0]) + 1.0804334124e-05f;
            } else {
                leading += 1.0804273188e-05f;
                remainder[0] = leading + 6.0770999344e-11f;
                remainder[1] = (leading - remainder[0]) + 6.0770999344e-11f;
            }
            return -1;
        }
    }
    if (magnitude <= 0x43490f80) {
        correction = func_00136B80(value);
        quadrant = (s32)(correction * 6.3661980629e-01f + 0.5f);
        multiple = (f32)quadrant;
        reduced = correction - multiple * 1.5707855225e+00f;
        tail = multiple * 1.0804334124e-05f;
        if (quadrant < 32 && (magnitude & 0xffffff00) != mp_half_pi_high_bits[quadrant - 1]) {
            remainder[0] = reduced - tail;
        } else {
            u32 high;
            exponent = magnitude >> 23;
            remainder[0] = reduced - tail;
            do {
                FloatBits_135A58 input;
                input.value = remainder[0];
                high = input.word;
            } while (0);
            index = exponent - ((high >> 23) & 0xff);
            if (index > 8) {
                correction = reduced;
                tail = multiple * 1.0804273188e-05f;
                reduced = correction - tail;
                tail = multiple * 6.0770999344e-11f - ((correction - reduced) - tail);
                remainder[0] = reduced - tail;
                do {
                    FloatBits_135A58 input;
                    input.value = remainder[0];
                    high = input.word;
                } while (0);
                index = exponent - ((high >> 23) & 0xff);
                if (index > 25) {
                    correction = reduced;
                    tail = multiple * 6.0770943833e-11f;
                    reduced = correction - tail;
                    tail = multiple * 6.1232342629e-17f - ((correction - reduced) - tail);
                    remainder[0] = reduced - tail;
                }
            }
        }
        remainder[1] = (reduced - remainder[0]) - tail;
        if (bits < 0) {
            remainder[0] = -remainder[0];
            remainder[1] = -remainder[1];
            return -quadrant;
        } else
            return quadrant;
    }
    if (!1) {
        remainder[0] = remainder[1] = value - value;
        return 0;
    }
    scale = (s32)((magnitude >> 23) - 134);
    do {
        FloatBits_135A58 output;
        output.word = magnitude - ((s32)(scale << 23));
        leading = output.value;
    } while (0);
    for (index = 0; index < 2; index++) {
        chunks[index] = (f32)((s32)(leading));
        leading = (leading - chunks[index]) * 2.5600000000e+02f;
    }
    chunks[2] = leading;
    count = 3;
    while (chunks[count - 1] == 0.0f)
        count--;
    quadrant = reduce_large_half_pi_f(chunks, remainder, scale, count, 2, mp_two_over_pi_chunks);
    if (bits < 0) {
        remainder[0] = -remainder[0];
        remainder[1] = -remainder[1];
        return -quadrant;
    }
    return quadrant;
}
/* localdecomp:end reduce_half_pi_f */
/* localdecomp:start func_00135E08 */
/* sqrtf: Return the single precision square root of value by forming successive bits of the
 * root. Pass zero and subnormal inputs through. */
f32 func_00135E08(f32 value) {
    f32 result;
    u32 trialBit, magnitude;
    s32 bits, partialSum, root, exponent, trial, index;

    do {
        FloatBits_135A58 input;
        input.value = value;
        bits = input.word;
    } while (0);
    magnitude = bits & 0x7fffffff;

    if (magnitude < 0x00800000)
        return value;
    if (bits < 0)
        return (value - value) / (value - value);

    exponent = bits >> 23;
    if (0) {
        for (index = 0; (bits & 0x00800000) == 0; index++)
            bits <<= 1;
        exponent -= index - 1;
    }
    exponent -= 127;
    bits = (bits & 0x007fffff) | 0x00800000;
    if (exponent & 1)
        bits += bits;
    exponent >>= 1;

    bits += bits;
    root = partialSum = 0;
    trialBit = 0x01000000;

    while (trialBit != 0) {
        trial = partialSum + trialBit;
        if (trial <= bits) {
            partialSum = trial + trialBit;
            bits -= trial;
            root += trialBit;
        }
        bits += bits;
        trialBit >>= 1;
    }

    if (bits != 0) {
        root += root & 1;
    }
    bits = (root >> 1) + 0x3f000000;
    bits += exponent << 23;
    do {
        FloatBits_135A58 output;
        output.word = bits;
        result = output.value;
    } while (0);
    return result;
}
/* localdecomp:end func_00135E08 */
TEXT_FILL(1);
/* localdecomp:start cosine_kernel_f */
/* cosine_kernel_f: Approximate the cosine of the reduced angle plus its small tail. Return
 * the corrected single precision result. */
f32 cosine_kernel_f(f32 angle, f32 tail) {
    f32 base, halfSquare, square, polynomial, offset;
    s32 magnitude;
    do {
        FloatBits_135A58 input;
        input.value = angle;
        magnitude = input.word;
    } while (0);
    magnitude &= 0x7fffffff;
    if (magnitude < 0x32000000) {
        if ((s32)angle == 0)
            return 1.0f;
    }
    square = angle * angle;
    polynomial = square * (4.1666667908e-02f + square * (-1.3888889225e-03f + square * (2.4801587642e-05f + square * (-2.7557314297e-07f + square * (2.0875723372e-09f + square * -1.1359647598e-11f)))));
    if (magnitude < 0x3e99999a)
        return 1.0f - (0.5f * square - (square * polynomial - angle * tail));
    else {
        if (magnitude > 0x3f480000) {
            offset = 0.28125f;
        } else {
            do {
                FloatBits_135A58 output;
                output.word = magnitude - 0x01000000;
                offset = output.value;
            } while (0);
        }
        halfSquare = 0.5f * square - offset;
        base = 1.0f - offset;
        return base - (halfSquare - (square * polynomial - angle * tail));
    }
}
/* localdecomp:end cosine_kernel_f */

extern s32 mp_reduction_terms[];
extern f32 mp_half_pi_chunks[];
extern f32 func_0011FCE8(f32, s32);
extern f32 func_00136BA8(f32);

/* localdecomp:start reduce_large_half_pi_f */
/* reduce_large_half_pi_f: Reduce count input chunks at exponent using the twoOverPi table.
 * Write the requested precision of remainder and return the multiple of pi over two modulo
 * eight. */
s32 reduce_large_half_pi_f(f32 *chunks, f32 *remainder, s32 exponent, s32 count, s32 precision, const s32 *twoOverPi) {
    s32 last, inputEnd, tableStart, terms, piTerms, carry, multiple, digits[20], index, position, extra, limit, scale, roundUp;
    f32 fraction, sum, factors[20], products[20], convolution[20];

    terms = mp_reduction_terms[precision];
    piTerms = terms;
    inputEnd = count - 1;
    tableStart = (exponent - 3) / 8;
    if (tableStart < 0)
        tableStart = 0;
    scale = exponent - 8 * (tableStart + 1);

    position = tableStart - inputEnd;
    limit = inputEnd + terms;
    for (index = 0; index <= limit; index++, position++)
        factors[index] = position < 0 ? 0.0f : (f32)twoOverPi[position];

    for (index = 0; index <= terms; index++) {
        for (position = 0, sum = 0.0f; position <= inputEnd; position++)
            sum += chunks[position] * factors[inputEnd + index - position];
        convolution[index] = sum;
    }

    last = terms;
recompute:
    for (index = 0, position = last, fraction = convolution[last]; position > 0; index++, position--) {
        sum = (f32)(s32)(0.00390625f * fraction);
        digits[index] = (s32)(fraction - 256.0f * sum);
        fraction = convolution[position - 1] + sum;
    }

    fraction = func_0011FCE8(fraction, scale);
    fraction -= 8.0f *func_00136BA8(fraction * 0.125f);
    multiple = (s32)fraction;
    fraction -= (f32)multiple;
    roundUp = 0;
    if (scale > 0) {
        index = digits[last - 1] >> (8 - scale);
        multiple += index;
        digits[last - 1] -= index << (8 - scale);
        roundUp = digits[last - 1] >> (7 - scale);
    } else if (scale == 0) {
        roundUp = digits[last - 1] >> 8;
    } else if (fraction >= 0.5f) {
        roundUp = 2;
    }

    if (roundUp > 0) {
        multiple += 1;
        carry = 0;
        for (index = 0; index < last; index++) {
            position = digits[index];
            if (carry == 0) {
                if (position != 0) {
                    carry = 1;
                    digits[index] = 0x100 - position;
                }
            } else {
                digits[index] = 0xFF - position;
            }
        }
        if (scale > 0) {
            switch (scale) {
            case 1:
                digits[last - 1] &= 0x7F;
                break;
            case 2:
                digits[last - 1] &= 0x3F;
                break;
            }
        }
        if (roundUp == 2) {
            fraction = 1.0f - fraction;
            if (carry != 0)
                fraction -= func_0011FCE8(1.0f, scale);
        }
    }

    if (fraction == 0.0f) {
        position = 0;
        for (index = last - 1; index >= terms; index--)
            position |= digits[index];
        if (position == 0) {
            for (extra = 1; digits[terms - extra] == 0; extra++)
                ;
            for (index = last + 1; index <= last + extra; index++) {
                factors[inputEnd + index] = (f32)twoOverPi[tableStart + index];
                for (position = 0, sum = 0.0f; position <= inputEnd; position++)
                    sum += chunks[position] * factors[inputEnd + index - position];
                convolution[index] = sum;
            }
            last += extra;
            /* Cancellation exhausted the available digits. Repeat with more terms. */
            goto recompute;
        }
    }

    if (fraction == 0.0f) {
        last -= 1;
        scale -= 8;
        while (digits[last] == 0) {
            last--;
            scale -= 8;
        }
    } else {
        fraction = func_0011FCE8(fraction, -scale);
        if (fraction >= 256.0f) {
            sum = (f32)(s32)(0.00390625f * fraction);
            digits[last] = (s32)(fraction - 256.0f * sum);
            last += 1;
            scale += 8;
            digits[last] = (s32)sum;
        } else {
            digits[last] = (s32)fraction;
        }
    }

    sum = func_0011FCE8(1.0f, scale);
    for (index = last; index >= 0; index--) {
        convolution[index] = sum * (f32)digits[index];
        sum *= 0.00390625f;
    }

    for (index = last; index >= 0; index--) {
        for (sum = 0.0f, extra = 0; extra <= piTerms && extra <= last - index; extra++)
            sum += mp_half_pi_chunks[extra] * convolution[index + extra];
        products[last - index] = sum;
    }

    switch (precision) {
    case 0:
        sum = 0.0f;
        for (index = last; index >= 0; index--)
            sum += products[index];
        remainder[0] = roundUp == 0 ? sum : -sum;
        break;
    case 1:
    case 2:
        sum = 0.0f;
        for (index = last; index >= 0; index--)
            sum += products[index];
        remainder[0] = roundUp == 0 ? sum : -sum;
        sum = products[0] - sum;
        for (index = 1; index <= last; index++)
            sum += products[index];
        remainder[1] = roundUp == 0 ? sum : -sum;
        break;
    case 3:
        for (index = last; index > 0; index--) {
            sum = products[index - 1] + products[index];
            products[index] += products[index - 1] - sum;
            products[index - 1] = sum;
        }
        for (index = last; index > 1; index--) {
            sum = products[index - 1] + products[index];
            products[index] += products[index - 1] - sum;
            products[index - 1] = sum;
        }
        for (sum = 0.0f, index = last; index >= 2; index--)
            sum += products[index];
        if (roundUp == 0) {
            remainder[0] = products[0];
            remainder[1] = products[1];
            remainder[2] = sum;
        } else {
            remainder[0] = -products[0];
            remainder[1] = -products[1];
            remainder[2] = -sum;
        }
        break;
    }
    return multiple & 7;
}
/* localdecomp:end reduce_large_half_pi_f */
TEXT_FILL(1);
