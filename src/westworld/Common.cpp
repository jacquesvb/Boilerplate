#include "Common.h"

#include <random>

namespace
{
    std::mt19937 generator(2026);
    double currentTime = 0.0;
}

std::string GetNameOfEntity(int id)
{
    switch (id)
    {
    case ent_Miner_Bob: return "Miner Bob";
    case ent_Elsa:      return "Elsa";
    default:            return "UNKNOWN";
    }
}

std::string GetNameOfMessage(int msg)
{
    switch (msg)
    {
    case Msg_HiHoneyImHome: return "HiHoneyImHome";
    case Msg_StewReady:     return "StewReady";
    default:                return "UNKNOWN";
    }
}

int RandInt(int low, int high)
{
    std::uniform_int_distribution<int> dist(low, high);
    return dist(generator);
}

double RandFloat()
{
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(generator);
}

double CurrentTime()
{
    return currentTime;
}

void AdvanceTime(double dt)
{
    currentTime += dt;
}
