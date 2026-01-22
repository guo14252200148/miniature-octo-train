//
// Created by HW on 2026/1/21.
//
#include "../include/TriChain.hpp.h"
#include <string>

void TriChain::addCodons(const std::string& c1, const std::string& c2, const std::string& c3) {
    chain1.emplace_back(c1);
    chain2.emplace_back(c2);
    chain3.emplace_back(c3);
}

std::string TriChain::toString() const {
    std::ostringstream oss;
    for(size_t i = 0; i < chain1.size(); ++i) {
        oss << chain1[i].seq << "-" << chain2[i].seq << "-" << chain3[i].seq << "\n";
    }
    return oss.str();
}