//
// Created by HW on 2026/1/21.
//

#include "../include/CodonTable.h"

CodonTable::CodonTable() {
    table = {
        {"ATA", {LogicGate::AND, ConnectType::SERIES, "ATA"}},
        {"ACA", {LogicGate::AND, ConnectType::PARALLEL, "ACA"}},
        {"AGA", {LogicGate::AND, ConnectType::LOOP, "AGA"}},
        {"TAT", {LogicGate::OR, ConnectType::SERIES, "TAT"}},
        {"TGT", {LogicGate::OR, ConnectType::PARALLEL, "TGT"}},
        {"AAT", {LogicGate::NOR, ConnectType::SERIES, "AAT"}},
        {"TTA", {LogicGate::NAND, ConnectType::SERIES, "TTA"}},
        {"AAC", {LogicGate::NOT, ConnectType::SERIES, "AAC"}},
        {"TTG", {LogicGate::XOR, ConnectType::SERIES, "TTG"}},
        {"AAG", {LogicGate::XNOR, ConnectType::SERIES, "AAG"}},
        {"TAC", {LogicGate::NONE, ConnectType::NONE, "TAC"}},
        {"TGC", {LogicGate::NONE, ConnectType::NONE, "TGC"}}
    };
}