#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include <iostream>
#include <cstdio>
#include <fstream>  //reads and writes from file
using namespace std;

//checks if game is saved or not
bool saveGame(int playerFloor,int playerRoom,int energy,int time,int score,
      char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount,bool objectives[NUM_OBJECTIVES],//inventory:characters
	  int emergencyTripsLeft,char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
	  int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){ 
//if game is saved,put all info inside this file
if(saveGameStateToFile("out/savegame.txt",playerFloor,playerRoom,energy,time,
   score,inventory,inventoryCount,objectives,emergencyTripsLeft,roomEntities,
     entityCounts)){
       return true;}//tell that u suceeded
if(saveGameStateToFile("../out/savegame.txt",playerFloor,playerRoom,energy,time,
  score,inventory, inventoryCount, objectives, emergencyTripsLeft,roomEntities,
   entityCounts)){//in case it doesnt save in out folder
      return true;}
    return false;}

//its for finishing and giving report,outcome:0=victory,1=defeat,2=quit,3=input ended
void finishReport(int outcome,int score,int energy, int time,
const bool objectives[NUM_OBJECTIVES],int validActions,int rejectedActions){
	 //checklist of objectives^^^^    //how many valid actions and rejected
    //
    const char* path="out/game_summary.txt";
    ofstream test("out/game_summary.txt", ios::app);
//output file stream  test=name   out/game_summary.txt=file  ios::app=for appending);                                //for appending
    if (!test.is_open()){   //in case the first file doesnt open
        path = "../out/game_summary.txt";}
    test.close();//close it

writeGameSummaryReport(path, score, energy, time, objectives, outcome == 0);

ofstream file(path, ios::app);
if (file.is_open()){
  file << "\nSession audit:\n";   //adding notes
  if (outcome == 0)     //outcome:0=victory,1=defeat,2=quit,3=input ended
  file << "Result: VICTORY\n";
  else if (outcome == 1)
  file << "Result: DEFEAT\n";
  else if (outcome == 2)
  file << "Result: GAME PAUSED (player quit)\n";
  else
  file << "Result: INPUT ENDED\n";
  file << "Valid actions: " << validActions << "\n";
  file << "Rejected actions: " << rejectedActions << "\n";
  file << "Total actions tried: " << (validActions + rejectedActions) << "\n";
  file.close();}}

