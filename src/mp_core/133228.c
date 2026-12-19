#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef union {
    double d;
    struct {
        u32 lsw;
        u32 msw;
    } w;
} Dbl_133228;
extern const double D_001B4B58[];
extern const double D_001B4B68[];
extern const double D_001B4B78[];
extern const double D_001B4B88[];
extern double func_00136998(double);
extern double func_0011FA68(double, s32);
double func_00134598(double x);

/* localdecomp:start func_00133228 */
double func_00133228(double x, double y)
{
    s32 n, hx, hy, hz, ix, iy, sx, i;
    u32 lx, ly, lz;

    do {
        Dbl_133228 ew;
        ew.d = x;
        hx = ew.w.msw;
        lx = ew.w.lsw;
    } while (0);
    do {
        Dbl_133228 ew;
        ew.d = y;
        hy = ew.w.msw;
        ly = ew.w.lsw;
    } while (0);
    sx = hx & 0x80000000;
    hx ^= sx;
    hy &= 0x7fffffff;

    if ((hy | ly) == 0 || (hx >= 0x7ff00000) || ((hy | ((ly | -ly) >> 31)) > 0x7ff00000))
        return (x * y) / (x * y);
    if (hx <= hy) {
        if ((hx < hy) || (lx < ly))
            return x;
        if (lx == ly)
            return D_001B4B58[(u32)sx >> 31];
    }

    if (hx < 0x00100000) {
        if (hx == 0) {
            for (ix = -1043, i = lx; i > 0; i <<= 1)
                ix -= 1;
        } else {
            for (ix = -1022, i = (hx << 11); i > 0; i <<= 1)
                ix -= 1;
        }
    } else
        ix = (hx >> 20) - 1023;

    if (hy < 0x00100000) {
        if (hy == 0) {
            for (iy = -1043, i = ly; i > 0; i <<= 1)
                iy -= 1;
        } else {
            for (iy = -1022, i = (hy << 11); i > 0; i <<= 1)
                iy -= 1;
        }
    } else
        iy = (hy >> 20) - 1023;

    if (ix >= -1022)
        hx = 0x00100000 | (0x000fffff & hx);
    else {
        n = -1022 - ix;
        if (n <= 31) {
            hx = (hx << n) | (lx >> (32 - n));
            lx <<= n;
        } else {
            hx = lx << (n - 32);
            lx = 0;
        }
    }
    if (iy >= -1022)
        hy = 0x00100000 | (0x000fffff & hy);
    else {
        n = -1022 - iy;
        if (n <= 31) {
            hy = (hy << n) | (ly >> (32 - n));
            ly <<= n;
        } else {
            hy = ly << (n - 32);
            ly = 0;
        }
    }

    n = ix - iy;
    while (n--) {
        hz = hx - hy;
        lz = lx - ly;
        if (lx < ly)
            hz -= 1;
        if (hz < 0) {
            hx = hx + hx + (lx >> 31);
            lx = lx + lx;
        } else {
            if ((hz | lz) == 0)
                return D_001B4B58[(u32)sx >> 31];
            hx = hz + hz + (lz >> 31);
            lx = lz + lz;
        }
    }
    hz = hx - hy;
    lz = lx - ly;
    if (lx < ly)
        hz -= 1;
    if (hz >= 0) {
        hx = hz;
        lx = lz;
    }

    if ((hx | lx) == 0)
        return D_001B4B58[(u32)sx >> 31];
    while (hx < 0x00100000) {
        hx = hx + hx + (lx >> 31);
        lx = lx + lx;
        iy -= 1;
    }
    if (iy >= -1022) {
        hx = ((hx - 0x00100000) | ((iy + 1023) << 20));
        do {
            Dbl_133228 iw;
            iw.w.msw = hx | sx;
            iw.w.lsw = lx;
            x = iw.d;
        } while (0);
    } else {
        n = -1022 - iy;
        if (n <= 20) {
            lx = (lx >> n) | ((u32)hx << (32 - n));
            hx >>= n;
        } else if (n <= 31) {
            lx = (hx << (32 - n)) | (lx >> n);
            hx = sx;
        } else {
            lx = hx >> (n - 32);
            hx = sx;
        }
        do {
            Dbl_133228 iw;
            iw.w.msw = hx | sx;
            iw.w.lsw = lx;
            x = iw.d;
        } while (0);
        x *= 1.0;
    }
    return x;
}
/* localdecomp:end func_00133228 */
TEXT_FILL(1);
/* localdecomp:start func_00133648 */
double func_00133648(double x, double y)
{
        double z,ax,z_h,z_l,p_h,p_l;
        double y1,t1,t2,r,s,t,u,v,w;
        s32 i,j,k,yisint,n;
        s32 hx,hy,ix,iy;
        u32 lx,ly;

        do { Dbl_133228 ew; ew.d = x; hx = ew.w.msw; lx = ew.w.lsw; } while (0);
        do { Dbl_133228 ew; ew.d = y; hy = ew.w.msw; ly = ew.w.lsw; } while (0);
        ix = hx&0x7fffffff;  iy = hy&0x7fffffff;

    /* y==zero: x**0 = 1 */
        if((iy|ly)==0) return 1.0;

    /* +-NaN return x+y */
        if(ix > 0x7ff00000 || ((ix==0x7ff00000)&&(lx!=0)) ||
           iy > 0x7ff00000 || ((iy==0x7ff00000)&&(ly!=0)))
                return x+y;

    /* determine if y is an odd int when x < 0
     * yisint = 0       ... y is not an integer
     * yisint = 1       ... y is an odd int
     * yisint = 2       ... y is an even int
     */
        yisint  = 0;
        if(hx<0) {
            if(iy>=0x43400000) yisint = 2; /* even integer y */
            else if(iy>=0x3ff00000) {
                k = (iy>>20)-0x3ff;        /* exponent */
                if(k>20) {
                    j = ly>>(52-k);
                    if((j<<(52-k))==ly) yisint = 2-(j&1);
                } else if(ly==0) {
                    j = iy>>(20-k);
                    if((j<<(20-k))==iy) yisint = 2-(j&1);
                }
            }
        }

    /* special value of y */
        if(ly==0) {
            if (iy==0x7ff00000) {       /* y is +-inf */
                if(((ix-0x3ff00000)|lx)==0)
                    return  y - y;      /* inf**+-1 is NaN */
                else if (ix >= 0x3ff00000)/* (|x|>1)**+-inf = inf,0 */
                    return (hy>=0)? y: 0.0;
                else                    /* (|x|<1)**-,+inf = inf,0 */
                    return (hy<0)?-y: 0.0;
            }
            if(iy==0x3ff00000) {        /* y is  +-1 */
                if(hy<0) return 1.0/x; else return x;
            }
            if(hy==0x40000000) return x*x; /* y is  2 */
            if(hy==0x3fe00000) {        /* y is  0.5 */
                if(hx>=0)       /* x >= +0 */
                return func_00134598(x);
            }
        }

        ax   = func_00136998(x);
    /* special value of x */
        if(lx==0) {
            if(ix==0x7ff00000||ix==0||ix==0x3ff00000){
                z = ax;                 /*x is +-0,+-inf,+-1*/
                if(hy<0) z = 1.0/z;     /* z = (1/|x|) */
                if(hx<0) {
                    if(((ix-0x3ff00000)|yisint)==0) {
                        z = (z-z)/(z-z); /* (-1)**non-int is NaN */
                    } else if(yisint==1)
                        z = -z;         /* (x<0)**odd = -(|x|**odd) */
                }
                return z;
            }
        }

    /* (x<0)**(non-int) is NaN */
    /* CYGNUS LOCAL: This used to be
        if((((hx>>31)+1)|yisint)==0) return (x-x)/(x-x);
       but ANSI C says a right shift of a signed negative quantity is
       implementation defined.  */
        if(((((u32)hx>>31)-1)|yisint)==0) return (x-x)/(x-x);

    /* |y| is huge */
        if(iy>0x41e00000) { /* if |y| > 2**31 */
            if(iy>0x43f00000){  /* if |y| > 2**64, must o/uflow */
                if(ix<=0x3fefffff) return (hy<0)? 1.0e300*1.0e300:1.0e-300*1.0e-300;
                if(ix>=0x3ff00000) return (hy>0)? 1.0e300*1.0e300:1.0e-300*1.0e-300;
            }
        /* over/underflow if x is not close to one */
            if(ix<0x3fefffff) return (hy<0)? 1.0e300*1.0e300:1.0e-300*1.0e-300;
            if(ix>0x3ff00000) return (hy>0)? 1.0e300*1.0e300:1.0e-300*1.0e-300;
        /* now |1-x| is tiny <= 2**-20, suffice to compute
           log(x) by x-x^2/2+x^3/3-x^4/4 */
            t = x-1;            /* t has 20 trailing zeros */
            w = (t*t)*(0.5-t*(0.3333333333333333333333-t*0.25));
            u = 1.44269502162933349609e+00*t;   /* ivln2_h has 21 sig. bits */
            v = t*1.92596299112661746887e-08-w*1.44269504088896338700e+00;
            t1 = u+v;
            do { Dbl_133228 sl; sl.d = t1; sl.w.lsw = 0; t1 = sl.d; } while (0);
            t2 = v-(t1-u);
        } else {
            double s2,s_h,s_l,t_h,t_l;
            n = 0;
        /* take care subnormal number */
            if(ix<0x00100000)
                {ax *= 9007199254740992.0; n -= 53; do { Dbl_133228 gh; gh.d = ax; ix = gh.w.msw; } while (0); }
            n  += ((ix)>>20)-0x3ff;
            j  = ix&0x000fffff;
        /* determine interval */
            ix = j|0x3ff00000;          /* normalize ix */
            if(j<=0x3988E) k=0;         /* |x|<sqrt(3/2) */
            else if(j<0xBB67A) k=1;     /* |x|<sqrt(3)   */
            else {k=0;n+=1;ix -= 0x00100000;}
            do { Dbl_133228 sh; sh.d = ax; sh.w.msw = ix; ax = sh.d; } while (0);

        /* compute s = s_h+s_l = (x-1)/(x+1) or (x-1.5)/(x+1.5) */
            u = ax-D_001B4B68[k];               /* bp[0]=1.0, bp[1]=1.5 */
            v = 1.0/(ax+D_001B4B68[k]);
            s = u*v;
            s_h = s;
            do { Dbl_133228 sl; sl.d = s_h; sl.w.lsw = 0; s_h = sl.d; } while (0);
        /* t_h=ax+bp[k] High */
            t_h = 0.0;
            do { Dbl_133228 sh; sh.d = t_h; sh.w.msw = ((ix>>1)|0x20000000)+0x00080000+(k<<18); t_h = sh.d; } while (0);
            t_l = ax - (t_h-D_001B4B68[k]);
            s_l = v*((u-s_h*t_h)-s_h*t_l);
        /* compute log(ax) */
            s2 = s*s;
            r = s2*s2*(5.99999999999994648725e-01+s2*(4.28571428578550184252e-01+s2*(3.33333329818377432918e-01+s2*(2.72728123808534006489e-01+s2*(2.30660745775561754067e-01+s2*2.06975017800338417784e-01)))));
            r += s_l*(s_h+s);
            s2  = s_h*s_h;
            t_h = 3.0+s2+r;
            do { Dbl_133228 sl; sl.d = t_h; sl.w.lsw = 0; t_h = sl.d; } while (0);
            t_l = r-((t_h-3.0)-s2);
        /* u+v = s*(1+...) */
            u = s_h*t_h;
            v = s_l*t_h+t_l*s;
        /* 2/(3log2)*(s+...) */
            p_h = u+v;
            do { Dbl_133228 sl; sl.d = p_h; sl.w.lsw = 0; p_h = sl.d; } while (0);
            p_l = v-(p_h-u);
            z_h = 9.61796700954437255859e-01*p_h;               /* cp_h+cp_l = 2/(3*log2) */
            z_l = (-7.02846165095275826516e-09)*p_h+p_l*9.61796693925975554329e-01+D_001B4B88[k];
        /* log2(ax) = (s+..)*2/(3*log2) = n + dp_h + z_h + z_l */
            t = (double)n;
            t1 = (((z_h+z_l)+D_001B4B78[k])+t);
            do { Dbl_133228 sl; sl.d = t1; sl.w.lsw = 0; t1 = sl.d; } while (0);
            t2 = z_l-(((t1-t)-D_001B4B78[k])-z_h);
        }

        s = 1.0; /* s (sign of result -ve**odd) = -1 else = 1 */
        if(((((u32)hx>>31)-1)|(yisint-1))==0)
            s = -1.0;/* (-ve)**(odd int) */

    /* split up y into y1+y2 and compute (y1+y2)*(t1+t2) */
        y1  = y;
        do { Dbl_133228 sl; sl.d = y1; sl.w.lsw = 0; y1 = sl.d; } while (0);
        p_l = (y-y1)*t1+y*t2;
        p_h = y1*t1;
        z = p_l+p_h;
        do { Dbl_133228 ew; ew.d = z; j = ew.w.msw; i = ew.w.lsw; } while (0);
        if (j>=0x40900000) {                            /* z >= 1024 */
            if(((j-0x40900000)|i)!=0)                   /* if z > 1024 */
                return s*1.0e300*1.0e300;                       /* overflow */
            else {
                if(p_l+8.0085662595372944372e-0017>z-p_h) return s*1.0e300*1.0e300;     /* overflow */
            }
        } else if((j&0x7fffffff)>=0x4090cc00 ) {        /* z <= -1075 */
            if(((j-0xc090cc00)|i)!=0)           /* z < -1075 */
                return s*1.0e-300*1.0e-300;             /* underflow */
            else {
                if(p_l<=z-p_h) return s*1.0e-300*1.0e-300;      /* underflow */
            }
        }
    /*
     * compute 2**(p_h+p_l)
     */
        i = j&0x7fffffff;
        k = (i>>20)-0x3ff;
        n = 0;
        if(i>0x3fe00000) {              /* if |z| > 0.5, set n = [z+0.5] */
            n = j+(0x00100000>>(k+1));
            k = ((n&0x7fffffff)>>20)-0x3ff;     /* new k for n */
            t = 0.0;
            do { Dbl_133228 sh; sh.d = t; sh.w.msw = n&~(0x000fffff>>k); t = sh.d; } while (0);
            n = ((n&0x000fffff)|0x00100000)>>(20-k);
            if(j<0) n = -n;
            p_h -= t;
        }
        t = p_l+p_h;
        do { Dbl_133228 sl; sl.d = t; sl.w.lsw = 0; t = sl.d; } while (0);
        u = t*6.93147182464599609375e-01;
        v = (p_l-(t-p_h))*6.93147180559945286227e-01+t*(-1.90465429995776804525e-09);
        z = u+v;
        w = v-(z-u);
        t  = z*z;
        t1  = z - t*(1.66666666666666019037e-01+t*((-2.77777777770155933842e-03)+t*(6.61375632143793436117e-05+t*((-1.65339022054652515390e-06)+t*4.13813679705723846039e-08))));
        r  = (z*t1)/(t1-2.0)-(w+z*w);
        z  = 1.0-(r-z);
        do { Dbl_133228 gh; gh.d = z; j = gh.w.msw; } while (0);
        j += (n<<20);
        if((j>>20)<=0) z = func_0011FA68(z,(int)n);     /* subnormal output */
        else do { Dbl_133228 sh; sh.d = z; sh.w.msw = j; z = sh.d; } while (0);
        return s*z;
}
/* localdecomp:end func_00133648 */
TEXT_FILL(1);
/* localdecomp:start func_00134598 */
double func_00134598(double x)
{
    double z;
    s32 sign = (s32)0x80000000;
    u32 r, t1, s1, ix1, q1;
    s32 ix0, s0, q, m, t, i;

    do {
        Dbl_133228 ew;
        ew.d = x;
        ix0 = ew.w.msw;
        ix1 = ew.w.lsw;
    } while (0);

    if ((ix0 & 0x7ff00000) == 0x7ff00000) {
        return x * x + x;
    }
    if (ix0 <= 0) {
        if (((ix0 & (~sign)) | ix1) == 0)
            return x;
        else if (ix0 < 0)
            return (x - x) / (x - x);
    }
    m = (ix0 >> 20);
    if (m == 0) {
        while (ix0 == 0) {
            m -= 21;
            ix0 |= (ix1 >> 11);
            ix1 <<= 21;
        }
        for (i = 0; (ix0 & 0x00100000) == 0; i++)
            ix0 <<= 1;
        m -= i - 1;
        ix0 |= (ix1 >> (32 - i));
        ix1 <<= i;
    }
    m -= 1023;
    ix0 = (ix0 & 0x000fffff) | 0x00100000;
    if (m & 1) {
        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
    }
    m >>= 1;

    ix0 += ix0 + ((ix1 & sign) >> 31);
    ix1 += ix1;
    q = q1 = s0 = s1 = 0;
    r = 0x00200000;

    while (r != 0) {
        t = s0 + r;
        if (t <= ix0) {
            s0 = t + r;
            ix0 -= t;
            q += r;
        }
        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
        r >>= 1;
    }

    r = sign;
    while (r != 0) {
        t1 = s1 + r;
        t = s0;
        if ((t < ix0) || ((t == ix0) && (t1 <= ix1))) {
            s1 = t1 + r;
            if (((t1 & sign) == sign) && (s1 & sign) == 0)
                s0 += 1;
            ix0 -= t;
            if (ix1 < t1)
                ix0 -= 1;
            ix1 -= t1;
            q1 += r;
        }
        ix0 += ix0 + ((ix1 & sign) >> 31);
        ix1 += ix1;
        r >>= 1;
    }

    if ((ix0 | ix1) != 0) {
        z = 1.0 - 1.0e-300;
        if (z >= 1.0) {
            z = 1.0 + 1.0e-300;
            if (q1 == (u32)0xffffffff) {
                q1 = 0;
                q += 1;
            } else if (z > 1.0) {
                if (q1 == (u32)0xfffffffe)
                    q += 1;
                q1 += 2;
            } else
                q1 += (q1 & 1);
        }
    }
    ix0 = (q >> 1) + 0x3fe00000;
    ix1 = q1 >> 1;
    if ((q & 1) == 1)
        ix1 |= sign;
    ix0 += (m << 20);
    do {
        Dbl_133228 iw;
        iw.w.msw = ix0;
        iw.w.lsw = ix1;
        z = iw.d;
    } while (0);
    return z;
}
/* localdecomp:end func_00134598 */
TEXT_FILL(1);
