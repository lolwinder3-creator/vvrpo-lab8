#pragma once
#include "Person.h"
#include "Result.h"
#include <string>
#include <vector>

class Subject;
class Faculty;

class Applicant : public Person
{
private:
    std::string DataRozhdeniya;
    std::string NomerPasporta;
    int SummaBallov;
    Faculty* faculty;
    std::vector<Result> results;

public:
    Applicant();
    Applicant(const std::string& familiya, const std::string& imya, const std::string& otchestvo);
    ~Applicant();

    void Zaregistrirovatsya();
    void VvestiBally(const std::vector<Subject>& subjects);
    int ProsmotretReyting() const;

    void SetFaculty(Faculty* f);
    Faculty* GetFaculty() const;

    const std::vector<Result>& GetResults() const;
    void Print() const;
};
