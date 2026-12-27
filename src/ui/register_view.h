#pragma once

#include <cstdint>
#include <string>

extern char input[64];
extern int bit;
extern std::uint64_t result;
extern std::string message;

void regPage(const char* title, const char* desc);
void run(int op);
std::string binary(std::uint64_t n);
std::string hex(std::uint64_t n);