#pragma once
#define OOF_IMPL
#include "game.h"

#include <thread>
#include <chrono>
#include <iostream>
#include <vector>
#include <queue>
#include <cmath>
#include <algorithm>
#include <map>


namespace game {









struct Node {
        vector_2d pos;
        double g;
        double h;
        double f;
        Node* parent;
        Node(int x, int y, double g = 0, double h = 0, Node* p = nullptr)
            : pos{x,y}, g(g), h(h), f(g + h), parent(p) {}

    };

    struct Compare {
        bool operator()(const Node* a, const Node* b) const {
            return a->f > b->f;
        }
    };

    bool isValid(int x, int y, const map& s_map) {
        return x >= 0 && y >= 0 && x < s_map.size().x && y < s_map.size().y && s_map[{x,y}] != '#';
    }

    std::vector<vector_2d> aStar(map& s_map, vector_2d start, vector_2d goal) {
        std::priority_queue<Node*, std::vector<Node*>, Compare> openList;
        std::vector<std::vector<bool>> closed(s_map.size().x, std::vector<bool>(s_map.size().y, false));

        Node* startNode = new Node(start.x, start.y, heuristic_range(start, goal));
        openList.push(startNode);

        int dx[4] = {1, -1, 0, 0};
        int dy[4] = {0, 0, 1, -1};

        while (!openList.empty()) {
            Node* current = openList.top();
            openList.pop();

            if (current->pos.x == goal.x && current->pos.y == goal.y) {
                std::vector<vector_2d> path;
                while (current) {
                    path.push_back({current->pos.x, current->pos.y});
                    current = current->parent;
                }
                reverse(path.begin(), path.end());
                return path;
            }

            closed[current->pos.x][current->pos.y] = true;

            for (int i = 0; i < 4; ++i) {
                int nx = current->pos.x + dx[i];
                int ny = current->pos.y + dy[i];

                if (!isValid(nx, ny, s_map) || closed[nx][ny]) continue;

                double newG = current->g + 1;
                double newH = heuristic_range({nx, ny}, goal);

                Node* neighbor = new Node(nx, ny, newG, newH, current);
                openList.push(neighbor);
            }
        }

        return {}; // пути нет
    }












    std::pair<std::string,std::vector<vector_2d>> enemy_ability_laser(map& s_map,vector_2d& pos,direction dir) {
        map temp_map{s_map};
        std::vector<vector_2d> pos_col;
        vector_2d step_vec;
        vector_2d endpoint = pos;
        switch (dir) {
            case direction::UP:
                step_vec = {0,-1};
                break;
            case direction::DOWN:
                step_vec = {0,1};
                break;
            case direction::LEFT:
                step_vec = {-1,0};
                break;
            case direction::RIGHT:
                step_vec = {1,0};
                break;
        }
        char laser_char;
        switch (dir) {
            case direction::UP:
            case direction::DOWN:
                laser_char = '|';
                break;
            case direction::LEFT:
            case direction::RIGHT:
                laser_char = '-';
                break;
        }
        while (temp_map[endpoint + step_vec] != '#') {
            endpoint = endpoint + step_vec;
            if (temp_map[endpoint] != ' ') pos_col.push_back(endpoint);
            temp_map[endpoint] = laser_char;
        }
        return {temp_map.get_map(),pos_col};
    };



    std::pair<std::string,std::vector<vector_2d>> enemy_ability_dash(map& s_map,vector_2d& pos,direction dir) {
        map temp_map{s_map};
        std::vector<vector_2d> pos_col;
        vector_2d step_vec;
        vector_2d endpoint = pos;
        switch (dir) {
            case direction::UP:
                step_vec = {0,-1};
                break;
            case direction::DOWN:
                step_vec = {0,1};
                break;
            case direction::LEFT:
                step_vec = {-1,0};
                break;
            case direction::RIGHT:
                step_vec = {1,0};
                break;
        }
        char dash_char;
        switch (dir) {
            case direction::UP:
                dash_char = 24;
                break;
            case direction::DOWN:
                dash_char = 25;
                break;
            case direction::LEFT:
                dash_char = 27;
                break;
            case direction::RIGHT:
                dash_char = 26;
                break;
        }
        for (int i = 0; i < 2 && temp_map[endpoint + step_vec] != '#'; i++) {
            endpoint = endpoint + step_vec;
            if (temp_map[endpoint] != ' ') {
                pos_col.push_back(endpoint);
                endpoint = endpoint - step_vec;
            }
            temp_map[endpoint] = dash_char;
        }
        s_map.swap_characters(pos,endpoint);
        pos = endpoint;
        return {temp_map.get_map(),pos_col};
    };



