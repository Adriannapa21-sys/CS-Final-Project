using namespace std;
#include <iostream>


#include "Potion.h"
#include <thread>
#include <chrono>

    Potion::Potion() {
        
        int chance = rand() % 5;
        type = chance;
        
        switch(chance) {
            case 0:
                healthBoost = 25;
                useMessage = "The liquid is smooth and tastes sweet. You heal 25 health.\n";
                break;
            case 1:
                healthBoost = -10;
                useMessage = "The liquid tastes bitter and leaves an uneasy feeling in you. You take 10 damage.\n";
                break;
            case 2:
                defenseBoost = 0.10;
                useMessage = "The liquid has a strong burning taste, yet you feel stronger and more awake. Your defense multiplier increases by 10%.\n";
                break;
            case 3:
                defenseBoost = -0.05;
                useMessage = "The liquid is thick and has no taste at all, yet you feel as if a weight has been attached to your ankles. Your defense multiplier decreases by 5%.\n";
                break;
            case 4:
                useMessage = "The liquid feels and tastes just like ordinary water. Nothing happens to you, but maybe you should be more cautious of drinking random things next time.\n";
                break;
            
        }
        
    }
    
    void Potion::usePotion(Player& p) {
        cout << "You decide to take your chances and drink the potion." << endl;
        this_thread::sleep_for(chrono::seconds(3));
        cout << useMessage << endl;
        
        switch(type) {
            case 0:
            case 1:
                p.changeHealth(healthBoost);
                break;
            case 2:
            case 3:
                p.changeDefense(defenseBoost);
                break;
        }
        
    }
   
    