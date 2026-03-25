#pragma once
#include <vector>
#include <string>
#include <string_view>

#include "networks.hpp"

namespace EDMM {
    using CSVRecord = std::vector<std::string>;
    auto ReadCSV(std::string_view FName) -> std::vector<CSVRecord>;
    auto WriteCSV(std::vector<CSVRecord> Records, std::string_view FName) -> void;
    auto ReadNetFile(std::string_view FName) -> SpaceNet;
}