    std::pair<std::string,std::vector<vector_2d>> player_ability_laser(map& s_map,vector_2d& pos,direction dir) {
        map temp_map{s_map};
        std::vector<vector_2d> pos_col;
        vector_2d step_vec;
        vector_2d endpoint = pos;
        switch (dir) {
            case direction::UP:
                step_vec = {0,-1};
                break;
            case direction::DOWN:
                step_vec = {0,1};
                break;
            case direction::LEFT:
                step_vec = {-1,0};
                break;
            case direction::RIGHT:
                step_vec = {1,0};
                break;
        }
        char laser_char;
        switch (dir) {
            case direction::UP:
            case direction::DOWN:
                laser_char = '|';
                break;
            case direction::LEFT:
            case direction::RIGHT:
                laser_char = '-';
                break;
        }
        while (temp_map[endpoint + step_vec] != '#') {
            endpoint = endpoint + step_vec;
            if (temp_map[endpoint] != ' ') pos_col.push_back(endpoint);
            temp_map[endpoint] = laser_char;
        }
        return {temp_map.get_map(),pos_col};
    };
    std::pair<std::string,std::vector<vector_2d>> player_ability_dash(map& s_map,vector_2d& pos,direction dir) {
        map temp_map{s_map};
        std::vector<vector_2d> pos_col;
        vector_2d step_vec;
        vector_2d endpoint = pos;
        switch (dir) {
            case direction::UP:
                step_vec = {0,-1};
                break;
            case direction::DOWN:
                step_vec = {0,1};
                break;
            case direction::LEFT:
                step_vec = {-1,0};
                break;
            case direction::RIGHT:
                step_vec = {1,0};
                break;
        }
        char dash_char;
        switch (dir) {
            case direction::UP:
                dash_char = 24;
                break;
            case direction::DOWN:
                dash_char = 25;
                break;
            case direction::LEFT:
                dash_char = 27;
                break;
            case direction::RIGHT:
                dash_char = 26;
                break;
        }
        for (int i = 0; i < 2 && temp_map[endpoint + step_vec] != '#'; i++) {
            endpoint = endpoint + step_vec;
            if (temp_map[endpoint] != ' ') {
                pos_col.push_back(endpoint);
                endpoint = endpoint - step_vec;
            }
            temp_map[endpoint] = dash_char;
        }
        s_map.swap_characters(pos,endpoint);
        pos = endpoint;
        return {temp_map.get_map(),pos_col};
    };

         void game_class::controller()
         {
            bool is_on_step = true;
            bool is_allowed_movement = true;
            bool sub_step = false;
             while (!endgame) {
                 char key = getch();
                 key = tolower(key);
                 #ifdef DEBUG
                    std::cout << key << std::endl;
                 #endif // DEBUG

                 switch (key) {
                 case 'a': {
                     if(is_allowed_movement){
                        move_player({-1, 0});
                        _player.get_sight_direction() = direction::LEFT;
                        is_on_step = true;
                     } else{
                        _player.get_sight_direction() = direction::LEFT;
                        is_on_step = false;
                        is_allowed_movement = true;
                     }
                 } break;
                 case 'w': {
                     if(is_allowed_movement){
                        move_player({0, -1});
                        _player.get_sight_direction() = direction::UP;
                        is_on_step = true;
                     } else{
                        _player.get_sight_direction() = direction::UP;
                        is_on_step = false;
                        is_allowed_movement = true;
                     }
                 } break;
                 case 'd': {
                     if(is_allowed_movement){
                        move_player({1, 0});
                        _player.get_sight_direction() = direction::RIGHT;
                        is_on_step = true;
                     }else{
                         _player.get_sight_direction() = direction::RIGHT;
                        is_on_step = false;
                        is_allowed_movement = true;
                     }
                 } break;
                 case 's': {
                    if(is_allowed_movement){
                        move_player({0, 1});
                        _player.get_sight_direction() = direction::DOWN;
                        is_on_step = true;
                    } else {
                        _player.get_sight_direction() = direction::DOWN;
                        is_on_step = false;
                        is_allowed_movement = true;
                    }
                 } break;
                 case 'z': {
                    is_on_step = false;
                    is_allowed_movement = false;
                 } break;
                 case ' ': {
                     if (is_allowed_movement) {
                         is_on_step = ability_handler(_player.get_ability_map()["laser"]);
                     }
                     else
                     {
                         is_on_step = ability_handler(_player.get_ability_map()["dash"]);
                         is_allowed_movement = true;
                     }
                 } break;
                         default: {
                             is_on_step = false;
                         }
                 }
                 HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
                 COORD coord;
                 coord.X = 0;
                 coord.Y = _map.get_Y() * 2 + 2;
                 SetConsoleCursorPosition(hConsole, coord);

                 if(is_on_step){
                    global_step(sub_step);
                 }

             }
         }

