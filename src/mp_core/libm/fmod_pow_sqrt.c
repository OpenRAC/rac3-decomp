#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef union {
    double value;
    struct {
        u32 low;
        u32 high;
    } words;
} DoubleBits_133228;
extern const double mp_signed_zeros[];
extern const double mp_pow_centers[];
extern const double mp_pow_log_high[];
extern const double mp_pow_log_low[];
extern double func_00136998(double);
extern double func_0011FA68(double, s32);
double func_00134598(double x);

/* localdecomp:start func_00133228 */
/* fmod: Return the signed remainder of dividend divided by divisor. Subtract aligned
 * significands and restore the dividend sign, including for exact zero. */
double func_00133228(double dividend, double divisor)
{
    s32 shift, dividendHigh, divisorHigh, differenceHigh, dividendExponent, divisorExponent, sign, index;
    u32 dividendLow, divisorLow, differenceLow;

    do {
        DoubleBits_133228 input;
        input.value = dividend;
        dividendHigh = input.words.high;
        dividendLow = input.words.low;
    } while (0);
    do {
        DoubleBits_133228 input;
        input.value = divisor;
        divisorHigh = input.words.high;
        divisorLow = input.words.low;
    } while (0);
    sign = dividendHigh & 0x80000000;
    dividendHigh ^= sign;
    divisorHigh &= 0x7fffffff;

    if ((divisorHigh | divisorLow) == 0 || (dividendHigh >= 0x7ff00000) || ((divisorHigh | ((divisorLow | -divisorLow) >> 31)) > 0x7ff00000))
        return (dividend * divisor) / (dividend * divisor);
    if (dividendHigh <= divisorHigh) {
        if ((dividendHigh < divisorHigh) || (dividendLow < divisorLow))
            return dividend;
        if (dividendLow == divisorLow)
            return mp_signed_zeros[(u32)sign >> 31];
    }

    if (dividendHigh < 0x00100000) {
        if (dividendHigh == 0) {
            for (dividendExponent = -1043, index = dividendLow; index > 0; index <<= 1)
                dividendExponent -= 1;
        } else {
            for (dividendExponent = -1022, index = (dividendHigh << 11); index > 0; index <<= 1)
                dividendExponent -= 1;
        }
    } else
        dividendExponent = (dividendHigh >> 20) - 1023;

    if (divisorHigh < 0x00100000) {
        if (divisorHigh == 0) {
            for (divisorExponent = -1043, index = divisorLow; index > 0; index <<= 1)
                divisorExponent -= 1;
        } else {
            for (divisorExponent = -1022, index = (divisorHigh << 11); index > 0; index <<= 1)
                divisorExponent -= 1;
        }
    } else
        divisorExponent = (divisorHigh >> 20) - 1023;

    if (dividendExponent >= -1022)
        dividendHigh = 0x00100000 | (0x000fffff & dividendHigh);
    else {
        shift = -1022 - dividendExponent;
        if (shift <= 31) {
            dividendHigh = (dividendHigh << shift) | (dividendLow >> (32 - shift));
            dividendLow <<= shift;
        } else {
            dividendHigh = dividendLow << (shift - 32);
            dividendLow = 0;
        }
    }
    if (divisorExponent >= -1022)
        divisorHigh = 0x00100000 | (0x000fffff & divisorHigh);
    else {
        shift = -1022 - divisorExponent;
        if (shift <= 31) {
            divisorHigh = (divisorHigh << shift) | (divisorLow >> (32 - shift));
            divisorLow <<= shift;
        } else {
            divisorHigh = divisorLow << (shift - 32);
            divisorLow = 0;
        }
    }

    shift = dividendExponent - divisorExponent;
    while (shift--) {
        differenceHigh = dividendHigh - divisorHigh;
        differenceLow = dividendLow - divisorLow;
        if (dividendLow < divisorLow)
            differenceHigh -= 1;
        if (differenceHigh < 0) {
            dividendHigh = dividendHigh + dividendHigh + (dividendLow >> 31);
            dividendLow = dividendLow + dividendLow;
        } else {
            if ((differenceHigh | differenceLow) == 0)
                return mp_signed_zeros[(u32)sign >> 31];
            dividendHigh = differenceHigh + differenceHigh + (differenceLow >> 31);
            dividendLow = differenceLow + differenceLow;
        }
    }
    differenceHigh = dividendHigh - divisorHigh;
    differenceLow = dividendLow - divisorLow;
    if (dividendLow < divisorLow)
        differenceHigh -= 1;
    if (differenceHigh >= 0) {
        dividendHigh = differenceHigh;
        dividendLow = differenceLow;
    }

    if ((dividendHigh | dividendLow) == 0)
        return mp_signed_zeros[(u32)sign >> 31];
    while (dividendHigh < 0x00100000) {
        dividendHigh = dividendHigh + dividendHigh + (dividendLow >> 31);
        dividendLow = dividendLow + dividendLow;
        divisorExponent -= 1;
    }
    if (divisorExponent >= -1022) {
        dividendHigh = ((dividendHigh - 0x00100000) | ((divisorExponent + 1023) << 20));
        do {
            DoubleBits_133228 result;
            result.words.high = dividendHigh | sign;
            result.words.low = dividendLow;
            dividend = result.value;
        } while (0);
    } else {
        shift = -1022 - divisorExponent;
        if (shift <= 20) {
            dividendLow = (dividendLow >> shift) | ((u32)dividendHigh << (32 - shift));
            dividendHigh >>= shift;
        } else if (shift <= 31) {
            dividendLow = (dividendHigh << (32 - shift)) | (dividendLow >> shift);
            dividendHigh = sign;
        } else {
            dividendLow = dividendHigh >> (shift - 32);
            dividendHigh = sign;
        }
        do {
            DoubleBits_133228 result;
            result.words.high = dividendHigh | sign;
            result.words.low = dividendLow;
            dividend = result.value;
        } while (0);
        dividend *= 1.0;
    }
    return dividend;
}
/* localdecomp:end func_00133228 */
TEXT_FILL(1);
/* localdecomp:start func_00133648 */
/* pow: Return base raised to power. Split the logarithm and product to retain precision and
 * use the parity of integer powers to determine the sign for negative bases. */
