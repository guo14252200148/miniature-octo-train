//
// Created by HW on 2026/1/21.
//
#ifndef PROJECT_TRICHAIN_HPP_H
#define PROJECT_TRICHAIN_HPP_H
#pragma once

#include <string>
#include <vector>
#include <sstream>

struct Codon {
    std::string seq;
    explicit Codon(const std::string &s="") : seq(s) {}
};

struct TriChain {
    std::vector<Codon> chain1, chain2, chain3;
    void addCodons(const std::string &c1,const std::string &c2,const std::string &c3);
    std::string toString() const;
};
#endif //PROJECT_TRICHAIN_HPP_H