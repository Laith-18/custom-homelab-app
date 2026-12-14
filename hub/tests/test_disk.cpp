#include <cassert>
#include "Disk.hpp"

int main() {
    assert(parseUptimeSecs("273120.55 1093200.12") == 273120);
    assert(parseUptimeSecs("12 5") == 12);
    assert(!parseUptimeSecs(""));
    assert(!parseUptimeSecs("abc"));

    auto root = diskStats("/");
    assert(root.has_value());
    assert(root->totalBytes > 0);
    assert(root->usedPercent >= 0.0 && root->usedPercent <= 100.0);

    assert(!diskStats("/does/not/exist"));
    return 0;
}