// Main game loop
void runSimulation(int& playerFloor, int& playerRoom,int& energy, int& time,
      int& score,char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
      bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
      char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
      char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
      int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
    char command[MAX_NAME_LEN];  //holds whatever the player types
    bool running = true;  //as long as its true,game keeps asking for commands
    int validActions = 0;
    int rejectedActions = 0;
    int outcome = 2;    //2 means quit                   // 0 won, 1 lost, 2 quit, 3 input ended
    renderDashboard(playerFloor, playerRoom, energy, time, score,
                    inventory, inventoryCount, emergencyTripsLeft);
    cout << "Type 'help' to see the commands.\n";
    while (running){
     cout<<"\n> ";
     cin.width(MAX_NAME_LEN);        //dont read more than the array can hold
     cin >> command;
     if (cin.fail()){
       cout << "\nNo more input. Ending the game.\n";
       outcome = 3;
       break;}

     bool actionTried = false;          // a real game action was attempted
     bool actionOk = false;             //it succeeded
     bool showDashboard = false;

    if (stringEquals(command, "help")){
     cout<<"Commands:\n";
     cout<<"move F2-R1      go to a room (door, window, stairs or lift)\n";
     cout<<"inspect         search the room\n";
     cout<<"collect <item>  pick up an item, e.g. collect <\n";
     cout<<"use <item>      use an item, e.g. use %\n";
     cout<<"unlock <code>   open the cabinet in F5-R1\n";
     cout<<"save            save the game\n";
     cout<<"status          show the dashboard\n";
     cout<<"map             show the building\n";
     cout<<"objectives      show the checklist\n";
     cout<<"quit            save and leave the game\n";}
    else if(stringEquals(command,"status")){
     showDashboard=true;}
    else if(stringEquals(command,"map")){
     renderAsciiBuilding(playerFloor,playerRoom);}
    else if(stringEquals(command,"objectives")){
     renderObjectivesChecklist(objectives);}
    else if(stringEquals(command,"save")){
      if(saveGame(playerFloor,playerRoom,energy,time,score,inventory,
	  inventoryCount,objectives,emergencyTripsLeft,roomEntities, entityCounts)){
        cout<<"Game saved.\n";}
      else{
        cout<<"Could not save the game.\n";}}
    else if(stringEquals(command,"inspect")){
      actionTried=true;
      actionOk=handleInspectCommand(playerFloor, playerRoom, energy, time,roomEntities,
                entityCounts[playerFloor-1][playerRoom-1],objectives, score);}
    else if (stringEquals(command, "move")){
       char roomText[MAX_NAME_LEN];
       cin.width(MAX_NAME_LEN);
       cin>>roomText;
       actionTried= true;
       int targetFloor = 0;
       int targetRoom = 0;
       if(!parseRoomCode(roomText, targetFloor, targetRoom)){
        cout << "Invalid room code. Use the format F2-R1.\n";}
       else{
        actionOk=handleMoveCommand(targetFloor,targetRoom,playerFloor,
		           playerRoom,energy,time,horizontalConn,inventory, inventoryCount,
                   emergencyTripsLeft,objectives[OBJ_LIFT2_ACTIVE]);}}
    else if (stringEquals(command, "collect")){
        char itemSymbol=' ';
          cin>>itemSymbol;

    actionTried=true;
    actionOk=handleCollectCommand(itemSymbol,playerFloor,playerRoom,energy,
	       time,score,roomEntities,entityCounts[playerFloor - 1][playerRoom - 1],
                inventory, inventoryCount, objectives);
           if (actionOk && itemSymbol == ENT_EMERGENCY_CARD){
                emergencyTripsLeft = 3;
                cout << "The card gives you 3 emergency trips on Lift 2.\n";}}
    else if (stringEquals(command, "use")){
            char itemSymbol = ' ';
            cin >> itemSymbol;

            actionTried = true;
            actionOk = handleUseCommand(itemSymbol, playerFloor, playerRoom,
                                        energy, time, score,
                                        inventory, inventoryCount, objectives);}
    else if (stringEquals(command, "unlock")){
            char code[MAX_NAME_LEN];
            cin.width(MAX_NAME_LEN);
            cin >> code;

            actionTried = true;
            actionOk = handleUnlockCabinetCommand(code, playerFloor, playerRoom,
                                                  objectives, score, roomEntities,
                                                  entityCounts[playerFloor - 1][playerRoom - 1]);
        if (actionOk){
                applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
                addItem(inventory, inventoryCount, ENT_CABINET_TRAIN_KEY);}}   // Train Key goes into the inventory
                
        else if (stringEquals(command, "quit")){
            if (saveGame(playerFloor, playerRoom, energy, time, score,
                         inventory, inventoryCount, objectives, emergencyTripsLeft,
                         roomEntities, entityCounts)){
                cout << "Game saved. You left the game.\n";}
            else{
                cout << "Could not save the game. You left the game.\n";}
            running = false;}
        else{
            cout << "Unknown command. Type 'help'.\n";}

        // Session audit counters
        if (actionTried){
            char entry[MAX_LINE_LEN];
            snprintf(entry, sizeof(entry),
            "%s %s | F%d-R%d | E=%d T=%d Score=%d",
            command, actionOk ? "OK" : "REJECTED",
            playerFloor, playerRoom, energy, time, score);
            recordAuditEntry(entry);
            if (actionOk)
                validActions++;
            else
                rejectedActions++;}
        if (showDashboard || actionOk){
            renderDashboard(playerFloor, playerRoom, energy, time, score,
                            inventory, inventoryCount, emergencyTripsLeft);}

        if (checkEndConditions(energy, time, objectives)){
            running = false;}}

    // Final result
    if (objectives[OBJ_MISSION_WON]){
        outcome = 0;
        cout << "\n*** MISSION COMPLETE! The train leaves with everyone aboard. ***\n";}
    else if (energy <= 0 || time <= 0){
        outcome = 1;
        objectives[OBJ_MISSION_FAILED] = true;
        cout << "\n*** MISSION FAILED: you ran out of "
             << (energy <= 0 ? "Energy" : "Time") << ". ***\n";}
    cout << "Final score: " << score << "\n";

    if (outcome == 2 || outcome == 3)
    return;

    finishReport(outcome, score, energy, time, objectives, validActions, rejectedActions);
    cout << "Summary written to out/game_summary.txt\n";}

