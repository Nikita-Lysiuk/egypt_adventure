#pragma once

#include <string>

namespace terminal {
void clearScreen();
char readKey();
std::string readLine();
int readInt();
void sleepSeconds(unsigned int seconds);
void onGameFinished();
} // namespace terminal
