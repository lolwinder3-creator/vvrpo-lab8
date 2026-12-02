#pragma once
#include "Result.h"
#include <string>
#include <vector>

class Statement
{
public:
    std::string Data;
    std::vector<Result> SpisokRezultatov;
    std::vector<std::string> Vladelcy;

    Statement();
    ~Statement();

    void DobavitRezultat(const Result& result, const std::string& vladElec);
    int PodschitatSummu(const std::string& fio) const;
    void SformirovatSpisok() const;
};
