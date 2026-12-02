#pragma once
#include <string>

class Person
{
protected:
    std::string Familiya;
    std::string Imya;
    std::string Otchestvo;

public:
    Person();
    Person(const std::string& familiya, const std::string& imya, const std::string& otchestvo);
    virtual ~Person();

    std::string GetFIO() const;
    void SetFIO(const std::string& familiya, const std::string& imya, const std::string& otchestvo);

    virtual void Print() const;
};
