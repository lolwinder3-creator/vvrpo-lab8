#include "Person.h"
#include "Subject.h"
#include "Result.h"
#include "Faculty.h"
#include "Applicant.h"
#include "Statement.h"
#include "Administrator.h"

#include <algorithm>
#include <cstdio>
#include <ctime>
#include <iostream>

namespace
{
    std::string Today()
    {
        std::time_t t = std::time(nullptr);
        std::tm local{};
#ifdef _MSC_VER
        localtime_s(&local, &t);
#else
        localtime_r(&t, &local);
#endif
        char buf[16];
        std::snprintf(buf, sizeof(buf), "%02d.%02d.%04d",
                      local.tm_mday, local.tm_mon + 1, local.tm_year + 1900);
        return std::string(buf);
    }
}

// ---------------- Person ----------------
Person::Person() {}
Person::Person(const std::string& familiya, const std::string& imya, const std::string& otchestvo)
    : Familiya(familiya), Imya(imya), Otchestvo(otchestvo) {}
Person::~Person() {}

std::string Person::GetFIO() const
{
    return Familiya + " " + Imya + " " + Otchestvo;
}

void Person::SetFIO(const std::string& familiya, const std::string& imya, const std::string& otchestvo)
{
    Familiya = familiya;
    Imya = imya;
    Otchestvo = otchestvo;
}

void Person::Print() const
{
    std::cout << GetFIO();
}

// ---------------- Subject ----------------
Subject::Subject() : MinimalnyBall(0) {}
Subject::Subject(const std::string& nazvanie, int minimalnyBall)
    : Nazvanie(nazvanie), MinimalnyBall(minimalnyBall) {}
Subject::~Subject() {}

bool Subject::ProveritBall(int ball) const
{
    return ball >= MinimalnyBall;
}

// ---------------- Result ----------------
Result::Result() : Ball(0) {}
Result::Result(const std::string& predmet, int ball, const std::string& data)
    : Predmet(predmet), Ball(ball), Data(data) {}
Result::~Result() {}

int Result::PoluchitBall() const
{
    return Ball;
}

// ---------------- Faculty ----------------
Faculty::Faculty() : PlanNabora(0) {}
Faculty::Faculty(const std::string& nazvanie, int planNabora)
    : Nazvanie(nazvanie), PlanNabora(planNabora) {}
Faculty::~Faculty() {}

int Faculty::PoluchitPlan() const
{
    return PlanNabora;
}

void Faculty::DobavitAbitura(Applicant* abiturient)
{
    if (abiturient != nullptr)
        Spisok.push_back(abiturient);
}

// ---------------- Applicant ----------------
Applicant::Applicant() : SummaBallov(0), faculty(nullptr) {}
Applicant::Applicant(const std::string& familiya, const std::string& imya, const std::string& otchestvo)
    : Person(familiya, imya, otchestvo), SummaBallov(0), faculty(nullptr) {}
Applicant::~Applicant() {}

void Applicant::Zaregistrirovatsya()
{
    std::cout << "  Номер паспорта: ";
    std::getline(std::cin, NomerPasporta);
    std::cout << "  Дата рождения (дд.мм.гггг): ";
    std::getline(std::cin, DataRozhdeniya);
}

void Applicant::VvestiBally(const std::vector<Subject>& subjects)
{
    results.clear();
    for (const Subject& s : subjects)
    {
        int ball = -1;
        while (ball < 0 || ball > 100)
        {
            std::cout << "  " << s.Nazvanie << " (мин. " << s.MinimalnyBall << "): ";
            if (!(std::cin >> ball))
            {
                std::cin.clear();
                std::string tmp;
                std::getline(std::cin, tmp);
                ball = -1;
                continue;
            }
            std::cin.ignore(10000, '\n');
        }
        results.push_back(Result(s.Nazvanie, ball, Today()));
        if (!s.ProveritBall(ball))
            std::cout << "  Внимание: балл ниже минимального (" << s.MinimalnyBall << ").\n";
    }
    SummaBallov = ProsmotretReyting();
}

int Applicant::ProsmotretReyting() const
{
    int sum = 0;
    for (const Result& r : results)
        sum += r.PoluchitBall();
    return sum;
}

void Applicant::SetFaculty(Faculty* f)
{
    faculty = f;
}

Faculty* Applicant::GetFaculty() const
{
    return faculty;
}

const std::vector<Result>& Applicant::GetResults() const
{
    return results;
}

void Applicant::Print() const
{
    std::cout << GetFIO();
    if (faculty != nullptr)
        std::cout << " | факультет: " << faculty->Nazvanie;
    std::cout << " | сумма баллов: " << ProsmotretReyting();
}

// ---------------- Statement ----------------
Statement::Statement() : Data(Today()) {}
Statement::~Statement() {}

void Statement::DobavitRezultat(const Result& result, const std::string& vladElec)
{
    SpisokRezultatov.push_back(result);
    Vladelcy.push_back(vladElec);
}

int Statement::PodschitatSummu(const std::string& fio) const
{
    int sum = 0;
    for (std::size_t i = 0; i < SpisokRezultatov.size(); ++i)
        if (Vladelcy[i] == fio)
            sum += SpisokRezultatov[i].PoluchitBall();
    return sum;
}

void Statement::SformirovatSpisok() const
{
    std::cout << "\nВедомость от " << Data << "\n";
    std::cout << "----------------------------------------------\n";
    for (std::size_t i = 0; i < SpisokRezultatov.size(); ++i)
    {
        std::cout << Vladelcy[i] << " | " << SpisokRezultatov[i].Predmet
                  << " | " << SpisokRezultatov[i].PoluchitBall() << "\n";
    }
    std::cout << "----------------------------------------------\n";
}

// ---------------- Administrator ----------------
Administrator::Administrator() {}
Administrator::Administrator(const std::string& familiya, const std::string& imya,
                             const std::string& otchestvo, const std::string& dolzhnost)
    : Person(familiya, imya, otchestvo), Dolzhnost(dolzhnost) {}
Administrator::~Administrator() {}

void Administrator::ZaregistrirovatRezultat(Statement& statement, const Applicant& applicant)
{
    for (const Result& r : applicant.GetResults())
        statement.DobavitRezultat(r, applicant.GetFIO());
}

void Administrator::SformirovatSpisok(std::vector<Applicant*>& applicants,
                                     std::vector<Faculty>& faculties) const
{
    std::vector<Applicant*> sorted = applicants;
    std::sort(sorted.begin(), sorted.end(), [](Applicant* a, Applicant* b) {
        return a->ProsmotretReyting() > b->ProsmotretReyting();
    });

    std::cout << "\nСписок зачисленных (по факультетам):\n";
    for (Faculty& f : faculties)
    {
        std::cout << "\n" << f.Nazvanie << " (план набора: " << f.PoluchitPlan() << ")\n";
        int admitted = 0;
        for (Applicant* a : sorted)
        {
            if (a->GetFaculty() == nullptr || a->GetFaculty()->Nazvanie != f.Nazvanie)
                continue;
            bool zachislen = admitted < f.PoluchitPlan();
            if (zachislen)
                ++admitted;
            std::cout << "  " << (zachislen ? "[ЗАЧИСЛЕН] " : "[НЕ ЗАЧИСЛЕН] ")
                      << a->GetFIO() << " — " << a->ProsmotretReyting() << " б.\n";
        }
        if (admitted == 0)
            std::cout << "  нет зачисленных\n";
    }
}
