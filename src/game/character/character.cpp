#pragma once
#include "character.h"
#include <cctype>

#include "oof.h"


namespace game {
    direction & enemy::get_direction() {
        return sight_direction;
    }

    bool & enemy::get_agr() {
        return agr;
    }

    int & enemy::get_sight_distance() {
        return sight_distance;
    }

    void enemy::take_damage(int damage) {
        health = health - damage;
    }

    char & enemy::get_unique_symbol() {
        return unique_symbol;
    }

    vector_2d & enemy::get_position() {
        return pos;
    }

    int & enemy::get_health() {
        return health;
    }

    ability & enemy::get_ability() {
        return twos_ability;
    }

    int & enemy::get_owner_damage() {
        return owner_damage;
    }

    char & player::get_unique_symbol() {
        return unique_symbol;
    }

    int & player::get_health() {
        return health;
    }

    std::map<std::string,ability>& player::get_ability_map() {
        return player_ability;
    }

    void player::take_damage(int damage) {
        health = health - damage;
    }

    vector_2d & player::get_position() {
        return position;
    }

    direction & player::get_sight_direction() {
        return sight_direction;
    }
}