// MOVE: same floor (door/window/locked door/wall) or other floor (stairs/lifts)
bool handleMoveCommand(int targetFloor, int targetRoom,
                       int& currentFloor, int& currentRoom,
                       int& energy, int& time,
                       const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1],
                       const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                       int& emergencyTripsLeft, bool lift2Operational){
    if (targetFloor < 1 || targetFloor > NUM_FLOORS ||
        targetRoom < 1 || targetRoom > ROOMS_PER_FLOOR){
        cout << "That room does not exist.\n";
        return false;}
    if (targetFloor == currentFloor && targetRoom == currentRoom){
        cout << "You are already in that room.\n";
        return false;}

    // Default cost: ordinary move (door or stairs)
    int deltaEnergy = COST_MOVE_ORDINARY_ENERGY;
    int deltaTime = COST_MOVE_ORDINARY_TIME;

    if (targetFloor == currentFloor){
        char connType = CONN_NONE;
        if (!isDirectlyConnected(currentFloor-1, currentRoom-1, targetFloor-1, targetRoom-1,
                                 horizontalConn, connType)){
            cout << "There is no direct way to that room.\n";
            return false;}
        if (!canTraverse(targetFloor, targetRoom, connType, inventory, inventoryCount,
                         emergencyTripsLeft, lift2Operational)){
            if (connType == CONN_LOCKED_DOOR){
                cout << "The door is locked. You need the Master Key.\n";}
            else{
                cout << "A solid wall blocks the way.\n";}
            return false;}
        if (connType == CONN_WINDOW){
            deltaEnergy = COST_MOVE_WINDOW_ENERGY;
            deltaTime = COST_MOVE_WINDOW_TIME;
            cout << "You climb through the window.\n";}}
    else{
        bool stairs = false;
        bool lift1 = false;
        bool lift2 = false;

        // Staircases: F1-R1 <-> F2-R1, F2-R1 <-> F3-R1, F4-R1 <-> F5-R1
        if (currentRoom == 1 && targetRoom == 1){
            if ((currentFloor == 1 && targetFloor == 2) || (currentFloor == 2 && targetFloor == 1))
                stairs = true;
            if ((currentFloor == 2 && targetFloor == 3) || (currentFloor == 3 && targetFloor == 2))
                stairs = true;
            if ((currentFloor == 4 && targetFloor == 5) || (currentFloor == 5 && targetFloor == 4))
                stairs = true;}

        // Lift 1: switches.cpp checks the floors, here we check rooms 2 or 3
        if (canUseLift1(currentFloor, targetFloor)){
            if ((currentRoom == 2 || currentRoom == 3) && (targetRoom == 2 || targetRoom == 3))
                lift1 = true;}

        // Lift 2 stops are room 4 on floors 2, 4 and 5 (permission is checked below)
        bool fromLift2 = (currentRoom == 4) && (currentFloor == 2 || currentFloor == 4 || currentFloor == 5);
        bool toLift2 = (targetRoom == 4) && (targetFloor == 2 || targetFloor == 4 || targetFloor == 5);
        if (fromLift2 && toLift2)
            lift2 = true;

        if (stairs){
            cout << "You take the stairs.\n";}
        else if (lift1){
            deltaEnergy = COST_MOVE_LIFT_ENERGY;
            deltaTime = COST_MOVE_LIFT_TIME;
            cout << "You ride Lift 1.\n";}
        else if (lift2){
            if (!canUseLift2(currentFloor, targetFloor, lift2Operational, emergencyTripsLeft)){
                cout << "Lift 2 is out of order. Install the Fuse and get the Lift Pass.\n";
                return false;}
            if (lift2Operational){
                cout << "You ride Lift 2.\n";}
            else{
                emergencyTripsLeft = emergencyTripsLeft - 1;
                cout << "Emergency trip used. Trips left: " << emergencyTripsLeft << "\n";}
            deltaEnergy = COST_MOVE_LIFT_ENERGY;
            deltaTime = COST_MOVE_LIFT_TIME;}
        else{
            cout << "No stairs or lift connect those rooms.\n";
            return false;}}

    // Valid move: pay the cost, then move
    applyResourceDelta(energy, time, deltaEnergy, deltaTime);
    currentFloor = targetFloor;
    currentRoom = targetRoom;
    cout << "You are now in F" << currentFloor << "-R" << currentRoom << ".\n";
    return true;}

