#include "oof.h"
#include "windows.h"
#include "./character/character.h"
namespace game {
    class game_class {
    private:
        map _map;
        player _player;
        lab _labyrinth;
        std::vector<enemy> enemies;
        std::map<std::string,enemy> enemies_template;
        oof::screen<std::string> screenConsole;
        bool endgame = false;
        void generate_enemies(std::initializer_list<std::pair<std::string,int>> enemy);
        void generate_enemies_position();
        bool ability_handler(ability& ability_);
        bool ability_handler_enemies(enemy& _enemy, direction dir);
        void frame();
        void sub_frame(std::string map);
        void print_text_map(map& s_map, std::string text,int y);
        void print_of_map(std::initializer_list<std::pair<std::string,int>>  text);
        void A_star_step(map& s_map, vector_2d& pos,vector_2d destination,enemy& _enemy);
        bool valid_dir(vector_2d vec, direction dir, int range);
        void vin_game();
    public:
        void players_death();
        void enemies_death();
        void move_player(vector_2d future_vec);
        void controller();
        void global_step(bool sub_step);
        game_class(size_t x, size_t y, uint32_t seed);

    };
}
