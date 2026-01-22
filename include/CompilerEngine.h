//
// Created by HW on 2026/1/21.
//

#ifndef PROJECT_COMPILERENGINE_H
#define PROJECT_COMPILERENGINE_H
#pragma once

#include "CodonTable.h"
#include "TriChain.hpp.h"
#include <string>

class CompilerEngine {
public:
    CompilerEngine();
    void compile(const TriChain& chain);
    void exportVerilog(const std::string& filename);

private:
    CodonTable codonTable;  // 成员变量声明
};
#endif //PROJECT_COMPILERENGINE_H