         void game_class::frame() {
             if (!endgame) {
#ifdef DEBUG
                 std::cout << "frame" << std::endl;
                 std::cout << _player.get_position().x << " " << _player.get_position().y << std::endl;
                 //_map.set_map(_labyrinth.Generate());
#endif
                 int i = 0;
                 for (auto& cell : screenConsole) {
                     cell.m_letter = _map[i];
                     if (_map[i] == '#') {
                         cell.m_format.m_fg_color = {255,0,200};
                         cell.m_format.m_bg_color = {255,0,200};
                     }
                     else if(_map[i] == _player.get_unique_symbol()){
                         cell.m_format.m_fg_color = {255,0,0};
                         cell.m_format.m_bg_color = {0,255,0};
                     }
                     else if(_map[i] == '|' || _map[i] == '-') {
                         cell.m_format.m_fg_color = {255,0,0};
                         cell.m_format.m_bg_color = {0,0,0};
                     }
                     else if(_map[i] == '$'){
                         cell.m_format.m_fg_color = {255,0,0};
                         cell.m_format.m_bg_color = {255,0,0};
                     } else if(_map[i] == 'E'){
                         cell.m_format.m_fg_color = {0,0,255};
                         cell.m_format.m_bg_color = {0,0,255};
                     }
                     else {
                         cell.m_format.m_fg_color = {255,255,255};
                         cell.m_format.m_bg_color = {0,0,0};
                     }
                     i++;
                 }
                 std::cout << screenConsole.get_string();
                 HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
                 SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
                 COORD coord;
                 coord.X = 0;
                 coord.Y = _map.get_Y() * 2 + 1;
                 SetConsoleCursorPosition(hConsole, coord);
                 std::cout << "hp: " << _player.get_health() << std::endl;
             }
         }

         void game_class::sub_frame(std::string map) {
            #ifdef DEBUG
             std::cout << "sub_frame" << std::endl;
             std::cout << _player.get_position().x << " " << _player.get_position().y << std::endl;
             //_map.set_map(_labyrinth.Generate());
            #endif
             int i = 0;
             for (auto& cell : screenConsole) {
                 cell.m_letter = map[i];
                 if (map[i] == '#') {
                     cell.m_format.m_fg_color = {255,0,200};
                     cell.m_format.m_bg_color = {255,0,200};
                 }
                 else if(map[i] == _player.get_unique_symbol()){
                     cell.m_format.m_fg_color = {255,0,0};
                     cell.m_format.m_bg_color = {0,255,0};
                 }
                 else if(map[i] == '|' || map[i] == '-'){
                     cell.m_format.m_fg_color = {255,0,0};
                     cell.m_format.m_bg_color = {0,0,0};
                 }
                 else if (map[i] == 'C') {
                     cell.m_format.m_fg_color = {255,0,0};
                     cell.m_format.m_bg_color = {0,0,255};
                 }
                 else if(_map[i] == 'E'){
                     cell.m_format.m_fg_color = {0,0,255};
                     cell.m_format.m_bg_color = {0,0,255};
                 }
                 else {
                     cell.m_format.m_fg_color = {255,255,255};
                     cell.m_format.m_bg_color = {0,0,0};
                 }
                 i++;
             }
             std::cout << screenConsole.get_string();
             HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
             SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
             COORD coord;
             coord.X = 0;
             coord.Y = _map.get_Y() * 2 + 1;
             SetConsoleCursorPosition(hConsole, coord);
             std::this_thread::sleep_for(std::chrono::milliseconds(200));
         }

