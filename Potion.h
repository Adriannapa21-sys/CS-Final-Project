#ifndef POTION_H
#define POTION_H
#include "Player.h"

using namespace std;

    class Potion {
    
        public:
            Potion();
            void usePotion(Player& p);
        
        
        private:
            int type;
            int healthBoost = 0;
            double defenseBoost = 0;
            string useMessage;
            
    
    };



#endif