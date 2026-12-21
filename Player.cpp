using namespace std;
#include <iostream>


#include "Player.h"


    Player::Player(int input){
        switch(input){
            case 0:
                className = "Warrior";
                health = 145;
                maxHealth = 155;
                defense = 1.0;
                maxDefense = .75;
                attack = 30;
                break;
            
            case 1:
                className = "Tank";
                health = 220;
                maxHealth = 250;
                defense = 0.9;
                maxDefense = 0.5;
                attack = 25;
                break;
    
            case 2:
                className = "Rouge";
                health = 120;
                maxHealth = 130;
                defense = 1.0;
                maxDefense = 0.9;
                attack = 60;
                break;
        }
        printClassStats();
    }
    
    double Player::getDefense() {
        return defense;
    }
    
    void Player::takeDamage(int h) {
        health -= h;
    }
    
    int Player::getHealth() {
        return health;
    }   
    
    int Player::getAttack() {
        return attack;
    }
    
    
    void Player::printClassStats() {
        cout << "------" << endl;
        cout << "You chose: " << className << endl;
        cout << "Maximum Health: " << maxHealth << endl;
        cout << "Starting Defense Multiplier: " << defense << endl;
        cout << "Starting Attack Damage: " << attack << endl;
        cout << "------" << endl;
    }
    
    
    void Player::changeHealth(int h) {
        
        health += h;
        
        if (health > maxHealth) {
            health = maxHealth;
        }
        
    }

    void Player::changeDefense(double d) {
        
        defense -= d;
        
        if (defense <= maxDefense) {
            defense = maxDefense;
        }
        
    }