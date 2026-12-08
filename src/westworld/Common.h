#ifndef WESTWORLD_COMMON_H
#define WESTWORLD_COMMON_H

#include <string>

enum location_type { shack, goldmine, bank, saloon };

enum entity_name { ent_Miner_Bob, ent_Elsa };

enum message_type { Msg_HiHoneyImHome, Msg_StewReady };

constexpr double SEND_MSG_IMMEDIATELY = 0.0;
constexpr void* NO_ADDITIONAL_INFO = nullptr;

std::string GetNameOfEntity(int id);
std::string GetNameOfMessage(int msg);

int RandInt(int low, int high);
double RandFloat();

double CurrentTime();
void AdvanceTime(double dt);

#endif
