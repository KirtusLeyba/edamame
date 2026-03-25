#include "data.hpp"
#include "networks.hpp"
#include <print>
#include <fstream>

constexpr auto GREEN = "\033[32m";
constexpr auto RED   = "\033[31m";
constexpr auto RESET = "\033[0m";

auto WriteTempFile(const char* Path, const char* Contents) -> void {
    auto File = std::ofstream{Path};
    File << Contents;
}

auto TestReadCSVBasic() -> bool {
    WriteTempFile("/tmp/test_basic.csv",
        "ColA,ColB,ColC\n"
        "1,2,3\n"
        "4,5,6\n"
    );
    auto Records = EDMM::ReadCSV("/tmp/test_basic.csv");
    if(Records.size() != 3) return false;
    if(Records[0][0] != "ColA" || Records[0][1] != "ColB" || Records[0][2] != "ColC") return false;
    if(Records[1][0] != "1"    || Records[1][1] != "2"    || Records[1][2] != "3")    return false;
    if(Records[2][0] != "4"    || Records[2][1] != "5"    || Records[2][2] != "6")    return false;
    return true;
}

auto TestReadCSVSkipsComments() -> bool {
    WriteTempFile("/tmp/test_comments.csv",
        "# this is a comment\n"
        "ColA,ColB\n"
        "# another comment\n"
        "1,2\n"
    );
    auto Records = EDMM::ReadCSV("/tmp/test_comments.csv");
    if(Records.size() != 2) return false;
    if(Records[0][0] != "ColA") return false;
    if(Records[1][0] != "1")    return false;
    return true;
}

auto TestReadCSVMissingFileThrows() -> bool {
    try {
        EDMM::ReadCSV("/tmp/does_not_exist_xyz.csv");
        return false;
    } catch(const std::invalid_argument&) {
        return true;
    }
}

auto TestWriteCSVRoundTrip() -> bool {
    auto Records = std::vector<EDMM::CSVRecord>{
        {"ColA", "ColB", "ColC"},
        {"1", "2", "3"},
        {"4", "5", "6"},
    };
    EDMM::WriteCSV(Records, "/tmp/test_roundtrip.csv");
    auto ReadBack = EDMM::ReadCSV("/tmp/test_roundtrip.csv");
    if(ReadBack.size() != Records.size()) return false;
    for(size_t I = 0; I < Records.size(); I++){
        if(ReadBack[I] != Records[I]) return false;
    }
    return true;
}

auto TestWriteCSVEmptyRecordThrows() -> bool {
    auto Records = std::vector<EDMM::CSVRecord>{
        {"A", "B"},
        {},
    };
    try {
        EDMM::WriteCSV(Records, "/tmp/test_empty_record.csv");
        return false;
    } catch(const std::invalid_argument&) {
        return true;
    }
}

auto TestWriteCSVBadPathThrows() -> bool {
    auto Records = std::vector<EDMM::CSVRecord>{{"A", "B"}};
    try {
        EDMM::WriteCSV(Records, "/no/such/directory/out.csv");
        return false;
    } catch(const std::invalid_argument&) {
        return true;
    }
}

auto TestReadNetFile() -> bool {
    WriteTempFile("/tmp/test_net.csv",
        "NodeA,NodeB\n"
        "A,B\n"
        "B,C\n"
    );
    auto SNet = EDMM::ReadNetFile("/tmp/test_net.csv");
    if(!SNet.HasNode("A") || !SNet.HasNode("B") || !SNet.HasNode("C")) return false;
    if(!SNet.HasEdge("A", "B")) return false;
    if(!SNet.HasEdge("B", "C")) return false;
    if(SNet.HasEdge("A", "C"))  return false;
    return true;
}

auto TestReadNetFileTooSmallThrows() -> bool {
    WriteTempFile("/tmp/test_net_small.csv", "NodeA,NodeB\n");
    try {
        EDMM::ReadNetFile("/tmp/test_net_small.csv");
        return false;
    } catch(const std::invalid_argument&) {
        return true;
    }
}

int main(){
    auto NumTests = 0;
    auto NumPassed = 0;

    auto RunTest = [&](bool Result, const char* Name) {
        NumTests++;
        if(!Result){
            std::println("{}[FAILED]{} {}", RED, RESET, Name);
        } else {
            std::println("{}[PASSED]{} {}", GREEN, RESET, Name);
            NumPassed++;
        }
    };

    RunTest(TestReadCSVBasic(),             "TestReadCSVBasic()");
    RunTest(TestReadCSVSkipsComments(),     "TestReadCSVSkipsComments()");
    RunTest(TestReadCSVMissingFileThrows(), "TestReadCSVMissingFileThrows()");
    RunTest(TestWriteCSVRoundTrip(),        "TestWriteCSVRoundTrip()");
    RunTest(TestWriteCSVEmptyRecordThrows(),"TestWriteCSVEmptyRecordThrows()");
    RunTest(TestWriteCSVBadPathThrows(),    "TestWriteCSVBadPathThrows()");
    RunTest(TestReadNetFile(),              "TestReadNetFile()");
    RunTest(TestReadNetFileTooSmallThrows(),"TestReadNetFileTooSmallThrows()");

    std::println("{}Passed {} of {} tests!{}", RESET, NumPassed, NumTests, RESET);
}
