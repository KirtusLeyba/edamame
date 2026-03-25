#include "data.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

auto IsComment(const std::string& Line) -> bool {
    if(Line.size() == 0) return false;
    if(Line[0] == '#') return true;
    return false;
}

namespace EDMM {

    auto ReadCSV(std::string_view FName) -> std::vector<CSVRecord>{
        auto Records = std::vector<CSVRecord>{};
        auto FNameString = std::string{FName};
        
        auto file = std::ifstream{FNameString};
        if(!file){
            throw std::invalid_argument("cannot open file at " + FNameString);
        }
        auto line = std::string{};
        while(std::getline(file,line)){
            if(IsComment(line)) continue;
            auto iss = std::istringstream{line};
            auto Record = CSVRecord{};
            while(iss.good()){
                auto substr = std::string{};
                std::getline(iss, substr, ',');
                Record.push_back(substr);
            }
            Records.push_back(Record);
        }
        return Records;
    }

    auto WriteCSV(std::vector<CSVRecord> Records, std::string_view FName) -> void {
        auto FNameString = std::string{FName};
        auto File = std::ofstream{FNameString};
        if(!File){
            throw std::invalid_argument("cannot write to file at " + FNameString);
        }
        for(const auto& Record : Records){
            if(Record.size() == 0){
                throw std::invalid_argument("cannot write csv with empty record");
            }
            File << Record[0];
            for(size_t i = 1; i < Record.size(); i++){
                File << "," << Record[i];
            }
            File << "\n";
        }
    };

    SpaceNet ReadNetFile(std::string_view FName){
        auto SNet = SpaceNet{};
        auto Records = ReadCSV(FName);
        if(Records.size() <= 1){
            throw std::invalid_argument("network file should have at least one edge");
        }
        for(size_t i = 1; i < Records.size(); i++){
            auto NodeA = Records[i][0];
            auto NodeB = Records[i][1];
            SNet.AddNodeIfMissing(NodeA);
            SNet.AddNodeIfMissing(NodeB);
            SNet.AddEdge(NodeA, NodeB);
        }
        return SNet;
    }
}
