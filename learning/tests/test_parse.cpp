#include <cassert>
#include <optional>
#include "Parse.hpp"

int main() {
    assert(trim(" hi \n") == "hi");
    assert(trim("") == "");
    assert(parseInt(std::string_view("42")) == 42);
    assert(parseInt(std::string_view(" 42\n")) == 42);
    assert(parseInt(std::string_view("-7")) == -7);
    assert(parseInt(std::string_view("")) == std::nullopt);
    assert(parseInt(std::string_view("4x2")) == std::nullopt);
    assert(parseInt(std::string_view("99999999999999999999")) == std::nullopt);
    return 0;
}
