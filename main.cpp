#include <iostream>
#include <iomanip>
#include <openssl/md5.h>

void compute_md5(unsigned char* data, size_t length, unsigned char* output)
{
    MD5_CTX ctx;
    MD5_Init(&ctx);
    MD5_Update(&ctx, data, length);
    MD5_Final(output, &ctx);
}

void print_md5(unsigned char* md5_hash)
{
    for (int i = 0; i < MD5_DIGEST_LENGTH; i++)
    {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)md5_hash[i];
    }
    std::cout << std::endl;
}

int main()
{
    std::string input_str;
    std::cout << "Enter string to hash: ";
    std::getline(std::cin, input_str);

    unsigned char md5_hash[MD5_DIGEST_LENGTH];
    compute_md5(reinterpret_cast<unsigned char*>(&input_str[0]), input_str.length(), md5_hash);

    std::cout << "MD5 hash: ";
    print_md5(md5_hash);

    return 0;
}
