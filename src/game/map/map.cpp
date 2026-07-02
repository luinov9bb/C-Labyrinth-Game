#pragma once
#include "map.h"
#include <codecvt>
#include <iostream>
#include <optional>
#include <random>
#include <vector>
#include <conio.h>
#include <locale>
#include <windows.h>


namespace game {
    vector_2d dir_to_vector(direction dir)
    {
        switch (dir) {
            case direction::UP:
                return {0,-1};
            case direction::DOWN:
                return {0,1};
            case direction::LEFT:
                return {-1,0};
            case direction::RIGHT:
                return {1,0};
        }
        return {0,0};
    };


    int heuristic_range(vector_2d vec, vector_2d vec2) {
        return abs(vec.x - vec2.x) + abs(vec.y - vec2.y);
    }
    bool range_circle(vector_2d vec, vector_2d vec2, int range) {
        return  ((vec2.x - vec.x) * (vec2.x - vec.x)) + ((vec2.y - vec.y) * (vec2.y - vec.y)) <= range * range;
    }

    void map::create_empty_map()
    {
        for (int i = 0; i < y; i++) {
            for (int j = 0; j < x; j++) {
                if (i == 0 || i == y - 1 || j == 0 || j == x - 1) {
                    _map += "#";
                }
                else {
                    _map += ".";
                }
            }
        }
    }


    void map::print_map()
    {
        for (int i = 0; i < real_y; i++) {
            for (int j = 0; j < real_x; j++) {
                std::cout << _map[i * real_x + j];
            }
            std::cout << std::endl;
        }
    }

    size_t map::index(size_t x_t, size_t y_t) const {
        return ((y_t - 1) * real_x + x_t);
    }

    size_t map::index(vector_2d vec) const
    {
        return ((vec.y - 1) * real_x + vec.x);
    }

    char& map::operator[](const vector_2d& vec) {
        return _map[index(vec)];
    }

    const char& map::operator[](vector_2d vec) const
    {
        return _map[index(vec)];
    }

    void map::swap_characters(vector_2d vec1, vector_2d vec2)
    {
        char temp;
        temp = (*this)[vec1];
        (*this)[vec1] = (*this)[vec2];
        (*this)[vec2] = temp;
    }

    void map::move_character(vector_2d curr, vector_2d nex)
    {
        if ((*this)[curr + nex] != '#') {
            swap_characters(curr + nex, curr);
        }
    }

    std::string lab::Generate() {
        map = GenerateEller();
        return map;
    }

    int lab::generate_random_number(int min, int max) {
        std::uniform_int_distribution<int> prob = std::uniform_int_distribution<int>(min, max);
        return prob(rng);
    }


    std::string lab::GenerateEller() {
        std::string l;
        char index_counter = 0;
        for (int i = 0; i < real_y; i++)
            for (int j = 0; j < real_x; j++)
                l += "#";


        for (int i = 1; i < real_y - 1; i += 2) {
            for (int j = 1; j < real_x; j += 2) {
                if (l[(i * (real_x)+j)] == '#') {
                    if (index_counter == '#')
                        index_counter++;
                    l[(i * (real_x)+j)] = index_counter;
                    index_counter++;
                }
            }
            if (i != real_y - 2) {
                for (int j = 1; j < real_x - 2; j += 2) {
                    if (l[i * real_x + j] != l[i * real_x + j + 2]) {
                        if (Random()) {
                            l[i * real_x + j + 1] = ' ';

                            char old_set = l[i * real_x + j + 2];
                            char new_set = l[i * real_x + j];
                            for (int k = 1; k < real_x - 1; k += 2) {
                                if (l[i * real_x + k] == old_set) {
                                    l[i * real_x + k] = new_set;
                                }
                            }
                        }
                    }
                }

                for (int j = 1; j < real_x - 1; j += 2) {
                    char temp = l[(i * (real_x)+j)];
                    if (!Random()) {
                        l[((i + 1) * (real_x)+j)] = ' ';
                        l[((i + 2) * (real_x)+j)] = temp;
                    }
                }
                for (int j = 1; j < real_x - 1; j += 2) {
                    char temp = l[(i * (real_x)+j)];
                    int counter = 0;
                    for (int k = 1; k < real_x - 1; k += 2) {
                        if (l[((i + 2) * (real_x)+k)] == temp) {
                            counter++;
                        }
                    }
                    if (counter == 0) {
                        l[((i + 1) * (real_x)+j)] = ' ';
                        l[((i + 2) * (real_x)+j)] = temp;
                    }
                }
            }
            else {
                for (int j = 1; j < real_x - 2; j += 2) {
                    if (l[i * real_x + j] != l[i * real_x + j + 2]) {
                        l[i * real_x + j + 1] = ' ';
                    }
                }
            }

        }
        for (int i = 1; i < l.length(); i++) {
            if (l[i] != '#') {
                l[i] = ' ';
            }
        }
        return l;
    }
}