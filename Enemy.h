#ifndef ENEMY_H
#define ENEMY_H
#include "Player.h"

using namespace std;

class Enemy {

    public:
        Enemy(int t);
        ~Enemy();
        string getType();
        void takeDamage(int h);
        void attackPlayer(Player& p);
        void printStats();
        bool isAlive();
    
    private:
        string type;
        int health;
        int maxHealth;
        int attack;
        
        //BOSS ONLY
        bool phase2Activated = false;
        int phase2ATK;
        int threshold;
        




};


#endif