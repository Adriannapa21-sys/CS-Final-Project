using namespace std;

#include <iostream>
//kj
// https://www.geeksforgeeks.org/cpp/how-to-add-timed-delay-in-cpp/
// (used this to find out how to add a time delay for cout and functions in general.)
#include <thread>
#include <vector>
#include <chrono>

//other files
#include "Player.h"
#include "Enemy.h"
#include "rooms.h"
#include "Potion.h"

//helper functions
void fight(Player& player, vector<Enemy*>& enemiesRoom0, bool& death, int room, bool& bossDefeated);
bool isSafeRoom(int currentRoom);
bool lockGame();

void collapse(int currentRoom, int prevRoom, int& movesLeft, bool& death);



int main(){
    
    cout << "Welcome To...\nThe Fallen Kingdom\n\n";
    
    // ASCII ART //
    cout << " -::::::                        ::::::- " << endl;
    cout << " ==-:::::                      :::::-== " << endl;
    cout << " ===-::::::                  ::::::-=== " << endl;
    cout << " =====-::::::              ::::::-===== " << endl;
    cout << "  ======-::::::          ::::::-======  " << endl;
    cout << "    ======-::::::      ::::::-======    " << endl;
    cout << "      ======-:::::    :::::-======      " << endl;
    cout << "        ======::::::::::::======        " << endl;
    cout << "          =====-::::::::-=====          " << endl;
    cout << "            ====-:::::-=====            " << endl;
    cout << "              -:::::-=====              " << endl;
    cout << "            ::::::-=====::::            " << endl;
    cout << "     ----  :::::-======-:::::  ----     " << endl;
    cout << "     -::--:::::-========-::::::-::-     " << endl;
    cout << "      -----::-=====  =====-::-----      " << endl;
    cout << "       -+=---=====    =====---=+=       " << endl;
    cout << "      +-=+=-----        -----=+=-+      " << endl;
    cout << "  ---=+=-+== --:--    --:-- -=+==+=---  " << endl;
    cout << " **=--+=-=    ----    ----     -=+--=** " << endl;
    cout << "*****=--                        --=*****" << endl;
    cout << "*******-                         +******" << endl;
    cout << "  #*#                              **#  " << endl;
    
    
    // Website used to convert image to ASCII: https://www.asciiart.eu/image-to-ascii
    // AI was used to generate the individual cout statements for each line of the ASCII art, due to how tedious it would be to write them by hand.
    
    
    //makes program wait a second
    this_thread::sleep_for(chrono::seconds(2));
    cout << "\nPlease choose a class by entering the corresponding number:\n1. Warrior\n2. Tank\n3. Rouge\n";
    
    
// ------------------------------------------------------------------------ //
//                  Game start              //
    

    int action;
    int prevRoom = 0;
    int currentRoom = 0;
    bool death = false;
    int Chance;
    srand(time(0));
    
    //this is for the final part after the boss is defeated
    bool bossDefeated = false;
    int movesLeft = 10;
    
    // Create vector of Enemy pointers
    vector<Enemy*> enemiesRoom0;
    
    // Potion pointer
    Potion* potion = nullptr;
    
    //vector to ensure rooms that were visited
    vector<bool> visited;
    for (int i = 0; i < 20; i++) {
        visited.push_back(false);
    }
    
    
    cin >> action;
    
    
    // User chooses a class
    while (action < 1 || action > 3) {
        cout << "Invalid class. Try again: ";
        cin >> action;
    }

    Player player(action - 1);
    
    
   
    //this is where the game is gonna be. once death = true, game should end
    while(death == false){
        prevRoom = currentRoom;
        
        //user moves with this
        changeRoom(action, currentRoom, prevRoom);
        
        //this is supposed to happen after boos defeated so we check that
        if(bossDefeated){
            collapse(currentRoom, prevRoom, movesLeft, death);
        }
        
        //if the user looks in the inventory, makes sure not to have an encounter
        else if(prevRoom != currentRoom){
            //rolls for an encounter if room isnt a safe room
            
            if(!isSafeRoom(currentRoom)){
               Chance = rand() % 10; 
            }
            else{
                Chance = 0;
            }
            
            
            //checks if encounter happens based on the chance
            if(Chance > 6){
                fight(player, enemiesRoom0, death, currentRoom, bossDefeated);
            }
            
            //boss always appears
            else if(currentRoom == 19){
                fight(player, enemiesRoom0, death, currentRoom, bossDefeated);
            }
            
            //potion encounter
            else{
                
                if (!visited.at(currentRoom)) { // if room hasn't been visited before
                
                    Chance = rand() % 3;
                    cout << Chance << endl;
                    
                    if (Chance == 0) {
                        potion = new Potion();
                        cout << "You find a potion on the ground. Do you drink it?\n1. Yes\n2. No\n";
                        
                        cin >> action;
                        
                        while(action != 1 && action != 2) {
                            cout << "Not a valid action.\n";
                            cin >> action;
                        }
                        
                        switch(action) {
                                case 1:
                                    potion->usePotion(player);
                                    break;
                                case 2:
                                    cout << "You ignore the potion and continue on your way." << endl;
                                    break;
                        }
                        delete potion;
                        potion = nullptr;
                        
                    }
                }
            }
             // the moment the user goes into a room, it is marked as visited, this is so duplicate potions don't spawn in
            visited.at(currentRoom) = true; // marks room as visited at the end
            
        }
       
    }
    return 0;
}