         void game_class::print_text_map(map &s_map, std::string text, int y) {
             size_t map_width = s_map.size().x;
             size_t map_height = s_map.size().y;

             if (y < 0 || y >= map_height) {
                 std::cerr << "Invalid row index!" << std::endl;
                 return;
             }

             size_t text_length = text.size();
             size_t start_pos = (map_width - text_length) / 2;

             std::string &map_data = s_map.get_map();

             for (size_t i = 0; i < text_length; ++i) {
                 map_data[y * map_width + start_pos + i] = text[i];
             }
         }

         void game_class::print_of_map(std::initializer_list<std::pair<std::string,int>> text) {
             map s_map(_map);
             for (auto& i : s_map.get_map()) {
                 i = '$';
             }
             for (auto& i : text) {
                 print_text_map(s_map,i.first, i.second);
             }
             int i = 0;
             s_map[0] = '+';
             s_map[s_map.size().x - 1] = '+';
             s_map[{0, s_map.size().y}] = '+';
             s_map[s_map.size() - vector_2d{1,0}] = '+';
             for (int i = 1; i < s_map.size().x - 1; i++) {
                 s_map[i] = '-';
             }
             for (int i = 1; i < s_map.size().x - 1; i++) {
                 s_map[{i, s_map.size().y}] = '-';
             }
             for (int i = 2; i < s_map.size().y; i++) {
                 s_map[{0,i}] = '|';
                 s_map[{s_map.size().x - 1,i}] = '|';
             }
             for (auto& cell : screenConsole) {
                 cell.m_letter = s_map[i];
                 if (cell.m_letter == '$') {
                     cell.m_format.m_fg_color = {255,0,0};
                     cell.m_format.m_bg_color = {255,0,0};
                 }
                 else if (cell.m_letter == '|' || cell.m_letter == '-' || cell.m_letter == '+') {
                     cell.m_format.m_fg_color = {0,255,0};
                     cell.m_format.m_bg_color = {0,0,0};
                 }
                 else {
                     cell.m_format.m_fg_color = {255,255,255};
                     cell.m_format.m_bg_color = {0,0,0};
                 }
                 i++;
             }
             std::cout << screenConsole.get_string();
             HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
             SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
             COORD coord;
             coord.X = 0;
             coord.Y = _map.get_Y() * 2 + 1;
             SetConsoleCursorPosition(hConsole, coord);
         }


         void game_class::A_star_step(map& s_map, vector_2d& pos, vector_2d destination,enemy& _enemy) {
                std::vector<vector_2d> temp = aStar(s_map,pos,destination);
                if (!temp.empty()) {
                    _enemy.get_ability().charge_timer = _enemy.get_ability().charge_time;
                    #ifdef DEBUG
                    std::cout << pos.x << " " << pos.y << " | " << (temp[1]).x << " " << (temp[1]).y << std::endl;
                    #endif
                    if (temp[1] == destination) {
                        _player.take_damage(_enemy.get_owner_damage());
                        return;
                    }
                    else if (s_map[temp[1]] == ' ' )
                    {
                        s_map.swap_characters(pos, temp[1]);
                        pos = temp[1];
                    }
                }
         }

         bool game_class::valid_dir(vector_2d vec,direction dir,int range) {
             if (range < 0) return false;
             vector_2d dir_vec = dir_to_vector(dir);
             vector_2d temp = vec + dir_vec;
             for (int i = 1;i < range; i++) {
                 if (_map[temp] == '#') return false;
                 temp = temp + dir_vec;
             }
             return true;
         }

         void game_class::vin_game() {
             endgame = true;
             print_of_map({{"You Vin!!!", _map.size().y / 2}});
             std::cin.get();
         }


         void game_class::generate_enemies(std::initializer_list<std::pair<std::string, int>> enemy_) {
                for (auto& i : enemy_) {
                    for (int j = 0; j < i.second; ++j) {
                        enemies.emplace_back(enemies_template[i.first]);
                    }
                }
         }

