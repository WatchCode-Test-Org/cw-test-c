#include <openssl/des.h>
#include <openssl/evp.h>
#include <openssl/hmac.h>
#include <openssl/md5.h>
#include <openssl/rsa.h>
#include <openssl/sha.h>

void strong_crypto(EVP_CIPHER_CTX *ctx, const unsigned char *key, const unsigned char *iv) {
    EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), NULL, key, iv); /* @cbom AES-256-GCM */
}

void weak_crypto(EVP_CIPHER_CTX *ctx, const unsigned char *key, const unsigned char *iv, const unsigned char *data, size_t n) {
    unsigned char out[SHA_DIGEST_LENGTH];
    RSA *rsa = RSA_new();
    BIGNUM *e = BN_new();
    EVP_EncryptInit_ex(ctx, EVP_des_ede3_cbc(), NULL, key, iv); /* @cbom 3DES-CBC */
    EVP_EncryptInit_ex(ctx, EVP_aes_128_ecb(), NULL, key, NULL); /* @cbom AES-128-ECB */
    MD5(data, n, out); /* @cbom MD5 */
    SHA1(data, n, out); /* @cbom SHA-1 */
    BN_set_word(e, RSA_F4);
    RSA_generate_key_ex(rsa, 1024, e, NULL); /* @cbom RSA-1024 */
    BN_free(e);
    RSA_free(rsa);
}

void other_crypto(const unsigned char *key, int klen, const unsigned char *data, size_t n) {
    unsigned char out[EVP_MAX_MD_SIZE];
    unsigned int len = 0;
    HMAC(EVP_sha256(), key, klen, data, n, out, &len); /* @cbom HMAC-SHA-256 */
}
