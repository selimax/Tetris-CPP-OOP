#include "colors.h"

const Color empty = DARKGRAY;
const Color L = ORANGE;
const Color S = LIME;
const Color Z = RED;
const Color J = DARKBLUE;
const Color O = GOLD;
const Color I = SKYBLUE;
const Color T = VIOLET;

std::vector<Color> GetCellColors()
{
    return{empty, L, S, Z, J, O, I, T};
}