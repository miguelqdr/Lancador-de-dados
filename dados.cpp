#include <random>
#include "dados.hpp"

int roll_dice(int lados){
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, lados);
    return dist(gen);
}
int d4(){ return roll_dice(4); }

int d6(){ return roll_dice(6); }

int d8(){ return roll_dice(8); }

int d10(){ return roll_dice(10); }

int d12(){ return roll_dice(12); }

int d20(){ return roll_dice(20); }

int d100(){ return roll_dice(100); }
