#include <iomanip>
#include <iostream>

int main() {
    std::cout << std::scientific << 1234.1231432541293589081098 << std::endl;
    std::cout << std::flush << 1234.1231432541293589081098 << std::endl;
    std::cout << std::defaultfloat << std::setprecision(100) << 
    1234.1231432541293589081098 << std::endl;
    return 0;
}
