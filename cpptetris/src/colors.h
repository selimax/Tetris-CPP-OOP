#pragma once
#include <raylib.h>
#include <vector>

extern const Color empty;
extern const Color L;
extern const Color O;
extern const Color S;
extern const Color Z;
extern const Color J;
extern const Color I;
extern const Color T;

std::vector<Color> GetCellColors();