         void game_class::generate_enemies_position() {
             std::vector<vector_2d> temp_arr;
             int enemy_distanse = 5;
             for (int y = 1; y < _map.size().y - 1; y++) {
                 for (int x = 1; x < _map.size().x - 1; x++) {
                     if (_map[{x,y}] == ' ' && !range_circle({x,y},_player.get_position(), 7)) {
                         temp_arr.push_back({x,y});
                     }
                 }
             }
             for (auto& i : enemies) {
                 while (true) {
                     int rnd = _labyrinth.generate_random_number(0, temp_arr.size());
                     if (_map[temp_arr[rnd]] != ' ') continue;
                     for (auto& i : enemies) {
                         if (range_circle(temp_arr[rnd],i.get_position(), enemy_distanse)) goto c;
                     }
                     i.get_position() = temp_arr[rnd];
                     break;
                     c:
                     continue;
                 }
             }
         }

         bool game_class::ability_handler(ability &ability_) {
             if ((ability_.cooldown_timer == 0 && ability_.ability_usage_amount != 0) || (ability_.cooldown == -1 && ability_.ability_usage_amount != 0)) {
                 ability_.cooldown_timer = ability_.cooldown + 1;
                 auto temp = ability_.ability_func(_map,_player.get_position(),_player.get_sight_direction());
                 sub_frame(temp.first);
                 for (auto& i : enemies) {
                     for (auto& j : temp.second) {
                         if (i.get_position() == j) {
                             i.take_damage(ability_.ability_damage);
                         }
                     }
                 }
                 enemies_death();
                 return true;
             }
             return false;
         }

        bool game_class::ability_handler_enemies(enemy& _enemy, direction dir) {
             ability& ability_ = _enemy.get_ability();
                 if ((ability_.cooldown_timer == 0 && ability_.ability_usage_amount != 0) || (ability_.cooldown == -1 && ability_.ability_usage_amount != 0)) {
                     if (!ability_.charge) {
                         ability_.cooldown_timer = ability_.cooldown + 1;
                         --ability_.ability_usage_amount;
                         auto temp = ability_.ability_func(_map,_enemy.get_position(),dir);
                         sub_frame(temp.first);
                         for (auto& j : temp.second) {
                             if (_player.get_position() == j) {
                                 _player.take_damage(ability_.ability_damage);
                             }
                         }
                         return true;
                     } else {
                         if (ability_.charge_timer == 0 && ability_.ability_usage_amount != 0) {
                             ability_.cooldown_timer = ability_.cooldown + 1;
                             --ability_.ability_usage_amount;
                             auto temp = ability_.ability_func(_map,_enemy.get_position(),dir);
                             sub_frame(temp.first);
                             for (auto& j : temp.second) {
                                 if (_player.get_position() == j) {
                                     _player.take_damage(ability_.ability_damage);
                                 }
                             }
                             return true;
                         } else {
                             map temp(_map);
                             temp[_enemy.get_position()] = 'C';
                             ability_.charge_timer--;
                             sub_frame(temp.get_map());
                             return true;
                         }
                     }
                 }
                 return false;
             }

         void game_class::enemies_death() {
             for (int i = 0; i < enemies.size(); i++) {
                 if (enemies[i].get_health() <= 0) {
                     _map[enemies[i].get_position()] = ' ';
                     enemies.erase(enemies.begin() +  i);
                 }
             }
         }

         void game_class::players_death()
         {
             print_of_map({{"Game over", _map.size().y / 2}});
             endgame = true;
         }

         void game_class::move_player(vector_2d future_vec)
         {
            vector_2d endpoint = _player.get_position() + future_vec;
             if (_map[endpoint] == 'E') vin_game();
            if(_map[endpoint] != '#' && _map[endpoint] != '2' && _map[endpoint] != '3' && _map[endpoint] != '9'){
                _map.swap_characters(_player.get_position(), endpoint);
                _player.get_position() = endpoint;
            }
         }


