using namespace std;
#include <iostream>

#include <thread>
#include <vector>
#include <chrono>


#include "Enemy.h"
#include "Player.h"

    Enemy::Enemy(int t) {
        
        switch(t) {
            //zone one enemies (starter zone)
            case 0:
                type = "Zombie";
                maxHealth = health = 30;
                attack = 5;
                break;
            case 1:
                type = "Troll";
                maxHealth = health = 35;
                attack = 10;
                break;
            case 2:
                type = "Worm";
                maxHealth = health = 25;
                attack = 5;
                break;
            case 3:
                type = "Skeleton";
                maxHealth = health = 10;
                attack = 15;
                break;
                
            //zone two enemies (forest area)
            case 4:
                type = "Wolf";
                maxHealth = health = 30;
                attack = 15;
                break;
            
            case 5:
                type = "Cursed Wolf";
                maxHealth = health = 45;
                attack = 25;
                break;
                
            case 6:
                type = "Mossy Skeleton";
                maxHealth = health = 35;
                attack = 15;
                break;
            
            
            //zone 3 enemies (the kingdom area)
            case 7:
                type = "Undead Guard";
                maxHealth = health = 55;
                attack = 30;
                break;
            
            case 8:
                type = "Skeleton";
                maxHealth = health = 25;
                attack = 15;
                break;
                
            case 9:
                type = "Cursed Spirit";
                maxHealth = health = 30;
                attack = 25;
                break;
                
            case 10:
                type = "Undead Guarian";
                maxHealth = health = 100;
                attack = 5;
                break;
            
            //the final boss
            case 100:
                type = "--Fallen King--";
                maxHealth = health = 200;
                attack = 15;
                
                threshold = 100;
                phase2ATK = 30;
                break;
            
                
        }
        
    }
    
    Enemy::~Enemy() {
        cout << type << " has been killed!" << endl;
    }
    
    
    string Enemy::getType() {
        return type;
    }
    
    
    void Enemy::takeDamage(int h) {
        health -= h;
        if (health <= 0) {
            health = 0;
        }
        
        
        // boss things for phase 2
        if(type == "--Fallen King--"){
            if(health <= threshold && health > 0){
                if(!phase2Activated){
                    cout << "the king roars and you get knocked away. \n";
                    this_thread::sleep_for(chrono::seconds(1));
                    cout << "you open your eyes and see his armor shine";
                    this_thread::sleep_for(chrono::seconds(1));
                    cout << "'kingdom must be defended at all costs.' the king coldly says";
                    this_thread::sleep_for(chrono::seconds(1));
                    cout << "--     PHASE 2     --\n\n the bosses attack has doubled.";
                    
                    
                    phase2Activated = true;
                    health += 30;
                    attack = phase2ATK;
                    
                }
            }
        }
        
        
    }
    
    
    void Enemy::attackPlayer(Player& p) {
        p.takeDamage(p.getDefense() * attack);
    }
    
    bool Enemy::isAlive(){
        return health > 0;
    }
    
    
    void Enemy::printStats() {
        
        cout << "------" << endl;
        cout << "Type: " << type << endl;
        cout << "Current Health: " << health << endl;
        cout << "------" << endl;
        
    }