double func_00133648(double base, double power)
{
        double result,magnitude,logHigh,logLow,productHigh,productLow;
        double powerHigh,logMain,logTail,correction,signOrRatio,reduced,numerator,reciprocal,residual;
        s32 index,highWord,interval,integerKind,scale;
        s32 baseHigh,powerBits,baseMagnitude,powerMagnitude;
        u32 baseLow,powerLow;

        do { DoubleBits_133228 input; input.value = base; baseHigh = input.words.high; baseLow = input.words.low; } while (0);
        do { DoubleBits_133228 input; input.value = power; powerBits = input.words.high; powerLow = input.words.low; } while (0);
        baseMagnitude = baseHigh&0x7fffffff;  powerMagnitude = powerBits&0x7fffffff;

    /* y==zero: x**0 = 1 */
        if((powerMagnitude|powerLow)==0) return 1.0;

    /* +-NaN return x+y */
        if(baseMagnitude > 0x7ff00000 || ((baseMagnitude==0x7ff00000)&&(baseLow!=0)) ||
           powerMagnitude > 0x7ff00000 || ((powerMagnitude==0x7ff00000)&&(powerLow!=0)))
                return base+power;

    /* determine if y is an odd int when x < 0
     * yisint = 0       ... y is not an integer
     * yisint = 1       ... y is an odd int
     * yisint = 2       ... y is an even int
     */
        integerKind  = 0;
        if(baseHigh<0) {
            if(powerMagnitude>=0x43400000) integerKind = 2; /* even integer y */
            else if(powerMagnitude>=0x3ff00000) {
                interval = (powerMagnitude>>20)-0x3ff;        /* exponent */
                if(interval>20) {
                    highWord = powerLow>>(52-interval);
                    if((highWord<<(52-interval))==powerLow) integerKind = 2-(highWord&1);
                } else if(powerLow==0) {
                    highWord = powerMagnitude>>(20-interval);
                    if((highWord<<(20-interval))==powerMagnitude) integerKind = 2-(highWord&1);
                }
            }
        }

    /* special value of y */
        if(powerLow==0) {
            if (powerMagnitude==0x7ff00000) {       /* y is +-inf */
                if(((baseMagnitude-0x3ff00000)|baseLow)==0)
                    return  power - power;      /* inf**+-1 is NaN */
                else if (baseMagnitude >= 0x3ff00000)/* (|x|>1)**+-inf = inf,0 */
                    return (powerBits>=0)? power: 0.0;
                else                    /* (|x|<1)**-,+inf = inf,0 */
                    return (powerBits<0)?-power: 0.0;
            }
            if(powerMagnitude==0x3ff00000) {        /* y is  +-1 */
                if(powerBits<0) return 1.0/base; else return base;
            }
            if(powerBits==0x40000000) return base*base; /* y is  2 */
            if(powerBits==0x3fe00000) {        /* y is  0.5 */
                if(baseHigh>=0)       /* x >= +0 */
                return func_00134598(base);
            }
        }

        magnitude   = func_00136998(base);
    /* special value of x */
        if(baseLow==0) {
            if(baseMagnitude==0x7ff00000||baseMagnitude==0||baseMagnitude==0x3ff00000){
                result = magnitude;                 /*x is +-0,+-inf,+-1*/
                if(powerBits<0) result = 1.0/result;     /* z = (1/|x|) */
                if(baseHigh<0) {
                    if(((baseMagnitude-0x3ff00000)|integerKind)==0) {
                        result = (result-result)/(result-result); /* (-1)**non-int is NaN */
                    } else if(integerKind==1)
                        result = -result;         /* (x<0)**odd = -(|x|**odd) */
                }
                return result;
            }
        }

    /* (x<0)**(non-int) is NaN */
    /* CYGNUS LOCAL: This used to be
        if((((hx>>31)+1)|yisint)==0) return (x-x)/(x-x);
       but ANSI C says a right shift of a signed negative quantity is
       implementation defined.  */
        if(((((u32)baseHigh>>31)-1)|integerKind)==0) return (base-base)/(base-base);

    /* |y| is huge */
        if(powerMagnitude>0x41e00000) { /* if |y| > 2**31 */
            if(powerMagnitude>0x43f00000){  /* if |y| > 2**64, must o/uflow */
                if(baseMagnitude<=0x3fefffff) return (powerBits<0)? 1.0e300*1.0e300:1.0e-300*1.0e-300;
                if(baseMagnitude>=0x3ff00000) return (powerBits>0)? 1.0e300*1.0e300:1.0e-300*1.0e-300;
            }
        /* over/underflow if x is not close to one */
            if(baseMagnitude<0x3fefffff) return (powerBits<0)? 1.0e300*1.0e300:1.0e-300*1.0e-300;
            if(baseMagnitude>0x3ff00000) return (powerBits>0)? 1.0e300*1.0e300:1.0e-300*1.0e-300;
        /* now |1-x| is tiny <= 2**-20, suffice to compute
           log(x) by x-x^2/2+x^3/3-x^4/4 */
            reduced = base-1;            /* t has 20 trailing zeros */
            residual = (reduced*reduced)*(0.5-reduced*(0.3333333333333333333333-reduced*0.25));
            numerator = 1.44269502162933349609e+00*reduced;   /* ivln2_h has 21 sig. bits */
            reciprocal = reduced*1.92596299112661746887e-08-residual*1.44269504088896338700e+00;
            logMain = numerator+reciprocal;
            do { DoubleBits_133228 truncated; truncated.value = logMain; truncated.words.low = 0; logMain = truncated.value; } while (0);
            logTail = reciprocal-(logMain-numerator);
        } else {
            double ratioSquared,ratioHigh,ratioLow,sumHigh,sumLow;
            scale = 0;
        /* take care subnormal number */
            if(baseMagnitude<0x00100000)
                {magnitude *= 9007199254740992.0; scale -= 53; do { DoubleBits_133228 extract; extract.value = magnitude; baseMagnitude = extract.words.high; } while (0); }
            scale  += ((baseMagnitude)>>20)-0x3ff;
            highWord  = baseMagnitude&0x000fffff;
        /* determine interval */
            baseMagnitude = highWord|0x3ff00000;          /* normalize ix */
            if(highWord<=0x3988E) interval=0;         /* |x|<sqrt(3/2) */
            else if(highWord<0xBB67A) interval=1;     /* |x|<sqrt(3)   */
            else {interval=0;scale+=1;baseMagnitude -= 0x00100000;}
            do { DoubleBits_133228 assemble; assemble.value = magnitude; assemble.words.high = baseMagnitude; magnitude = assemble.value; } while (0);

        /* compute s = s_h+s_l = (x-1)/(x+1) or (x-1.5)/(x+1.5) */
            numerator = magnitude-mp_pow_centers[interval];               /* bp[0]=1.0, bp[1]=1.5 */
            reciprocal = 1.0/(magnitude+mp_pow_centers[interval]);
            signOrRatio = numerator*reciprocal;
            ratioHigh = signOrRatio;
            do { DoubleBits_133228 truncated; truncated.value = ratioHigh; truncated.words.low = 0; ratioHigh = truncated.value; } while (0);
        /* t_h=ax+bp[k] High */
            sumHigh = 0.0;
            do { DoubleBits_133228 assemble; assemble.value = sumHigh; assemble.words.high = ((baseMagnitude>>1)|0x20000000)+0x00080000+(interval<<18); sumHigh = assemble.value; } while (0);
            sumLow = magnitude - (sumHigh-mp_pow_centers[interval]);
            ratioLow = reciprocal*((numerator-ratioHigh*sumHigh)-ratioHigh*sumLow);
        /* compute log(ax) */
            ratioSquared = signOrRatio*signOrRatio;
            correction = ratioSquared*ratioSquared*(5.99999999999994648725e-01+ratioSquared*(4.28571428578550184252e-01+ratioSquared*(3.33333329818377432918e-01+ratioSquared*(2.72728123808534006489e-01+ratioSquared*(2.30660745775561754067e-01+ratioSquared*2.06975017800338417784e-01)))));
            correction += ratioLow*(ratioHigh+signOrRatio);
            ratioSquared  = ratioHigh*ratioHigh;
            sumHigh = 3.0+ratioSquared+correction;
            do { DoubleBits_133228 truncated; truncated.value = sumHigh; truncated.words.low = 0; sumHigh = truncated.value; } while (0);
            sumLow = correction-((sumHigh-3.0)-ratioSquared);
        /* u+v = s*(1+...) */
            numerator = ratioHigh*sumHigh;
            reciprocal = ratioLow*sumHigh+sumLow*signOrRatio;
        /* 2/(3log2)*(s+...) */
            productHigh = numerator+reciprocal;
            do { DoubleBits_133228 truncated; truncated.value = productHigh; truncated.words.low = 0; productHigh = truncated.value; } while (0);
            productLow = reciprocal-(productHigh-numerator);
            logHigh = 9.61796700954437255859e-01*productHigh;               /* cp_h+cp_l = 2/(3*log2) */
            logLow = (-7.02846165095275826516e-09)*productHigh+productLow*9.61796693925975554329e-01+mp_pow_log_low[interval];
        /* log2(ax) = (s+..)*2/(3*log2) = n + dp_h + z_h + z_l */
            reduced = (double)scale;
            logMain = (((logHigh+logLow)+mp_pow_log_high[interval])+reduced);
            do { DoubleBits_133228 truncated; truncated.value = logMain; truncated.words.low = 0; logMain = truncated.value; } while (0);
            logTail = logLow-(((logMain-reduced)-mp_pow_log_high[interval])-logHigh);
        }

        signOrRatio = 1.0; /* s (sign of result -ve**odd) = -1 else = 1 */
        if(((((u32)baseHigh>>31)-1)|(integerKind-1))==0)
            signOrRatio = -1.0;/* (-ve)**(odd int) */

    /* split up y into y1+y2 and compute (y1+y2)*(t1+t2) */
        powerHigh  = power;
        do { DoubleBits_133228 truncated; truncated.value = powerHigh; truncated.words.low = 0; powerHigh = truncated.value; } while (0);
        productLow = (power-powerHigh)*logMain+power*logTail;
        productHigh = powerHigh*logMain;
        result = productLow+productHigh;
        do { DoubleBits_133228 input; input.value = result; highWord = input.words.high; index = input.words.low; } while (0);
        if (highWord>=0x40900000) {                            /* z >= 1024 */
            if(((highWord-0x40900000)|index)!=0)                   /* if z > 1024 */
                return signOrRatio*1.0e300*1.0e300;                       /* overflow */
            else {
                if(productLow+8.0085662595372944372e-0017>result-productHigh) return signOrRatio*1.0e300*1.0e300;     /* overflow */
            }
        } else if((highWord&0x7fffffff)>=0x4090cc00 ) {        /* z <= -1075 */
            if(((highWord-0xc090cc00)|index)!=0)           /* z < -1075 */
                return signOrRatio*1.0e-300*1.0e-300;             /* underflow */
            else {
                if(productLow<=result-productHigh) return signOrRatio*1.0e-300*1.0e-300;      /* underflow */
            }
        }
    /*
     * compute 2**(p_h+p_l)
     */
        index = highWord&0x7fffffff;
        interval = (index>>20)-0x3ff;
        scale = 0;
        if(index>0x3fe00000) {              /* if |z| > 0.5, set n = [z+0.5] */
            scale = highWord+(0x00100000>>(interval+1));
            interval = ((scale&0x7fffffff)>>20)-0x3ff;     /* new k for n */
            reduced = 0.0;
            do { DoubleBits_133228 assemble; assemble.value = reduced; assemble.words.high = scale&~(0x000fffff>>interval); reduced = assemble.value; } while (0);
            scale = ((scale&0x000fffff)|0x00100000)>>(20-interval);
            if(highWord<0) scale = -scale;
            productHigh -= reduced;
        }
        reduced = productLow+productHigh;
        do { DoubleBits_133228 truncated; truncated.value = reduced; truncated.words.low = 0; reduced = truncated.value; } while (0);
        numerator = reduced*6.93147182464599609375e-01;
        reciprocal = (productLow-(reduced-productHigh))*6.93147180559945286227e-01+reduced*(-1.90465429995776804525e-09);
        result = numerator+reciprocal;
        residual = reciprocal-(result-numerator);
        reduced  = result*result;
        logMain  = result - reduced*(1.66666666666666019037e-01+reduced*((-2.77777777770155933842e-03)+reduced*(6.61375632143793436117e-05+reduced*((-1.65339022054652515390e-06)+reduced*4.13813679705723846039e-08))));
        correction  = (result*logMain)/(logMain-2.0)-(residual+result*residual);
        result  = 1.0-(correction-result);
        do { DoubleBits_133228 extract; extract.value = result; highWord = extract.words.high; } while (0);
        highWord += (scale<<20);
        if((highWord>>20)<=0) result = func_0011FA68(result,(int)scale);     /* subnormal output */
        else do { DoubleBits_133228 assemble; assemble.value = result; assemble.words.high = highWord; result = assemble.value; } while (0);
        return signOrRatio*result;
}
/* localdecomp:end func_00133648 */
TEXT_FILL(1);
/* localdecomp:start func_00134598 */
/* sqrt: Return the double square root of value. Normalize the significand and form successive
 * root bits by trial subtraction before rounding. */
