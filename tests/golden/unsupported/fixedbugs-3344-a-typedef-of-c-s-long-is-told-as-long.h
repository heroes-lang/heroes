/* Defect 3344's case, zlib's `uncompress` in shape: the header's own words
   for C's `unsigned long`. */
typedef unsigned long uLong;
typedef unsigned long uLongf;
static inline int uncompressed(unsigned char *dest, uLongf *destLen, uLong sourceLen) {
    if (*destLen < sourceLen) return -5;
    dest[0] = 1;
    *destLen = sourceLen;
    return 0;
}