//fighting moved to its own function for better main readability since it looked
//confusing
void fight(Player& player, vector<Enemy*>& enemiesRoom0, bool& death, int room, bool& bossDefeated){
    int action;
    int Chance;
    
    
    //room based enemies - first area
    switch(room){
        case 0:
        case 1:
        case 2:
        case 3:
        case 9:
        case 10:
        case 11:
        case 12:
            enemiesRoom0.push_back(new Enemy(rand() % 4));
            break;
        
        //second area
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            enemiesRoom0.push_back(new Enemy( (rand() % 3) + 4));
            break;
        
        //last area
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
            enemiesRoom0.push_back(new Enemy( (rand() % 4) + 7));
            break;
        
        //boss
        case 19:
            enemiesRoom0.push_back(new Enemy(100));
            break;
        

    }

    // Pointer to the current enemy
    Enemy* enemy = enemiesRoom0.back();
    
    //boss appearance and description
    if(room == 19){
        
        // ASCII ART //
        
        cout << "                               .::                               " << endl;
        cout << "                              ::-=-:                             " << endl;
        cout << "                            ::::-===-.                           " << endl;
        cout << "                          .:::::-=====-                          " << endl;
        cout << "                         ::::::--=======.                        " << endl;
        cout << "                        ::::::---========.                       " << endl;
        cout << "                       .::::--:.:-=======-                       " << endl;
        cout << "                       -----:...:----=====:                      " << endl;
        cout << "                      ..........:----------                      " << endl;
        cout << "                      ..........:----------                      " << endl;
        cout << "                      .*****=:..:--=+*****.                      " << endl;
        cout << "                       ....-++:.:-=*+=----                       " << endl;
        cout << "                       ..:+.....:----=+---      .---.            " << endl;
        cout << "                       ..-+-*.:.:--=*+*=-:      -----            " << endl;
        cout << "                        .:--+:-.:-+=*=+--:      :--:             " << endl;
        cout << "                        .....:=.:-+------      :-:               " << endl;
        cout << "                      :--=-:....:-----==--.   :--                " << endl;
        cout << "                 :   :-=---==-:.:-====--=--. :-:.                " << endl;
        cout << "               :::*%%----===---===---===---=%%#:::               " << endl;
        cout << "         .-----=-:+#*-------=========-----=+#%*:-=-----.         " << endl;
        cout << "       :---------::---*##*-------------*%%#=++-:---------:       " << endl;
        cout << "     .-----------::---#%%%%%%%##*#%%%%@@%%#+==-:-----------.     " << endl;
        cout << "     ----------=-:::-----+*%%%%%%%%%%%#*+====-::-=----------.    " << endl;
        cout << "    -----------==-:-*#*------=#%%%#++====+#%#-:-==-----------    " << endl;
        cout << "   .----------====:::-----------=+==========-::-===----------:   " << endl;
        cout << "   :---------=====-::-----------============::-=====----------   " << endl;
        cout << "   --------=======-::---::::::::===========-::-========------=   " << endl;
        cout << "   ---------------:::--:::::::::============:::---------------.  " << endl;
        cout << "  -----------------=-:::::::::::==============-----------------  " << endl;
        cout << "                ----::::::::::::=================                " << endl;
        cout << "                 :---:::::::::::================                 " << endl;
        cout << "                  :----:::::::::=============+:                  " << endl;
        cout << "                    :----:::::::============-                    " << endl;
        cout << "                      -----:::::===========                      " << endl;
        cout << "                        :-----::=========.                       " << endl;
        cout << "                          .-----==++==:                          " << endl;
        cout << "                              :-==-                              " << endl;
        cout << "                                                                 " << endl;
        
        
        cout << "=== THE THRONE ROOM ===\n";
        this_thread::sleep_for(chrono::seconds(2));
        cout << "The enormous doors slowly open before you.\n";
        this_thread::sleep_for(chrono::seconds(2));
        cout << "A figure wearing blackened armor sits upon a throne.\n";
        this_thread::sleep_for(chrono::seconds(2));
        cout << "The Crown glows with an unnatural red light as the room turns red.\n";
        this_thread::sleep_for(chrono::seconds(3));
        cout << "The Fallen King rises, throws his cape and draws his sword.\n\n";
        this_thread::sleep_for(chrono::seconds(2));
    }
    
    //if not a boss this happens
    else{
        cout << "You are faced against a "
             << enemy->getType() << "." << endl;
    }



    enemy->printStats();

    cout << endl << endl;

    bool escaped = false;

    // Fight starts keeps going until user or enemy dies.
    while(enemy->isAlive() && player.getHealth() > 0 && !escaped){
        cout << "\nChoose your action: \n1. Attack 2. Escape\n\n";

        cin >> action;

        switch(action){
            
            //attack option
            case 1:
                enemy->takeDamage(player.getAttack());
                enemy->printStats();

                cout << "\nYou attacked the "
                     << enemy->getType() << "!\n";
                     
                //before enemy attacks it check if its even alive
                if(enemy->isAlive())
                {
                    enemy->attackPlayer(player);

                    cout << "The enemy attacked you!\n"
                         << "Your health: "
                         << player.getHealth() << endl;
                }

                break;
            
            //escape option
            case 2:
                if(room == 19){
                    cout << "You try to flee, but the king throws a pillar at the door and blocks your escape.\n\nyou cannot escape.";
                    enemy->attackPlayer(player);

                    cout << "The king raises his sword.\n"
                         << "Your health: "
                         << player.getHealth() << endl;
                }
                else{
                    Chance = rand() % 10;
                    
                    if(Chance >= 7){
                        cout << "you run as fast as you can and escape.\n\n";
                        escaped = true;
                        break;
                }
                    else{
                        cout << "You fail to escape and trip.\n\n";

                        enemy->attackPlayer(player);

                        cout << "The enemy attacked you!\n"
                         << "Your health: "
                         << player.getHealth() << endl;
                    }
                }

                break;

            default:
                cout << "That isnt an action.\n";
                break;
        }
    }
    
    //checks if the user killed the boss and is still alive so that the last part of the game starts
    if(enemy->getType() == "--Fallen King--" && !enemy->isAlive() && player.getHealth() > 0){
        bossDefeated = true;
    }
    
    // Checks for death
    if(player.getHealth() <= 0)
    {
        death = true;
        cout << "\nYou have died! Game Over.\n\n";
    }

    // Deletes dynamically allocated enemy
    delete enemy;
    enemiesRoom0.pop_back();
}


