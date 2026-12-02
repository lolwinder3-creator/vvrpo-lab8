#pragma once
#include <string>

class Result
{
public:
    std::string Predmet;
    int Ball;
    std::string Data;

    Result();
    Result(const std::string& predmet, int ball, const std::string& data);
    ~Result();

    int PoluchitBall() const;
};
