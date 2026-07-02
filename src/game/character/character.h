#pragma once
#include <iostream>
#include <functional>
#include <map>
#include <utility>
#include "../map/map.h"


namespace game {


    struct ability {
        int cooldown;
        int ability_usage_amount;
        int ability_damage;
        int cooldown_timer;
        bool charge = false;
        int charge_time;
        int charge_timer;
        std::function<std::pair<std::string,std::vector<vector_2d>>(map& map, vector_2d& position, direction dir)> ability_func;
    };


    class enemy {
    private:
        int health = 2;
        int owner_damage = 1;
        char unique_symbol = '2';
        vector_2d pos {};
        int sight_distance = 5;
        ability twos_ability{};
        bool agr = false;
        direction sight_direction;
    public:
        enemy(int health, int owner_damage, char unique_symbol, const vector_2d &pos, int sight_distance,
            ability twos_ability)
            : health(health),
              owner_damage(owner_damage),
              unique_symbol(unique_symbol),
              pos(pos),
              sight_distance(sight_distance),
              twos_ability(twos_ability) {
        }
        enemy(){};
        direction& get_direction();
        bool& get_agr();
        int& get_sight_distance();
        void take_damage(int);
        char& get_unique_symbol();
        vector_2d& get_position();
        int& get_health();
        ability& get_ability();
        int& get_owner_damage();
    };

    class player {
    private:
        int health = 3;
        char unique_symbol = '@';
        vector_2d position;
        direction sight_direction;
        std::map<std::string,ability> player_ability;
        vector_2d start_pos{2, 2};
    public:
        player(vector_2d start_pos, char unique_symbol) : position(start_pos), sight_direction(direction::LEFT),
                                                          player_ability() {
        }

        char& get_unique_symbol();
        int& get_health();
        std::map<std::string,ability>& get_ability_map();
        void take_damage(int);
        vector_2d& get_position();
        direction& get_sight_direction();
    };

}