double func_00134598(double value)
{
    double result;
    s32 signBit = (s32)0x80000000;
    u32 trialBit, candidateLow, sumLow, inputLow, rootLow;
    s32 inputHigh, sumHigh, rootHigh, exponent, candidateHigh, shift;

    do {
        DoubleBits_133228 input;
        input.value = value;
        inputHigh = input.words.high;
        inputLow = input.words.low;
    } while (0);

    if ((inputHigh & 0x7ff00000) == 0x7ff00000) {
        return value * value + value;
    }
    if (inputHigh <= 0) {
        if (((inputHigh & (~signBit)) | inputLow) == 0)
            return value;
        else if (inputHigh < 0)
            return (value - value) / (value - value);
    }
    exponent = (inputHigh >> 20);
    if (exponent == 0) {
        while (inputHigh == 0) {
            exponent -= 21;
            inputHigh |= (inputLow >> 11);
            inputLow <<= 21;
        }
        for (shift = 0; (inputHigh & 0x00100000) == 0; shift++)
            inputHigh <<= 1;
        exponent -= shift - 1;
        inputHigh |= (inputLow >> (32 - shift));
        inputLow <<= shift;
    }
    exponent -= 1023;
    inputHigh = (inputHigh & 0x000fffff) | 0x00100000;
    if (exponent & 1) {
        inputHigh += inputHigh + ((inputLow & signBit) >> 31);
        inputLow += inputLow;
    }
    exponent >>= 1;

    inputHigh += inputHigh + ((inputLow & signBit) >> 31);
    inputLow += inputLow;
    rootHigh = rootLow = sumHigh = sumLow = 0;
    trialBit = 0x00200000;

    while (trialBit != 0) {
        candidateHigh = sumHigh + trialBit;
        if (candidateHigh <= inputHigh) {
            sumHigh = candidateHigh + trialBit;
            inputHigh -= candidateHigh;
            rootHigh += trialBit;
        }
        inputHigh += inputHigh + ((inputLow & signBit) >> 31);
        inputLow += inputLow;
        trialBit >>= 1;
    }

    trialBit = signBit;
    while (trialBit != 0) {
        candidateLow = sumLow + trialBit;
        candidateHigh = sumHigh;
        if ((candidateHigh < inputHigh) || ((candidateHigh == inputHigh) && (candidateLow <= inputLow))) {
            sumLow = candidateLow + trialBit;
            if (((candidateLow & signBit) == signBit) && (sumLow & signBit) == 0)
                sumHigh += 1;
            inputHigh -= candidateHigh;
            if (inputLow < candidateLow)
                inputHigh -= 1;
            inputLow -= candidateLow;
            rootLow += trialBit;
        }
        inputHigh += inputHigh + ((inputLow & signBit) >> 31);
        inputLow += inputLow;
        trialBit >>= 1;
    }

    if ((inputHigh | inputLow) != 0) {
        result = 1.0 - 1.0e-300;
        if (result >= 1.0) {
            result = 1.0 + 1.0e-300;
            if (rootLow == (u32)0xffffffff) {
                rootLow = 0;
                rootHigh += 1;
            } else if (result > 1.0) {
                if (rootLow == (u32)0xfffffffe)
                    rootHigh += 1;
                rootLow += 2;
            } else
                rootLow += (rootLow & 1);
        }
    }
    inputHigh = (rootHigh >> 1) + 0x3fe00000;
    inputLow = rootLow >> 1;
    if ((rootHigh & 1) == 1)
        inputLow |= signBit;
    inputHigh += (exponent << 20);
    do {
        DoubleBits_133228 output;
        output.words.high = inputHigh;
        output.words.low = inputLow;
        result = output.value;
    } while (0);
    return result;
}
/* localdecomp:end func_00134598 */
TEXT_FILL(1);