// INSPECT: show the room and discover clue digits
bool handleInspectCommand(int currentFloor, int currentRoom,
                          int& energy, int& time,
                          const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int entityCount,
                          bool objectives[NUM_OBJECTIVES], int& score){
    if (currentFloor < 1 || currentFloor > NUM_FLOORS ||
        currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR){
        return false;}

    applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);
    renderRoomDetails(currentFloor, currentRoom, roomEntities, entityCount);

    for (int i = 0; i < entityCount && i < MAX_ENTITIES_PER_ROOM; i++){
        char sym = roomEntities[currentFloor - 1][currentRoom - 1][i];

        if (sym == ENT_CLUE_4 && !objectives[OBJ_CLUE_4]){
            objectives[OBJ_CLUE_4] = true;
            applyScoreDelta(score, SCORE_CLUE_FOUND);
            cout << "You found clue digit 4!\n";}
        else if (sym == ENT_CLUE_2 && !objectives[OBJ_CLUE_2]){
            objectives[OBJ_CLUE_2] = true;
            applyScoreDelta(score, SCORE_CLUE_FOUND);
            cout << "You found clue digit 2!\n";}
        else if (sym == ENT_CLUE_7 && !objectives[OBJ_CLUE_7]){
            objectives[OBJ_CLUE_7] = true;
            applyScoreDelta(score, SCORE_CLUE_FOUND);
            cout << "You found clue digit 7!\n";}}
    return true;}

