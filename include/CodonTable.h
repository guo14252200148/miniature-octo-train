//
// Created by HW on 2026/1/21.
//

#ifndef PROJECT_CODONTABLE_H
#define PROJECT_CODONTABLE_H
#pragma once
#include <string>
#include <unordered_map>

enum class LogicGate{AND,OR,NOR,NAND,NOT,XOR,XNOR,NONE};
enum class ConnectType{SERIES,PARALLEL,LOOP,NONE};

struct CodonMap{
    LogicGate gate; ConnectType connect; std::string code;
};

class CodonTable{
public:
    CodonTable();
    std::unordered_map<std::string,CodonMap> table;
};
#endif //PROJECT_CODONTABLE_H