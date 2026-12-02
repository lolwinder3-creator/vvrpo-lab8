#pragma once
#include "Person.h"
#include <string>
#include <vector>

class Applicant;
class Faculty;
class Statement;

class Administrator : public Person
{
private:
    std::string Dolzhnost;

public:
    Administrator();
    Administrator(const std::string& familiya, const std::string& imya,
                  const std::string& otchestvo, const std::string& dolzhnost);
    ~Administrator();

    void ZaregistrirovatRezultat(Statement& statement, const Applicant& applicant);
    void SformirovatSpisok(std::vector<Applicant*>& applicants, std::vector<Faculty>& faculties) const;
};