// COLLECT: pick up an item from the current room
bool handleCollectCommand(char itemSymbol, int currentFloor, int currentRoom,
                          int& energy, int& time, int& score,
                          char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                          int& entityCount,
                          char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                          bool objectives[NUM_OBJECTIVES]){
    if (currentFloor < 1 || currentFloor > NUM_FLOORS ||
        currentRoom < 1 || currentRoom > ROOMS_PER_FLOOR){
        return false;}

    // Find the item in this room
    int position = -1;
    for (int i = 0; i < entityCount && i < MAX_ENTITIES_PER_ROOM; i++){
        if (roomEntities[currentFloor - 1][currentRoom - 1][i] == itemSymbol){
            position = i;
            break;}}
    if (position == -1){
        cout << "That item is not in this room.\n";
        return false;}

    // Items that go into the inventory, and items that are used at once
    bool goesToInventory = (itemSymbol == ENT_MASTER_KEY || itemSymbol == ENT_FUSE ||
                            itemSymbol == ENT_LIFT_PASS || itemSymbol == ENT_MEDICAL_KIT ||
                            itemSymbol == ENT_EMERGENCY_CARD || itemSymbol == ENT_CAT_CARRIER);
    bool usedAtOnce = (itemSymbol == ENT_ENERGY_PACK || itemSymbol == ENT_EMERGENCY_TOOLKIT ||
                       itemSymbol == ENT_OBSERVATION_TOKEN);

    if (!goesToInventory && !usedAtOnce){
        if (itemSymbol == ENT_PASSENGER)
            cout << "You cannot carry the passenger. Treat them with the Medical Kit (use %).\n";
        else if (itemSymbol == ENT_CAT)
            cout << "You cannot pick up the cat. Use the Cat Carrier (use @).\n";
        else if (itemSymbol == ENT_CABINET_TRAIN_KEY)
            cout << "The cabinet is locked. Open it with: unlock <code>\n";
        else if (itemSymbol == ENT_CONTROL_PANEL)
            cout << "The Control Panel is fixed. Install the Fuse here (use *).\n";
        else
            cout << "Clue digits are found by inspecting, not collecting.\n";
        return false;}
    if (goesToInventory && inventoryCount >= MAX_INVENTORY_CAPACITY){
        cout << "Your inventory is full.\n";
        return false;}

    // Valid pickup: pay the pickup cost
    applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);

    if (goesToInventory){
        addItem(inventory, inventoryCount, itemSymbol);

        if (itemSymbol == ENT_MASTER_KEY){
            objectives[OBJ_MASTER_KEY] = true;
            applyScoreDelta(score, SCORE_KEY_COLLECT);}
        else if (itemSymbol == ENT_FUSE){
            objectives[OBJ_FUSE_COLLECTED] = true;}
        else if (itemSymbol == ENT_LIFT_PASS){
            objectives[OBJ_LIFT_PASS] = true;
            applyScoreDelta(score, SCORE_LIFT_PASS);
            if (objectives[OBJ_FUSE_INSTALLED]){
                objectives[OBJ_LIFT2_ACTIVE] = true;
                cout << "Lift 2 is now working!\n";}}
        else if (itemSymbol == ENT_CAT_CARRIER){
            objectives[OBJ_CAT_CARRIER] = true;}
        cout << "You picked up the item.\n";}
    else{
        if (itemSymbol == ENT_ENERGY_PACK){
            applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);
            cout << "You used an Energy Pack: +" << BONUS_ENERGY_PACK << " Energy.\n";}
        else if (itemSymbol == ENT_EMERGENCY_TOOLKIT){
            applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
            cout << "You used the Emergency Toolkit: +" << BONUS_EMERGENCY_TOOLKIT << " Energy.\n";}
        else{
            applyResourceDelta(energy, time, 0, BONUS_OBSERVATION_TOKEN);
            cout << "You used the Observation Token: +" << BONUS_OBSERVATION_TOKEN << " Time.\n";}}

    // Remove the item from the room: shift the later items left
    for (int j = position; j < entityCount - 1; j++){
        roomEntities[currentFloor - 1][currentRoom - 1][j] =
            roomEntities[currentFloor - 1][currentRoom - 1][j + 1];}
    entityCount = entityCount - 1;
    roomEntities[currentFloor - 1][currentRoom - 1][entityCount] = ENT_NONE;

    return true;}
    
//Medical Kit, Cat Carrier, Fuse, Train Key
bool handleUseCommand(char itemSymbol, int currentFloor, int currentRoom,
                      int& energy, int& time, int& score,
                      char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                      bool objectives[NUM_OBJECTIVES]){
    if (itemSymbol == ENT_MEDICAL_KIT){
        if (!hasItem(inventory, inventoryCount, ENT_MEDICAL_KIT)){
            cout << "You do not have a Medical Kit.\n";
            return false;}
        if (currentFloor != 4 || currentRoom != 1){
            cout << "There is nobody to treat here. The passenger is in F4-R1.\n";
            return false;}
        if (objectives[OBJ_PASSENGER_RESCUED]){
            cout << "The passenger is already rescued.\n";
            return false;}
        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
        removeItem(inventory, inventoryCount, ENT_MEDICAL_KIT);
        objectives[OBJ_PASSENGER_RESCUED] = true;
        applyScoreDelta(score, SCORE_RESCUE_PASSENGER);
        cout << "You treated the passenger. Passenger rescued!\n";
        return true;}

    if (itemSymbol == ENT_CAT_CARRIER){
        if (!hasItem(inventory, inventoryCount, ENT_CAT_CARRIER)){
            cout << "You do not have the Cat Carrier.\n";
            return false;}
        if (currentFloor != 3 || currentRoom != 3){
            cout << "The cat is in F3-R3.\n";
            return false;}
        if (objectives[OBJ_CAT_SECURED]){
            cout << "The cat is already secured.\n";
            return false;}
        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
        removeItem(inventory, inventoryCount, ENT_CAT_CARRIER);
        objectives[OBJ_CAT_SECURED] = true;
        applyScoreDelta(score, SCORE_SECURE_CAT);
        cout << "You put the cat in the carrier. Cat secured!\n";
        return true;}

    if (itemSymbol == ENT_FUSE){
        if (!hasItem(inventory, inventoryCount, ENT_FUSE)){
            cout << "You do not have the Fuse.\n";
            return false;}
        if (currentFloor != 3 || currentRoom != 4){
            cout << "The Control Panel is in F3-R4.\n";
            return false;}
        if (!installFuseControlPanel(inventory, inventoryCount, objectives, score)){
            cout << "The Fuse could not be installed.\n";
            return false;}
        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
        cout << "You installed the Fuse in the Control Panel.\n";
        if (objectives[OBJ_LIFT_PASS]){
            objectives[OBJ_LIFT2_ACTIVE] = true;
            cout << "Lift 2 is now working!\n";}
        else{
            cout << "You still need the Lift Pass for Lift 2.\n";}
        return true;}

    if (itemSymbol == ENT_CABINET_TRAIN_KEY){
        if (!objectives[OBJ_TRAIN_KEY]){
            cout << "You do not have the Train Key. Unlock the cabinet in F5-R1 first.\n";
            return false;}
        if (currentFloor != 5 || currentRoom != 2){
            cout << "Use the Train Key at the Train Boarding Platform (F5-R2).\n";
            return false;}
        if (!objectives[OBJ_PASSENGER_RESCUED] || !objectives[OBJ_CAT_SECURED]){
            cout << "Rescue the passenger and secure the cat first.\n";
            return false;}
        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
        objectives[OBJ_TRAIN_PREPARED] = true;
        applyScoreDelta(score, SCORE_PREPARE_TRAIN);
        objectives[OBJ_MISSION_WON] = true;
        applyScoreDelta(score, SCORE_MISSION_VICTORY);
        cout << "The train is prepared and everyone is aboard!\n";
        return true;}

    if (itemSymbol == ENT_MASTER_KEY){
        cout << "The Master Key opens the locked door by itself when you move through it.\n";
        return false;}

    cout << "You cannot use that item here.\n";
    return false;}

