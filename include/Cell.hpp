#pragma once

#include <cstdlib>

enum class CState { SAND, WATER, STONE, ACID, SMOKE, NONE };

struct Cell { CState state; int color = rand() % 3; };