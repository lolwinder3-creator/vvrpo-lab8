#include "Person.h"
#include "Subject.h"
#include "Result.h"
#include "Faculty.h"
#include "Applicant.h"
#include "Statement.h"
#include "Administrator.h"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace
{
    bool ReadLine(const std::string& prompt, std::string& out)
    {
        std::cout << prompt;
        return static_cast<bool>(std::getline(std::cin, out));
    }

    int ReadInt(const std::string& prompt, int minValue, int maxValue)
    {
        while (true)
        {
            std::cout << prompt;
            std::string s;
            if (!std::getline(std::cin, s))
                return -1;
            try
            {
                int v = std::stoi(s);
                if (v >= minValue && v <= maxValue)
                    return v;
            }
            catch (...)
            {
            }
            std::cout << "  Некорректный ввод, попробуйте ещё раз.\n";
        }
    }

    void PrintHeader(const std::vector<Faculty>& faculties, const std::vector<Subject>& subjects)
    {
        std::cout << "\nСистема «Приемная комиссия»\n";
        std::cout << "Факультеты:\n";
        for (std::size_t i = 0; i < faculties.size(); ++i)
            std::cout << "  " << i + 1 << ") " << faculties[i].Nazvanie
                      << " (план: " << faculties[i].PoluchitPlan() << ")\n";
        std::cout << "Предметы:\n";
        for (std::size_t i = 0; i < subjects.size(); ++i)
            std::cout << "  " << i + 1 << ") " << subjects[i].Nazvanie
                      << " (мин. балл: " << subjects[i].MinimalnyBall << ")\n";
    }

    int ChooseApplicant(const std::vector<std::unique_ptr<Applicant>>& applicants)
    {
        if (applicants.empty())
        {
            std::cout << "  Сначала зарегистрируйте хотя бы одного абитуриента.\n";
            return -1;
        }
        std::cout << "Абитуриенты:\n";
        for (std::size_t i = 0; i < applicants.size(); ++i)
        {
            std::cout << "  " << i + 1 << ") ";
            applicants[i]->Print();
            std::cout << "\n";
        }
        return ReadInt("Выберите номер абитуриента: ", 1, static_cast<int>(applicants.size())) - 1;
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::vector<Faculty> faculties;
    faculties.reserve(8);
    faculties.emplace_back("ФИТР, ПОиСиТ", 2);
    faculties.emplace_back("ФИТР, ИиТ", 1);
    faculties.emplace_back("ФММП, маркетинг", 1);

    std::vector<Subject> subjects;
    subjects.emplace_back("Математика", 30);
    subjects.emplace_back("Физика", 30);
    subjects.emplace_back("Русский язык", 20);
    subjects.emplace_back("Информатика", 30);

    std::vector<std::unique_ptr<Applicant>> applicants;
    Statement statement;
    Administrator admin("Гапанович", "Евгений", "Викторович", "ассистент кафедры");

    while (true)
    {
        std::cout << "\n===== МЕНЮ =====\n";
        std::cout << "1. Регистрация абитуриента\n";
        std::cout << "2. Ввод баллов абитуриенту\n";
        std::cout << "3. Список абитуриентов и суммы баллов\n";
        std::cout << "4. Администратор: внести результаты в ведомость\n";
        std::cout << "5. Администратор: сформировать список зачисленных\n";
        std::cout << "6. Показать ведомость\n";
        std::cout << "7. Показать факультеты и предметы\n";
        std::cout << "0. Выход\n";

        int choice = ReadInt("Выберите пункт: ", 0, 7);
        if (choice < 0)
        {
            std::cout << "\nКонец ввода.\n";
            break;
        }
        if (choice == 0)
        {
            std::cout << "До свидания!\n";
            break;
        }

        if (choice == 1)
        {
            std::string f, i, o;
            if (!ReadLine("Фамилия: ", f) || !ReadLine("Имя: ", i) || !ReadLine("Отчество: ", o))
                break;
            if (f.empty() || i.empty())
            {
                std::cout << "  Фамилия и имя обязательны.\n";
                continue;
            }
            auto app = std::make_unique<Applicant>(f, i, o);
            app->Zaregistrirovatsya();
            std::cout << "Выберите факультет:\n";
            for (std::size_t k = 0; k < faculties.size(); ++k)
                std::cout << "  " << k + 1 << ") " << faculties[k].Nazvanie << "\n";
            int fac = ReadInt("Номер факультета: ", 1, static_cast<int>(faculties.size())) - 1;
            if (fac < 0)
                break;
            app->SetFaculty(&faculties[fac]);
            faculties[fac].DobavitAbitura(app.get());
            std::cout << "  Абитуриент зарегистрирован: " << app->GetFIO() << "\n";
            applicants.push_back(std::move(app));
        }
        else if (choice == 2)
        {
            int idx = ChooseApplicant(applicants);
            if (idx < 0)
                continue;
            std::cout << "Введите баллы (0–100):\n";
            applicants[idx]->VvestiBally(subjects);
            std::cout << "  Сумма баллов: " << applicants[idx]->ProsmotretReyting() << "\n";
        }
        else if (choice == 3)
        {
            if (applicants.empty())
                std::cout << "  Пока нет абитуриентов.\n";
            else
            {
                std::cout << "\nАбитуриенты:\n";
                for (const auto& app : applicants)
                {
                    std::cout << "  ";
                    app->Print();
                    std::cout << "\n";
                }
            }
        }
        else if (choice == 4)
        {
            int idx = ChooseApplicant(applicants);
            if (idx < 0)
                continue;
            admin.ZaregistrirovatRezultat(statement, *applicants[idx]);
            std::cout << "  Результаты внесены в ведомость.\n";
        }
        else if (choice == 5)
        {
            std::vector<Applicant*> raw;
            raw.reserve(applicants.size());
            for (auto& app : applicants)
                raw.push_back(app.get());
            admin.SformirovatSpisok(raw, faculties);
        }
        else if (choice == 6)
        {
            statement.SformirovatSpisok();
        }
        else if (choice == 7)
        {
            PrintHeader(faculties, subjects);
        }
    }
    return 0;
}
