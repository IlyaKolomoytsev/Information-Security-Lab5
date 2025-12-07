#include <iostream>
#include <chrono>
#include <vector>
#include <string>

#include "md5.h"


std::string generate_data(size_t length)
{
    std::string data(length, 'a');
    return data;
}

int main()
{
    size_t data_size = 1024 * 1024 * 1024;
    unsigned char output[16];

    std::string data_str = generate_data(data_size);
    unsigned char* data = reinterpret_cast<unsigned char*>(data_str.data());

    double md5_time;
    {
        auto start = std::chrono::high_resolution_clock::now();
        md5(data, data_size, output); // Вызов переданной функции
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> duration = end - start;
        md5_time = duration.count(); // Время в секундах
    }
    std::cout << "Время выполнения md5: " << md5_time << " секунд" << std::endl;

    double md5_sse_time;
    {
        auto start = std::chrono::high_resolution_clock::now();
        md5_sse(data, data_size, output); // Вызов переданной функции
        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> duration = end - start;
        md5_sse_time = duration.count(); // Время в секундах
    }
    std::cout << "Время выполнения md5_sse: " << md5_sse_time << " секунд" << std::endl;

    if (md5_time < md5_sse_time)
    {
        std::cout << "md5 быстрее на " << (md5_sse_time - md5_time) << " секунд." << std::endl;
        std::cout << "производительнее на " << (1 - md5_sse_time/md5_time) * 100 << "%" << std::endl;
    }
    else
    {
        std::cout << "md5_sse быстрее на " << (md5_time - md5_sse_time) << " секунд." << std::endl;
        std::cout << "производительнее на " << (1 - md5_sse_time/md5_time) * 100 << "%" << std::endl;
    }

    return 0;
}
