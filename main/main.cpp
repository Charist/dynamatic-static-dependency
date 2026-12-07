#include "a.h"
#include <iostream>

int main()
{
    const int result = A_Calculate(10, 20);
    std::cout << "A_Calculate(10, 20) = " << result << '\n';
    return result == 30 ? 0 : 1;
}
