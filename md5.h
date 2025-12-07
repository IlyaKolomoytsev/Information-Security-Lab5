#ifndef LAB5_MD5_SSE_H
#define LAB5_MD5_SSE_H
# define MD5_DIGEST_LENGTH 16

/* Any 32-bit or wider unsigned integer data type will do */
typedef unsigned int MD5_u32plus;

typedef struct {
    MD5_u32plus lo, hi;
    MD5_u32plus a, b, c, d;
    unsigned char buffer[64];
    MD5_u32plus block[16];
} MD5_CTX;

extern void md5(unsigned char* data, size_t length, unsigned char* output);
extern void MD5_Init(MD5_CTX *ctx);
extern void MD5_Update(MD5_CTX *ctx, const void *data, unsigned long size);
extern void MD5_Final(unsigned char *result, MD5_CTX *ctx);

extern void md5_sse(unsigned char* data, size_t length, unsigned char* output);
extern void MD5_Init_sse(MD5_CTX *ctx);
extern void MD5_Update_sse(MD5_CTX *ctx, const void *data, unsigned long size);
extern void MD5_Final_sse(unsigned char *result, MD5_CTX *ctx);
#endif //LAB5_MD5_SSE_H