         void game_class::global_step(bool sub_step)
         {
             for (auto& i : _player.get_ability_map()) {
                 if (i.second.cooldown_timer) i.second.cooldown_timer -= 1;
             }
             for (auto& i : enemies) {
                 if (i.get_ability().cooldown_timer) i.get_ability().cooldown_timer -= 1;
             }
             for (auto& i : enemies)
             if(range_circle(i.get_position(),_player.get_position(),i.get_sight_distance())){
                    bool step = true;
                    if (i.get_unique_symbol() == '2') {
                        auto pair = i.get_position()|_player.get_position();
                        if (valid_dir(i.get_position(),pair.first,pair.second) && pair.second == 3 && pair.second != -1) {
                            if (ability_handler_enemies(i,pair.first)) {
                                step = false;
                            };
                            #ifdef DEBUG
                                std::cout << "enemy ability cast\n range:" << pair.second << std::endl;
                            #endif
                        }
                    }
                 if (i.get_unique_symbol() == '9') {
                     auto pair = i.get_position()|_player.get_position();
                     if ((valid_dir(i.get_position(),pair.first,pair.second) && pair.second != -1)) {
                         i.get_direction() = pair.first;
                         if (ability_handler_enemies(i,i.get_direction())) {
                             step = false;
                         };

                        #ifdef DEBUG
                            std::cout << "enemy ability cast\n range:" << pair.second << std::endl;
                        #endif
                     } else
                     if (i.get_ability().charge_timer == 0) {
                         if (ability_handler_enemies(i,i.get_direction())) {
                             step = false;
                         };
                     }
                 }
                 if (step) A_star_step(_map,i.get_position(),_player.get_position(),i);
                    #ifdef DEBUG
                        std::cout << "step enemy:"  << i.get_position().x << " " << i.get_position().y << std::endl;
                    #endif
             }
             frame();
             if(_player.get_health() <= 0){
                 players_death();
             }
         }


         game_class::game_class(size_t x, size_t y, uint32_t seed) : _map(map{x, y}), _labyrinth(lab{_map, seed}),
                                                                     _player({2, 2}, 'x'),
                                                                     screenConsole{
                                                                         static_cast<int>(_map.get_X() * 2 + 1),
                                                                         static_cast<int>(_map.get_Y() * 2 + 1), ' '
                                                                     } {
            #define WIN64
            #ifdef WIN64

             HANDLE const handle = GetStdHandle(STD_OUTPUT_HANDLE);
             if (handle == INVALID_HANDLE_VALUE)
             {
                 std::terminate(); // error handling
             }

             DWORD dwMode = 0;
             if (!GetConsoleMode(handle, &dwMode))
             {
                 std::terminate(); // error handling
             }

             if (dwMode & ENABLE_VIRTUAL_TERMINAL_PROCESSING)
             {
                 // VT mode is already enabled
                 return;
             }

             dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
             if (!SetConsoleMode(handle, dwMode))
             {
                 std::terminate(); // error handling
             }
            #endif
             _map.set_map(_labyrinth.Generate());
             _map[_map.size() - vector_2d{1,1}] = 'E';
             _player.get_ability_map()["laser"] = ability{
                 1, -1, 1,0,
                 false,0,0,[](map &s_map, vector_2d &pos, direction dir) { return player_ability_laser(s_map, pos, dir); }
             };
             _player.get_ability_map()["dash"] = ability{
                 1, -1, 1,0
                 ,false,0,0,[](map &s_map, vector_2d &pos, direction dir) { return player_ability_dash(s_map, pos, dir); }
             };
             print_of_map({
                 {"WASD: move", _map.size().y / 10}, {"Space: ability", _map.size().y / 10 * 2},
                 {"Z+WASD: rotate view", _map.size().y / 10 * 3}, {"Z+Space: alt ability", _map.size().y / 10 * 4}
             });
             std::cin.get();
             enemies_template["2"] = {2,1,'2',{0,0},6,ability{
             1,2,1,0, false,1,0, &enemy_ability_dash}};
             enemies_template["9"] = {3,1,'9',{0,0},5,ability{
             1,3,1,0, true,1,1,&enemy_ability_laser}};

             generate_enemies({{"2", 7},{"9", 7}});
             generate_enemies_position();
             A_star_step(_map,enemies[3].get_position(),_player.get_position(),enemies[3]);
             for (auto& i : enemies) _map[i.get_position()] = i.get_unique_symbol();
             _map[_player.get_position()] = _player.get_unique_symbol();

         }

}