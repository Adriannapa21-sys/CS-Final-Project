using namespace std;
#include <iostream>

#include <thread>
#include <vector>
#include <chrono>

#include "rooms.h"

//this file needs to know this exists so that it can be called on room 18.
bool lockGame();


/*
what we are doing here is when this is called, we
passby reference currentRoom so this can change it
and the user's action so we can change rooms when called.
*/
void changeRoom(int action, int& currentRoom, int& prevRoom){
    
    
    
    /*
    uses a switch statement in order to
    find where are are on the map
    and change it
    */
    switch(currentRoom){
        
        case 0:
            cout << "=== The Crossroads ===\n";
            cout << "You stand at a crossroads surrounded by tall grass.\n";
            cout << "A sign points toward a kingdom. It seems broken...\n\n";
            cout << "1. Travel north into the forest\n";
            cout << "2. Follow the eastern road\n";
            cout << "3. Take the western path\n\n";



            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 4;
            }
            
            else if(action == 2){
                prevRoom = currentRoom;
                currentRoom = 2;
            }
            
            else if(action == 3){
                prevRoom = currentRoom;
                currentRoom = 1;
            }
            
            break;
            
        case 1:
        //description are on top. I used multiple couts to make it look neater
            cout << "=== The old path ===\n";
            cout << "An old road lies between vines.\n";
            cout << "Broken weapons and foot prints seem to tell people are near.\n\n";
            cout << "1. Go to the crossroads.\n";
            cout << "2. Continue south toward the camp.\n\n";

            
            cin >> action;
            if(action == 1){
                cout << "You entered the entrance room. \n \n";
                prevRoom = currentRoom;
                currentRoom = 0;
            }
            
            else if(action == 2){
                prevRoom = currentRoom;
                currentRoom = 10;
            }

            break;
        
        case 2:
            cout << "=== The Merchant's Road ===\n";
            cout << "Abandoned wagons line this once-busy trading route.\n";
            cout << "Scattered supplies suggest the merchants fled in a hurry.\n\n";
            cout << "1. Explore the eastern shrine.\n";
            cout << "2. Travel south toward the castle.\n";
            cout << "3. Go to the crossroads.\n\n";

                
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 9;
            }
            
            else if(action == 2){
                prevRoom = currentRoom;
                currentRoom = 12;
            }
            
            else if(action == 3){
                cout << "Going into entrance.\n\n";
                prevRoom = currentRoom;
                currentRoom = 0;
            }
            
            break;
        
        case 3:
            cout << "=== The Collapsed Bridge ===\n";
            cout << "You approach an ancient bridge. \n";
            cout << "The wooden planks creak beneath your feet.\n\n";
            cout << "1. Travel east toward the castle.\n";
            cout << "2. Travel west toward the camp.\n\n";

            
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 12;
            }
            
            else if(action == 2){
                prevRoom = currentRoom;
                currentRoom = 10;
            }
            
            break;
            
        case 4:
            cout << "=== The Whispering Forest ===\n";
            cout << "Towering trees block out the sunlight.\n";
            cout << "Strange whispers echo through the branches.\n\n";
            cout << "1. Follow the northern trail.\n";
            cout << "2. Explore the eastern ruins.\n";
            cout << "3. go south to the crossroads.\n";
            cout << "4. Enter the western cave.\n\n";

            
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 5;
            }
            
            else if(action == 2){
                prevRoom = currentRoom;
                currentRoom = 7;
            }
            
            else if(action == 3){
                cout << "Going into the entrance.\n\n";
                prevRoom = currentRoom;
                currentRoom = 0;
            }
            
            else if(action == 4){
                prevRoom = currentRoom;
                currentRoom = 6;
            }

            break;
        
        case 5:
            cout << "=== The Hut ===\n";
            cout << "A small wooden hut stands hidden among the trees.\n";
            cout << "An old lantern flickers beside its entrance.\n\n";
            cout << "1. Head towards the forest.\n\n";
        
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 4;
            }
            
            break;
        
        case 6:
            cout << "=== The Cave ===\n";
            cout << "You enter a dark cave covered in claw marks.\n";
            cout << "Animal bones litter the ground.\n\n";
            cout << "1. Head towards the forest.\n\n";
        
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 4;
            }
            
            break;
            
        case 7:
            cout << "=== The Ancient Ruins ===\n";
            cout << "Crumbling stone pillars rise from the forest floor.\n";
            cout << "Strange symbols cover the ancient walls.\n\n";
            cout << "1. Explore the northern passage.\n";
            cout << "2. Head west towards the forest.\n\n";
        
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 8;
            }
            
            else if(action == 2){
                prevRoom = currentRoom;
                currentRoom = 4;
            }
            break;
        
        case 8:
            cout << "=== The Forgotten Armory ===\n";
            cout << "Rusted weapons and armor fill this chamber.\n";
            cout << "A royal symbol hangs above the entrance.\n\n";
            cout << "1. Go to the ancient ruins.\n\n";
        
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 7;
            }
            
            break;
        
        case 9:
            cout << "=== The Forgotten Shrine ===\n";
            cout << "An ancient statue of a knight watches over this shrine.\n";
            cout << "For a moment, the kingdom feels peaceful.\n\n";
            cout << "1. Go to the merchant's road.\n\n";
        
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 2;
            }
            
            break;
            
        case 10:
            cout << "=== The Bandit Camp ===\n";
            cout << "Several abandoned tents surround a dying campfire.\n";
            cout << "Stolen supplies and empty bottles cover the ground.\n\n";
            cout << "1. Travel north along the overgrown path.\n";
            cout << "2. Travel east toward the bridge.\n";
            cout << "3. Explore the southern storage area.\n\n";

        
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 1;
            }
            
            else if(action == 2){
                prevRoom = currentRoom;
                currentRoom = 3;
            }
            
            else if(action == 3){
                prevRoom = currentRoom;
                currentRoom = 11;
            }
            
            break;
        
        case 11:
            cout << "=== The Hidden Supply Zone ===\n";
            cout << "Old wooden crates are stacked against the walls.\n";
            cout << "This hidden chamber once supplied the royal army.\n\n";
            cout << "1. Return to the bandit camp.\n\n";
        
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 10;
            }
            
            break;
        
        case 12:
            cout << "=== The Castle Approach ===\n";
            cout << "The enormous walls of Valdoria Castle rise before you.\n";
            cout << "Broken weapons cover the abandoned road.\n\n";
            cout << "1. Travel north to the merchant's road.\n";
            cout << "2. Travel south toward the castle gates.\n";
            cout << "3. Travel west toward the bridge.\n\n";
        
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 2;
            }
            
            else if(action == 2){
                prevRoom = currentRoom;
                currentRoom = 13;
            }
            
            else if(action == 3){
                prevRoom = currentRoom;
                currentRoom = 3;
            }
            break;
            
        case 13:
            cout << "=== The Castle Courtyard ===\n";
            cout << "You enter the abandoned courtyard of the castle.\n";
            cout << "Shields and armor cover the ground.\n\n";
            cout << "1. Walk to the castle approach.\n";
            cout << "2. Enter the grand hall.\n";
            cout << "3. Explore the royal barracks.\n\n";
                
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 12;
            }
            
            else if(action == 2){
                prevRoom = currentRoom;
                currentRoom = 15;
            }
            
            else if(action == 3){
                prevRoom = currentRoom;
                currentRoom = 14;
            }
            break;
        
        case 14:
            cout << "=== The Royal Barracks ===\n";
            cout << "Rows of empty beds fill the abandoned barracks.\n";
            cout << "Old weapons remain hanging on the walls.\n\n";
            cout << "1. Return to the courtyard.\n\n";
        
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 13;
            }
            break;
        
        case 15:
            cout << "=== The Grand Hall ===\n";
            cout << "Massive stone pillars support the towering ceiling.\n";
            cout << "Torn royal banners hang above the empty chamber.\n\n";
            cout << "1. Continue toward the dark corridor.\n";
            cout << "2. Explore the royal treasury.\n";
            cout << "3. walk to the courtyard.\n\n";
        
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 17;
            }
            
            else if(action == 2){
                prevRoom = currentRoom;
                currentRoom = 16;
            }
            
            else if(action == 3){
                prevRoom = currentRoom;
                currentRoom = 13;
            }
            
            break;
            
        case 16:
            cout << "=== The Royal Treasury ===\n";
            cout << "Ancient coins and broken chests cover the floor.\n";
            cout << "Even the kingdom's riches could not save it.\n\n";
            cout << "1. go to the grand hall.\n\n";
        
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 15;
            }
            break;
        
        case 17:
            cout << "=== The Dark Corridor ===\n";
            cout << "Flickering torches illuminate the narrow passage.\n";
            cout << "A powerful darkness seems to grow stronger ahead.\n\n";
            cout << "1. Continue toward the throne.\n";
            cout << "2. Walk to the grand hall.\n\n";
        
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 18;
            }
            
            else if(action == 2){
                prevRoom = currentRoom;
                currentRoom = 15;
            }
            break;
        
        case 18:
            cout << "=== The Throne Chamber ===\n";
            cout << "Two enormous doors stand before you.\n";
            cout << "The symbol of the kingdom's crown is carved into them.\n";
            cout << "You sense a powerful enemy waiting beyond.\n\n";
            cout << "1. Enter the throne room.\n";
            cout << "2. Enter the dark corridor.\n\n";
        
            cin >> action;
            if(action == 1){
                cout << "You attempt to enter the throne room. \n\n";
                if(lockGame()){
                    prevRoom = currentRoom;
                    currentRoom = 19;
                }
                else{
                    cout << "The lock pushes you away. It remains shut.\n\n";
                    
                }

            }
            
            else if(action == 2){
                prevRoom = currentRoom;
                currentRoom = 17;
            }
            
            break;
            
        //boss room once the user defeats the boss
        case 19:
            cout << "The king kneels.\n";
            this_thread::sleep_for(chrono::seconds(1));
            cout << "He looks at you, and back to the throne.\n";
            this_thread::sleep_for(chrono::seconds(1));
            cout << "The king says \"run away...\" and crumbles.\n";
            this_thread::sleep_for(chrono::seconds(1));
            cout << "Before you can react, you hear the whole area rumble.\n\n";
            this_thread::sleep_for(chrono::seconds(1));
            cout << "1. Return to the antechamber.\n";
        
            cin >> action;
            if(action == 1){
                prevRoom = currentRoom;
                currentRoom = 18;
            }
            break;
        
        
    }
}