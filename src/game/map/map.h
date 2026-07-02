#pragma once
#include <codecvt>
#include <iostream>
#include <optional>
#include <random>
#include <vector>
#include <conio.h>
#include <locale>
#include <map>
#include <windows.h>

namespace game {
    enum direction {
        UP, DOWN, RIGHT, LEFT
    };
    struct vector_2d {
        int x;
        int y;
        vector_2d operator+(vector_2d other) const {
            return { x + other.x, y + other.y };
        }
        vector_2d operator-(vector_2d other) const {
            return { x - other.x, y - other.y };
        }
        bool operator<(const vector_2d& other) const {
            return (x < other.x && y < other.y) || (x < other.x && y == other.y) || (x == other.x && y < other.y);
        }
        bool operator>(const vector_2d& other) const {
            return (x > other.x && y > other.y) || (x > other.x && y == other.y) || (x == other.x && y > other.y);
        }
        bool operator==(const vector_2d& other) const {
            return (x == other.x && y == other.y);
        }
        bool operator!=(const vector_2d& other) const {
            return (x != other.x || y != other.y);
        }
        vector_2d operator*(const vector_2d& other) const {
            return { x * other.x, y * other.y };
        }
        int operator~() const {
            return static_cast<int>(x + y);
        }
        std::pair<direction,int> operator|(const vector_2d& other) const {
            if (other.x != x && other.y != y) return {direction::DOWN,-1};
            {
                vector_2d temp = (*this - other);
                if (temp.x > 0 && temp.y == 0) return {direction::LEFT,abs(~temp)};
                if (temp.x < 0 && temp.y == 0) return {direction::RIGHT,abs(~temp)};
                if (temp.y > 0 && temp.x == 0) return {direction::UP,abs(~temp)};
                if (temp.y < 0 && temp.x == 0) return {direction::DOWN,abs(~temp)};

            }
            return {direction::DOWN,-1};
        }
        vector_2d operator^(const int sqr) const {
            return { static_cast<int>(pow(x,sqr)) , static_cast<int>(pow(y,sqr)) };
        }
    };
    vector_2d dir_to_vector(direction dir) ;

    inline vector_2d sqrt(vector_2d vec) {
        return {static_cast<int>(std::sqrt(vec.x)),static_cast<int>(std::sqrt(vec.y))};
    }
    int heuristic_range(vector_2d vec, vector_2d vec2);
    bool range_circle(vector_2d vec, vector_2d vec2, int range);
    class map {
    public:
        map(size_t x, size_t y) : x(x), y(y) {}
        ~map() {}
        void create_empty_map();
        void print_map();
        size_t index(size_t x_t, size_t y_t) const;
        size_t index(vector_2d vec) const;
        vector_2d size() const { return { static_cast<int>(real_x) , static_cast<int>(real_y)}; }
        char &operator[](const vector_2d &vec);
        char& operator[](int i) { return _map[i]; };
        const char& operator[](vector_2d vec) const;
        void swap_characters(vector_2d vec1, vector_2d vec2);
        void move_character(vector_2d curr, vector_2d nex);
        size_t get_X() const { return x; }
        size_t get_Y() const { return y; }
        vector_2d get_vector() const { return { static_cast<int>(x), static_cast<int>(y) }; }
        void set_map(std::string map) { _map = map; }
        std::string& get_map() { return  _map; }
    private:
        size_t x;
        size_t real_x = x * 2 + 1;
        size_t y;
        size_t real_y = y * 2 + 1;
        std::string _map;

    };

    class lab {
    public:
        lab(map map, unsigned int seed) : x(map.get_X()), y(map.get_Y()), seed(seed) { rng.seed(seed); Generate(); };
        std::string Generate();
        int generate_random_number(int min, int max);
    private:
        bool Random() { return prob(rng); };
        std::string GenerateEller();
        uint32_t seed = 1111111;
        uint32_t x = 10, y = 5;
        uint32_t real_x = x * 2 + 1, real_y = y * 2 + 1;
        std::mt19937 rng;
        std::uniform_int_distribution<int> prob = std::uniform_int_distribution<int>(0, 1);
        std::string map;
    };
}
