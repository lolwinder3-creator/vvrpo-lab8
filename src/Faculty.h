#pragma once
#include <string>
#include <vector>

class Applicant;

class Faculty
{
public:
    std::string Nazvanie;
    int PlanNabora;
    std::vector<Applicant*> Spisok;

    Faculty();
    Faculty(const std::string& nazvanie, int planNabora);
    ~Faculty();

    int PoluchitPlan() const;
    void DobavitAbitura(Applicant* abiturient);
};
