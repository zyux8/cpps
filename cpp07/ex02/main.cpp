#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Array.hpp"

#define MAX_VAL 750
int main(int, char**)
{
    // ---------- the test from the subject ----------
    Array<int> numbers(MAX_VAL);
    int* mirror = new int[MAX_VAL];
    srand(time(NULL));
    for (int i = 0; i < MAX_VAL; i++)
    {
        const int value = rand();
        numbers[i] = value;
        mirror[i] = value;
    }
    //SCOPE
    {
        Array<int> tmp = numbers;
        Array<int> test(tmp);
    }

    for (int i = 0; i < MAX_VAL; i++)
    {
        if (mirror[i] != numbers[i])
        {
            std::cerr << "didn't save the same value!!" << std::endl;
            return 1;
        }
    }
    try
    {
        numbers[-2] = 0;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    try
    {
        numbers[MAX_VAL] = 0;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }

    for (int i = 0; i < MAX_VAL; i++)
    {
        numbers[i] = rand();
    }
    delete [] mirror;

    // ---------- my own tests ----------
    std::cout << "\n=== empty array ===" << std::endl;
    Array<int> empty;
    std::cout << "size: " << empty.size() << std::endl;
    try {
        empty[0] = 1;
    } catch (std::exception &e) {
        std::cout << "empty[0]: " << e.what() << std::endl;
    }

    std::cout << "\n=== elements start at 0 ===" << std::endl;
    Array<int> zeros(5);
    for (unsigned int i = 0; i < zeros.size(); i++)
        std::cout << zeros[i] << " ";
    std::cout << std::endl;

    std::cout << "\n=== assignment makes a real copy ===" << std::endl;
    Array<std::string> words(3);
    words[0] = "one";
    words[1] = "two";
    words[2] = "three";
    Array<std::string> copy(1);
    copy = words;
    copy[0] = "CHANGED";
    std::cout << "words[0]: " << words[0] << std::endl;
    std::cout << "copy[0]:  " << copy[0] << std::endl;
    std::cout << "copy size: " << copy.size() << std::endl;

    std::cout << "\n=== const array ===" << std::endl;
    const Array<std::string> constWords(words);
    std::cout << "constWords[2]: " << constWords[2] << std::endl;
    // constWords[2] = "x"; // does not compile: the array is const

    std::cout << "\n=== end of main ===" << std::endl;
    return 0;
}