//small function to check if a room is safe
bool isSafeRoom(int currentRoom){
    switch(currentRoom){
        case 0:
        case 5:
        case 9:
        case 11:
        case 18:
            return true;
        
        default:
            return false;
    }
}

//we needed to add agame within a game so i added this easy small lock game before boss room.
bool lockGame(){
    int password = rand() % 5 + 1;
    int attempts = 3;
    int guess;
    
    cout << "The lock whirs and enchanted chains surround it.\n";
    cout << "It seems like you\'re going to need to guess the lock password. (1 to 5)\n\n";
    
        while(attempts != 0){
            cin >> guess;
            
            if(guess == password){
                cout << "The locks chains wither away. It seems like you\'re in the clear.\n\n";
                return true;
            }
            else{
                cout << "The chains on the lock get tighter. It seems like you are wrong.\n\nYou have " << attempts - 1 << " attempts left\n\n";
                attempts--;
            }
        }
     return false;
}

//this is the game that happens when the boss is defeated. main goal is to go back to room 0 and then you win the game
void collapse(int currentRoom, int prevRoom, int& movesLeft, bool& death){
    if(currentRoom != prevRoom){
        movesLeft--;
        
        if(currentRoom == 0){
            cout << "You run as fast as you can.\n";
            this_thread::sleep_for(chrono::seconds(2));
            cout << "The distant crumbles of a kingdom are heard.\n";
            this_thread::sleep_for(chrono::seconds(2));
            cout << "You think back to what the king said and wonder if what you did was right.\n";
            this_thread::sleep_for(chrono::seconds(2));
            cout << "You shake your head and leave the area. \n\n THE END THANKS FOR PLAYING!!!!!";
            death = true;
        }
        else if(movesLeft <= 0){
            cout << "As you try your best to escape, you look up and see the kingdom falling towards you.\n";
            this_thread::sleep_for(chrono::seconds(2));
            cout << "That is the last thing you see before you perish, perhaps for good. Who knows...\n\nTHE END THANKS FOR PLAYING!!!!";
            death = true;
        }
        else{
            cout << movesLeft << " moves remain.\n\n";  
        }
        
        
        
    }
}















