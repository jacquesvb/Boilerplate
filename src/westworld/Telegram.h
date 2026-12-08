#ifndef WESTWORLD_TELEGRAM_H
#define WESTWORLD_TELEGRAM_H

#include <cmath>

struct Telegram
{
    int    Sender;
    int    Receiver;
    int    Msg;
    double DispatchTime;
    void*  ExtraInfo;

    Telegram(double time, int sender, int receiver, int msg, void* info)
        : Sender(sender), Receiver(receiver), Msg(msg), DispatchTime(time), ExtraInfo(info)
    {}
};

const double SmallestDelay = 0.25;

inline bool operator==(const Telegram& t1, const Telegram& t2)
{
    return std::fabs(t1.DispatchTime - t2.DispatchTime) < SmallestDelay &&
           t1.Sender == t2.Sender &&
           t1.Receiver == t2.Receiver &&
           t1.Msg == t2.Msg;
}

inline bool operator<(const Telegram& t1, const Telegram& t2)
{
    if (t1 == t2)
    {
        return false;
    }
    return t1.DispatchTime < t2.DispatchTime;
}

#endif
