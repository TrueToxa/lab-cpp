#include <optional>
#include <iostream>

std::optional<int> function(int x) {
    if (x>10) {
        return x;
    }
    return {};
}

int main() {
    // std::optional<int> op = std::optional<int>();
    std::optional<int> op = std::optional<int>(12);
    if (op.has_value()) {
        std::cout << op.value() << std::endl;
    } else {
        std::cout << "Nothing inside op" << std::endl;
    }

    auto op_new = function(5);
    if (op_new.has_value()) {
        std::cout << op_new.value() << std::endl;
    }
    else {
        std::cout << "Nothing inside op_new" << std::endl;
    }
    return 0;
}