// UNLOCK: open the cabinet in F5-R1 with code 427
// The cabinet is removed from the room once it opens.
bool handleUnlockCabinetCommand(const char* code, int currentFloor, int currentRoom,
                                bool objectives[NUM_OBJECTIVES], int& score,
                                char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                                int& entityCount){
    if (currentFloor != 5 || currentRoom != 1){
        cout << "The cabinet is in F5-R1.\n";
        return false;}
    if (objectives[OBJ_CABINET_UNLOCKED]){
        cout << "The cabinet is already open.\n";
        return false;}

    // Find the cabinet in this room
    int position = -1;
    for (int i = 0; i < entityCount && i < MAX_ENTITIES_PER_ROOM; i++){
        if (roomEntities[currentFloor - 1][currentRoom - 1][i] == ENT_CABINET_TRAIN_KEY){
            position = i;
            break;}}
    if (position == -1){
        cout << "There is no cabinet here.\n";
        return false;}

    if (!objectives[OBJ_CLUE_4] || !objectives[OBJ_CLUE_2] || !objectives[OBJ_CLUE_7]){
        cout << "You have not found all three clue digits yet.\n";
        return false;}
    if (!verifyCabinetCode(code, objectives)){
        cout << "Wrong code. The cabinet stays locked.\n";
        return false;}

    // Success: update objectives and score
    objectives[OBJ_CABINET_UNLOCKED] = true;
    applyScoreDelta(score, SCORE_CABINET_UNLOCK);
    objectives[OBJ_TRAIN_KEY] = true;
    applyScoreDelta(score, SCORE_TRAIN_KEY);

    // Remove the cabinet from the room: shift the later items left
    for (int j = position; j < entityCount - 1; j++){
        roomEntities[currentFloor - 1][currentRoom - 1][j] =
            roomEntities[currentFloor - 1][currentRoom - 1][j + 1];}
    entityCount=entityCount-1;
    roomEntities[currentFloor-1][currentRoom-1][entityCount]=ENT_NONE;

    cout<<"Click! The cabinet opens and you take the Train Key.\n";
    return true;}

// END CHECK: victory, or Energy/Time at 0
bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]){
    if (objectives[OBJ_MISSION_WON]){
        return true;}
    if (energy <= 0 || time <= 0){
        return true;}
    return false;}//if doesnt satisfy