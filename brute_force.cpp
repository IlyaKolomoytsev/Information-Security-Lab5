#include <iostream>
#include <chrono>
#include <cstring>
#include <vector>
#include <string>

#include "md5.h"


// Функция для инкрементирования массива данных
void increment_bytes(unsigned char* data, size_t length) {
    // Перебираем все байты и инкрементируем с учётом переполнения
    for (size_t i = length; i > 0; --i) {
        // Инкрементируем текущий байт
        if (++data[i - 1] != 0) {
            break; // Если инкремент успешен, выходим из цикла (перенос завершен)
        }
    }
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
    md5_sse((unsigned char*)input_str.c_str(), input_str.length(), md5_hash); // Вызов переданной функции
    std::cout << "MD5 hash: ";
    print_md5(md5_hash);
    std::cout << std::endl;

    std::cout << "Start brute force for length: " << input_str.length() << std::endl;
    auto* input = new unsigned char[input_str.length()];
    unsigned char output[MD5_DIGEST_LENGTH];
    std::memset(input, 0xff, input_str.length());

    auto start = std::chrono::high_resolution_clock::now();
    bool equal = false;
    do
    {
        increment_bytes(input, input_str.length());
        md5_sse(input, input_str.length(), output);
        equal = std::memcmp(output, md5_hash, MD5_DIGEST_LENGTH * sizeof(unsigned char)) == 0;
    } while (!equal);
    auto end = std::chrono::high_resolution_clock::now();

    std::chrono::duration<double> duration = end - start;
    double brute_time = duration.count();

    std::cout << "Время выполнения brute forst: " << brute_time << " секунд" << std::endl;
    std::cout << "Строка с таким же хэшем: " << std::string(reinterpret_cast<char*>(input), input_str.length()) << std::endl;
    std::cout << "MD5 hash: ";
    print_md5(output);
    std::cout << std::endl;


    return 0;
}
