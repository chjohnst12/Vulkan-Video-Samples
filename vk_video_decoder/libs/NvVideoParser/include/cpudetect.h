#ifndef CPUDETECT_H
#define CPUDETECT_H

enum SIMD_ISA
{
    NOSIMD = 0,
    SSSE3,
    AVX2,
    AVX512,
    NEON,
    SVE
};

static int inline count_trailing_zeros(unsigned long long resmask)
{
#ifndef _WIN32
    int offset = __builtin_ctzll(resmask);
#else
    unsigned long offset = 0;
#ifndef _WIN64
    if(!_BitScanForward(&offset, (unsigned long)resmask)) // check lower 32 bits first
    {
        if(_BitScanForward(&offset, (unsigned long)(resmask>>32))) // if bit set in higher 32 bits, add 32 to offset
        {
            offset+= 32;
        }
    }
#else
    const unsigned char dummyIsNonZero =_BitScanForward64(&offset, resmask); // resmask can't be 0 in this if
#endif
#endif
    return offset;
}

SIMD_ISA check_simd_support();

#endif