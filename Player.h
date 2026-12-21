#ifndef PLAYER_H
#define PLAYER_H

using namespace std;

    class Player {
    
        public:
            Player(int input);
            string getClass();
            int getHealth();
            double getDefense();
            int getAttack();
            
            void changeStats();
            void takeDamage(int h);

            void printStats();
            
            void changeHealth(int h);
            void changeDefense(double d); // for potion use
        
        
        private:
            int health;
            int maxHealth;
            double defense;
            double maxDefense;
            int attack;
            string className;
            
            int healthPotions = 3;
            int attackPotions = 3;
            int defensePotions = 3;
            
            void printClassStats();
            
    
    };
#endif