#include "simulator.h"   //for runSimulation
#include "level.h"       //for loadBuildingMap,loadInitialState,validateStartingRoom
#include "logger.h"      //for loadGameStateFromFile
#include "viewer_iface.h"     
#include <iostream>
using namespace std;
int main(){
 int playerFloor=1;    //playerfloor and room for player's location
 int playerRoom=1;
 int energy=INITIAL_ENERGY;  //initial values
 int time=INITIAL_TIME;
 int score=INITIAL_SCORE;
 char inventory[MAX_INVENTORY_CAPACITY]={};    //player's backpack 
 int inventoryCount=0;   //how many items?
 int emergencyTripsLeft=0;
 bool objectives[NUM_OBJECTIVES]={false};    //to do list but each one is false rn
 // Building Connectivity & Entity Parallel Matrices
 char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1]={};   //walls,doors etc
 char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM]={};  //stores items in each room
 int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR]={0};  //counter for items

 const char* mapFile="data/building.txt";  //pointer,not modifiable
 const char* initStateFile="data/initial-state.txt";  //same 

 if(!loadBuildingMap(mapFile,horizontalConn,roomEntities,entityCounts)){  //loads building map
  cerr<<"Error:Could not load"<<mapFile<<"\n";
  return 1;}

 if(!loadInitialState(initStateFile,playerFloor,playerRoom,energy,time,score,
inventory, inventoryCount, objectives, emergencyTripsLeft)) {//fill starting values
   cerr<<"Error:Could not load"<<initStateFile<<"\n";
   return 1;}

    // Ask whether to resume a saved game
  char choice='n';
  bool resumed=false;      //it u want to load a saved game
  cout<<"Resume saved game from ./out/savegame.txt?(y/n): ";
  if (!(cin>>choice)){  //if fail to read
   choice='n';}

  if(choice=='y' || choice=='Y'){
  	         //open file and save it in these variables
    resumed=loadGameStateFromFile("out/savegame.txt",playerFloor, playerRoom, energy, time, score,
inventory, inventoryCount, objectives,emergencyTripsLeft, roomEntities, entityCounts);
  if(!resumed){
   cout<<"No valid save found. Starting a new game.\n";
   loadBuildingMap(mapFile,horizontalConn,roomEntities,entityCounts);//might be overwritten by loadgamestart..
   loadInitialState(initStateFile,playerFloor,playerRoom,energy,time,score,
   inventory,inventoryCount,objectives,emergencyTripsLeft);}}
    // Choose the starting room
 if(!resumed){//in case game doesnt resume from save
  int f,r;
  while(true){
  cout<<"Enter starting floor (1-5) and room (1-4): ";
  if(!(cin>>f>>r)){
  cout<<"\nInvalid input. Please enter numbers only.\n";
  return 1;}   // stop the program instead of asking again
  
  if(validateStartingRoom(f,r,horizontalConn)){//if correct input
  playerFloor=f;
  playerRoom=r;
  break;}
  cout<<"Invalid starting room. Try again.\n";}}

cout<<"\nTHE LAST TRAIN - SIMULATION INITIALIZED\n";

 runSimulation(playerFloor,playerRoom,energy,time,score,inventory,inventoryCount, objectives, emergencyTripsLeft,
                  horizontalConn,roomEntities,entityCounts);//runs game
    return 0;}
