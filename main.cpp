#pragma once
#include "oof.h"
#include "src/game/game.h"

int main() {
    game::game_class g{20,10,1000000};
    g.global_step(true);
    g.controller();
    std::cin.get();
    return 0;
}





