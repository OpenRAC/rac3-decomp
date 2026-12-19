#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern float func_00135E08(float);
extern float func_00136B80(float);
extern float func_0011FCE8(float, s32);
extern const float D_001B4DC8[];
extern const float D_001B4DD0[];
extern const float D_001B4DD8[];

extern float D_001B4DC0;
/* expf and powf load FLT_MAX from different read-only pools. */
extern const float D_001B4D78;
extern float D_001B4D40[];
extern float D_001B4D50[];
extern float D_001B4D58[];
extern float D_001B4DA8;
extern const float D_001B4E4C;
extern float func_00134EB0(float);

/* localdecomp:start func_001348B8 */
float func_001348B8(float x)
{
    float t, w, p, q, c, r, s;
    s32 hx, ix;

    do {
        union { float f; u32 i; } gf;
        gf.f = x;
        hx = gf.i;
    } while (0);
    ix = hx & 0x7fffffff;
    if (ix == 0x3f800000) {
        return x * 1.5707962513e+00f + x * 7.5497894159e-08f;
    } else if (ix > 0x3f800000) {
        return (x - x) / (x - x);
    } else if (ix < 0x3f000000) {
        if (ix < 0x32000000) {
            if (1.000e+30f + x > 1.0f)
                return x;
        } else {
            t = x * x;
            p = t * (1.6666667163e-01f + t * (-3.2556581497e-01f + t * (2.0121252537e-01f + t * (-4.0055535734e-02f + t * (7.9153501429e-04f + t * 3.4793309169e-05f)))));
            q = 1.0f + t * (-2.4033949375e+00f + t * (2.0209457874e+00f + t * (-6.8828397989e-01f + t * 7.7038154006e-02f)));
            w = p / q;
            return x + x * w;
        }
    }
    w = 1.0f - func_00136B80(x);
    t = w * (float)0.5;
    p = t * (1.6666667163e-01f + t * (-3.2556581497e-01f + t * (2.0121252537e-01f + t * (-4.0055535734e-02f + t * (7.9153501429e-04f + t * 3.4793309169e-05f)))));
    q = 1.0f + t * (-2.4033949375e+00f + t * (2.0209457874e+00f + t * (-6.8828397989e-01f + t * 7.7038154006e-02f)));
    s = func_00135E08(t);
    if (ix >= 0x3F79999A) {
        w = p / q;
        t = 1.5707962513e+00f - ((float)2.0 * (s + s * w) - 7.5497894159e-08f);
    } else {
        s32 iw;
        w = s;
        do {
            union { float f; u32 i; } gf;
            gf.f = w;
            iw = gf.i;
        } while (0);
        do {
            union { float f; u32 i; } sf;
            sf.i = iw & 0xfffff000;
            w = sf.f;
        } while (0);
        c = (t - w * w) / (s + w);
        r = p / q;
        p = (float)2.0 * s * r - (7.5497894159e-08f - (float)2.0 * c);
        q = 7.8539818525e-01f - (float)2.0 * w;
        t = 7.8539818525e-01f - (p - q);
    }
    if (hx > 0)
        return t;
    else
        return -t;
}
/* localdecomp:end func_001348B8 */
/* localdecomp:start func_00134C58 */
float func_00134C58(float x) {
    float y, hi, lo, c, t;
    s32 k, xsb, sx;
    u32 hx;

    do {
        union { float f; u32 i; } gf;
        gf.f = x;
        sx = gf.i;
    } while (0);
    xsb = (sx >> 31) & 1;
    hx = sx & 0x7FFFFFFF;

    if (sx > 0x42B2D4FC) {
        return D_001B4D78;
    }
    if (sx < 0 && hx > 0x42AEAC50) {
        return 7.8886090522e-31f * 7.8886090522e-31f;
    }

    if (hx > 0x3EB17218) {
        if (hx < 0x3F851592) {
            hi = x - D_001B4D50[xsb];
            lo = D_001B4D58[xsb];
            k = 1 - xsb - xsb;
        } else {
            k = 1.4426950216e+00f * x + D_001B4D40[xsb];
            t = k;
            hi = x - t * D_001B4D50[0];
            lo = t * D_001B4D58[0];
        }
        x = hi - lo;
    } else if (hx < 0x31800000) {
        if (1.0e+30f + x > 1.0f) {
            return 1.0f + x;
        }
    } else {
        k = 0;
    }

    t = x * x;
    c = x - t * (1.6666667163e-01f + t * (-2.7777778450e-03f + t * (6.6137559770e-05f + t * (-1.6533901999e-06f + t * 4.1381369442e-08f))));
    if (k == 0) {
        return 1.0f - ((x * c) / (c - (float)2.0) - x);
    } else {
        y = 1.0f - ((lo - (x * c) / ((float)2.0 - c)) - hi);
    }
    if (k >= -125) {
        u32 hy;
        do {
            union { float f; u32 i; } gf;
            gf.f = y;
            hy = gf.i;
        } while (0);
        do {
            union { float f; u32 i; } sf;
            sf.i = hy + (k << 23);
            y = sf.f;
        } while (0);
        return y;
    } else {
        u32 hy;
        do {
            union { float f; u32 i; } gf;
            gf.f = y;
            hy = gf.i;
        } while (0);
        do {
            union { float f; u32 i; } sf;
            sf.i = hy + ((k + 100) << 23);
            y = sf.f;
        } while (0);
        return y * 7.8886090522e-31f;
    }
}
/* localdecomp:end func_00134C58 */
TEXT_FILL(1);
/* localdecomp:start func_00134EB0 */
float func_00134EB0(float x) {
    float hfsq, f, s, z, R, w, t1, t2, dk;
    s32 k, ix, i, j;

    do {
        union { float f; u32 i; } gf;
        gf.f = x;
        ix = gf.i;
    } while (0);
    k = 0;
    if ((ix & 0x7FFFFFFF) < 0x00800000) {
        return D_001B4DA8;
    }
    if (ix < 0) {
        return (x - x) / 0.0f;
    }
    k += (ix >> 23) - 127;
    ix &= 0x007FFFFF;
    i = (ix + (0x95F64 << 3)) & 0x800000;
    do {
        union { float f; u32 i; } sf;
        sf.i = ix | (i ^ 0x3F800000);
        x = sf.f;
    } while (0);
    k += (i >> 23);
    f = x - (float)1.0;
    if ((0x007FFFFF & (15 + ix)) < 16) {
        if (f == 0.0f) {
            if (k == 0) {
                return 0.0f;
            } else {
                dk = (float)k;
                return dk * 6.9313812256e-01f + dk * 9.0580006145e-06f;
            }
        }
        R = f * f * ((float)0.5 - (float)0.33333333333333333 * f);
        if (k == 0) {
            return f - R;
        } else {
            dk = (float)k;
            return dk * 6.9313812256e-01f - ((R - dk * 9.0580006145e-06f) - f);
        }
    }
    s = f / ((float)2.0 + f);
    dk = (float)k;
    z = s * s;
    i = ix - (0x6147A << 3);
    w = z * z;
    j = (0x6B851 << 3) - ix;
    t1 = w * (4.0000000596e-01f + w * (2.2222198546e-01f + w * 1.5313838422e-01f));
    t2 = z * (6.6666668653e-01f + w * (2.8571429849e-01f + w * (1.8183572590e-01f + w * 1.4798198640e-01f)));
    i |= j;
    R = t2 + t1;
    if (i > 0) {
        hfsq = (float)0.5 * f * f;
        if (k == 0) {
            return f - (hfsq - s * (hfsq + R));
        } else {
            return dk * 6.9313812256e-01f - ((hfsq - (s * (hfsq + R) + dk * 9.0580006145e-06f)) - f);
        }
    } else {
        if (k == 0) {
            return f - s * (f - R);
        } else {
            return dk * 6.9313812256e-01f - ((s * (f - R) - dk * 9.0580006145e-06f) - f);
        }
    }
}
/* localdecomp:end func_00134EB0 */
/* localdecomp:start func_00135190 */
float func_00135190(float x) {
    float y, z;
    s32 i, k, hx;
    do {
        union { float f; u32 i; } gf;
        gf.f = x;
        hx = gf.i;
    } while (0);
    k = 0;
    if ((hx & 0x7FFFFFFF) < 0x00800000) {
        return D_001B4DC0;
    }
    if (hx < 0) {
        return (x - x) / 0.0f;
    }
    k += (hx >> 23) - 127;
    i = ((u32)k & 0x80000000) >> 31;
    hx = (hx & 0x007FFFFF) | ((0x7F - i) << 23);
    y = (float)(k + i);
    do {
        union { float f; u32 i; } sf;
        sf.i = hx;
        x = sf.f;
    } while (0);
    z = y * 7.9034151668e-07f + 4.3429449201e-01f * func_00134EB0(x);
    return z + y * 3.0102920532e-01f;
}
/* localdecomp:end func_00135190 */
TEXT_FILL(1);
/* localdecomp:start func_00135278 */
float func_00135278(float x, float y)
{
        float z,ax,z_h,z_l,p_h,p_l;
        float y1,t1,t2,r,s,t,u,v,w;
        s32 i,j,k,yisint,n;
        s32 hx,hy,ix,iy,is;

        do { union { float f; u32 i; } gf; gf.f = x; hx = gf.i; } while (0);
        do { union { float f; u32 i; } gf; gf.f = y; hy = gf.i; } while (0);
        ix = hx&0x7fffffff;  iy = hy&0x7fffffff;

    /* y==zero: x**0 = 1 */
        if(iy<0x00800000) return 1.0f;

    /* no NaN test: this libm is built with _FLT_LARGEST_EXPONENT_IS_NORMAL */

    /* determine if y is an odd int when x < 0
     * yisint = 0       ... y is not an integer
     * yisint = 1       ... y is an odd int
     * yisint = 2       ... y is an even int
     */
        yisint  = 0;
        if(hx<0) {
            if(iy>=0x4b800000) yisint = 2; /* even integer y */
            else if(iy>=0x3f800000) {
                k = (iy>>23)-0x7f;         /* exponent */
                j = iy>>(23-k);
                if((j<<(23-k))==iy) yisint = 2-(j&1);
            }
        }

    /* special value of y */
        if(iy==0x3f800000) {    /* y is  +-1 */
            if(hy<0) return 1.0f/x; else return x;
        }
        if(hy==0x40000000) return x*x; /* y is  2 */
        if(hy==0x3f000000) {    /* y is  0.5 */
            if(hx>=0)   /* x >= +0 */
            return func_00135E08(x);
        }

        ax   = func_00136B80(x);
    /* special value of x */
        if(ix<0x00800000||ix==0x3f800000){
            z = ax;                     /*x is +-0,+-inf,+-1*/
            if(hy<0) z = 1.0f/z;        /* z = (1/|x|) */
            if(hx<0) {
                if(((ix-0x3f800000)|yisint)==0) {
                    z = (z-z)/(z-z); /* (-1)**non-int is NaN */
                } else if(yisint==1)
                    z = -z;             /* (x<0)**odd = -(|x|**odd) */
            }
            return z;
        }

    /* (x<0)**(non-int) is NaN */
        if(((((u32)hx>>31)-1)|yisint)==0) return (x-x)/(x-x);

    /* |y| is huge */
        if(iy>0x4d000000) { /* if |y| > 2**27 */
        /* over/underflow if x is not close to one */
            if(ix<0x3f7ffff8) return (hy<0)? D_001B4E4C:1.0e-30f*1.0e-30f;
            if(ix>0x3f800007) return (hy>0)? D_001B4E4C:1.0e-30f*1.0e-30f;
        /* now |1-x| is tiny <= 2**-20, suffice to compute
           log(x) by x-x^2/2+x^3/3-x^4/4 */
            t = x-1;            /* t has 20 trailing zeros */
            w = (t*t)*((float)0.5-t*((float)0.333333333333-t*(float)0.25));
            u = 1.4426879883e+00f*t;    /* ivln2_h has 16 sig. bits */
            v = t*7.0526075433e-06f-w*1.4426950216e+00f;
            t1 = u+v;
            do { union { float f; u32 i; } gf; gf.f = t1; is = gf.i; } while (0);
            do { union { float f; u32 i; } sf; sf.i = is&0xfffff000; t1 = sf.f; } while (0);
            t2 = v-(t1-u);
        } else {
            float s2,s_h,s_l,t_h,t_l;
            n = 0;
            n  += ((ix)>>23)-0x7f;
            j  = ix&0x007fffff;
        /* determine interval */
            ix = j|0x3f800000;          /* normalize ix */
            if(j<=0x1cc471) k=0;        /* |x|<sqrt(3/2) */
            else if(j<0x5db3d7) k=1;    /* |x|<sqrt(3)   */
            else {k=0;n+=1;ix -= 0x00800000;}
            do { union { float f; u32 i; } sf; sf.i = ix; ax = sf.f; } while (0);

        /* compute s = s_h+s_l = (x-1)/(x+1) or (x-1.5)/(x+1.5) */
            u = ax-D_001B4DC8[k];               /* bp[0]=1.0, bp[1]=1.5 */
            v = 1.0f/(ax+D_001B4DC8[k]);
            s = u*v;
            s_h = s;
            do { union { float f; u32 i; } gf; gf.f = s_h; is = gf.i; } while (0);
            do { union { float f; u32 i; } sf; sf.i = is&0xfffff000; s_h = sf.f; } while (0);
        /* t_h=ax+bp[k] High */
            do { union { float f; u32 i; } sf; sf.i = ((ix>>1)|0x20000000)+0x0040000+(k<<21); t_h = sf.f; } while (0);
            t_l = ax - (t_h-D_001B4DC8[k]);
            s_l = v*((u-s_h*t_h)-s_h*t_l);
        /* compute log(ax) */
            s2 = s*s;
            r = s2*s2*(6.0000002384e-01f+s2*(4.2857143283e-01f+s2*(3.3333334327e-01f+s2*(2.7272811532e-01f+s2*(2.3066075146e-01f+s2*2.0697501302e-01f)))));
            r += s_l*(s_h+s);
            s2  = s_h*s_h;
            t_h = (float)3.0+s2+r;
            do { union { float f; u32 i; } gf; gf.f = t_h; is = gf.i; } while (0);
            do { union { float f; u32 i; } sf; sf.i = is&0xfffff000; t_h = sf.f; } while (0);
            t_l = r-((t_h-(float)3.0)-s2);
        /* u+v = s*(1+...) */
            u = s_h*t_h;
            v = s_l*t_h+t_l*s;
        /* 2/(3log2)*(s+...) */
            p_h = u+v;
            do { union { float f; u32 i; } gf; gf.f = p_h; is = gf.i; } while (0);
            do { union { float f; u32 i; } sf; sf.i = is&0xfffff000; p_h = sf.f; } while (0);
            p_l = v-(p_h-u);
            z_h = 9.6179199219e-01f*p_h;                /* cp_h+cp_l = 2/(3*log2) */
            z_l = 4.7017383622e-06f*p_h+p_l*9.6179670095e-01f+D_001B4DD8[k];
        /* log2(ax) = (s+..)*2/(3*log2) = n + dp_h + z_h + z_l */
            t = (float)n;
            t1 = (((z_h+z_l)+D_001B4DD0[k])+t);
            do { union { float f; u32 i; } gf; gf.f = t1; is = gf.i; } while (0);
            do { union { float f; u32 i; } sf; sf.i = is&0xfffff000; t1 = sf.f; } while (0);
            t2 = z_l-(((t1-t)-D_001B4DD0[k])-z_h);
        }

        s = 1.0f; /* s (sign of result -ve**odd) = -1 else = 1 */
        if(((((u32)hx>>31)-1)|(yisint-1))==0)
            s = -1.0f;  /* (-ve)**(odd int) */

    /* split up y into y1+y2 and compute (y1+y2)*(t1+t2) */
        do { union { float f; u32 i; } gf; gf.f = y; is = gf.i; } while (0);
        do { union { float f; u32 i; } sf; sf.i = is&0xfffff000; y1 = sf.f; } while (0);
        p_l = (y-y1)*t1+y*t2;
        p_h = y1*t1;
        z = p_l+p_h;
        do { union { float f; u32 i; } gf; gf.f = z; j = gf.i; } while (0);
        i = j&0x7fffffff;
        if (j>0) {
            if (i>0x43010000)
                return s*1.0e30f*1.0e30f;                       /* overflow */
            else if (i==0x43010000)
                if(p_l+4.2995665694e-08f>z-p_h) return s*1.0e30f*1.0e30f;       /* overflow */
        } else {
            if (i>0x42fc0000)
                return s*1.0e-30f*1.0e-30f;                     /* underflow */
            else if (i==0x42fc0000)
                if(p_l<=z-p_h) return s*1.0e-30f*1.0e-30f;      /* underflow */
        }
    /*
     * compute 2**(p_h+p_l)
     */
        k = (i>>23)-0x7f;
        n = 0;
        if(i>0x3f000000) {              /* if |z| > 0.5, set n = [z+0.5] */
            n = j+(0x00800000>>(k+1));
            k = ((n&0x7fffffff)>>23)-0x7f;      /* new k for n */
            do { union { float f; u32 i; } sf; sf.i = n&~(0x007fffff>>k); t = sf.f; } while (0);
            n = ((n&0x007fffff)|0x00800000)>>(23-k);
            if(j<0) n = -n;
            p_h -= t;
        }
        t = p_l+p_h;
        do { union { float f; u32 i; } gf; gf.f = t; is = gf.i; } while (0);
        do { union { float f; u32 i; } sf; sf.i = is&0xfffff000; t = sf.f; } while (0);
        u = t*6.93145752e-01f;
        v = (p_l-(t-p_h))*6.9314718246e-01f+t*1.42860654e-06f;
        z = u+v;
        w = v-(z-u);
        t  = z*z;
        t1  = z - t*(1.6666667163e-01f+t*((-2.7777778450e-03f)+t*(6.6137559770e-05f+t*((-1.6533901999e-06f)+t*4.1381369442e-08f))));
        r  = (z*t1)/(t1-2.0f)-(w+z*w);
        z  = 1.0f-(r-z);
        do { union { float f; u32 i; } gf; gf.f = z; j = gf.i; } while (0);
        j += (n<<23);
        if((j>>23)<=0) z = func_0011FCE8(z,(int)n);     /* subnormal output */
        else do { union { float f; u32 i; } sf; sf.i = j; z = sf.f; } while (0);
        return s*z;
}
/* localdecomp:end func_00135278 */
