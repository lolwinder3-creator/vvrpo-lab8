#pragma once
#include <string>

class Subject
{
public:
    std::string Nazvanie;
    int MinimalnyBall;

    Subject();
    Subject(const std::string& nazvanie, int minimalnyBall);
    ~Subject();

    bool ProveritBall(int ball) const;
};
