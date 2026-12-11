#include "Sensors.hpp"
#include "Parse.hpp"
#include <algorithm>
#include <tuple>


std::vector<Sensor> readSensors(const std::filesystem::path& hwmonRoot) {
    std::vector<Sensor> result;
    std::error_code ec;


    std::filesystem::directory_iterator hwmonDir(hwmonRoot, ec);
    if (ec) {
        return result;
    }


    for (const auto& chipDir : hwmonDir) {
        auto value = readFile(chipDir.path() / "name");
        if (!value) {
            continue;
        }

        std::string chipName(trim(*value));

        std::error_code innerEc;
        std::filesystem::directory_iterator chipDirIter(chipDir.path(), innerEc);
        if (innerEc) {
            continue;
        }

        for (const auto& entry : chipDirIter) {
            std::string fileName = entry.path().filename().string();

            if (!fileName.starts_with("temp") || !fileName.ends_with("_input")) {
                continue;   // not a temperature input file, skip it
            }

            std::string prefix = fileName.substr(0, fileName.size() - 6);   // temp1_input -> temp1

            auto valueText = readFile(entry.path());
            if (!valueText) {
                continue;
            }
            auto milli = parseInt(trim(*valueText));
            if (!milli) {
                continue;
            }
            double celsius = static_cast<double>(*milli) / 1000.0;

            std::string label = prefix;
            auto labelText = readFile(chipDir.path() / (prefix + "_label"));
            if (labelText) {
                label = std::string(trim(*labelText));
            }

            result.push_back({chipName, label, celsius});
        }
    }

    std::sort(result.begin(), result.end(), [](const Sensor& a, const Sensor& b) {
        return std::tie(a.chip, a.label) < std::tie(b.chip, b.label);
    });

    return result;
}
