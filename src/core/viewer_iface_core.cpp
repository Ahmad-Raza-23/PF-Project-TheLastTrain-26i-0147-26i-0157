#include "viewer_iface.h"//renderDashboard,MAX_ENERGY
#include "util.h"//for NUM_FLOORS,ROOMS_PER_FLOOR
#include <iostream>
using namespace std;

//prints the name of an item from its symbol
void printItemName(char sym){  //symbol
 if(sym==ENT_MASTER_KEY)//<
  cout<<"Master Key";
 else if(sym==ENT_ENERGY_PACK)//)
  cout<<"Energy Pack";
 else if(sym==ENT_EMERGENCY_TOOLKIT)//  //
  cout<<"Emergency Toolkit";
 else if(sym==ENT_CLUE_4)//4
  cout<<"Clue Digit 4";
 else if(sym==ENT_CLUE_2)//2
  cout<<"Clue Digit 2";
 else if(sym==ENT_CLUE_7)//7
  cout<<"Clue Digit 7";
 else if(sym==ENT_FUSE)//*
  cout<<"Fuse";
 else if(sym==ENT_CAT)//~
  cout<<"Cat";
 else if(sym==ENT_CONTROL_PANEL)//;
  cout<<"Control Panel";
 else if(sym==ENT_LIFT_PASS)//(
  cout<<"Lift Pass";
 else if(sym==ENT_PASSENGER)//!
  cout<<"Injured Passenger";
 else if(sym==ENT_MEDICAL_KIT)//%
  cout<<"Medical Kit";
 else if(sym==ENT_EMERGENCY_CARD)//$
  cout<<"Emergency Access Card";
 else if(sym==ENT_CABINET_TRAIN_KEY)//^
  cout<<"Cabinet / Train Key";
 else if(sym==ENT_CAT_CARRIER)//@
  cout<<"Cat Carrier";
 else if(sym==ENT_OBSERVATION_TOKEN)//&
  cout<<"Observation Token";
 else
  cout<<"Unknown item";}
     //shows status bar and where player is
void renderDashboard(int playerFloor,int playerRoom,int energy,int time,int score,const char inventory[MAX_INVENTORY_CAPACITY],int inventoryCount,int emergencyTripsLeft){
 cout<<"Location:F"<<playerFloor<<"-R"<<playerRoom<<"\n";
 cout<<"Energy:"<<energy<<"/"<<MAX_ENERGY<<"\n";  //rem energy/total
 cout<<"Time:"<<time<<"/"<<MAX_TIME<<"\n";//same
 cout<<"Score:"<<score<<"\n";
 cout<<"Emergency lift trips left:"<<emergencyTripsLeft<<"\n";
                       //counter           //maximum capacity
 cout<<"Inventory("<<inventoryCount<<"/"<<MAX_INVENTORY_CAPACITY<<"):\n";//rem/total
 if(inventoryCount == 0){
  cout<<"empty\n";}//no items
 for(int i=0;i<inventoryCount&&i<MAX_INVENTORY_CAPACITY;i++){
  cout<<" "<<inventory[i]<<" ";
  printItemName(inventory[i]);
  cout<<"\n";}}
void renderRoomDetails(int floor,int room,const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],int entityCount){
 if(floor<1 || floor>NUM_FLOORS || room<1 || room>ROOMS_PER_FLOOR){ //check boundaries
  cout<<"Invalid room.\n";
  return;}
  cout<<"\nRoom F"<<floor<<"-R"<<room<<"\n";
 if(entityCount<=0){   //number of items
  cout<<"Nothing here.\n";
  return;}                      //limit
 for(int i=0;i<entityCount&&i<MAX_ENTITIES_PER_ROOM;i++){
  char sym=roomEntities[floor-1][room-1][i];   // rooms start at 1, arrays at 0
        //suppose 1;rooment[0][0][0]
  cout<<" "<<sym<<" ";
  printItemName(sym);//pulls name in sym so we can print it
  cout<<"\n";}}
  //map of building
void renderAsciiBuilding(int playerFloor,int playerRoom){
  cout<<"\nBUILDING MAP\n";
  for(int f=NUM_FLOORS;f>=1;f--){          // top floor first i-e 4321
  cout<<"Floor"<<f<<":";
  for(int r=1;r<=ROOMS_PER_FLOOR;r++){   //1234
   if(f==playerFloor && r==playerRoom){
    cout<<"[YOU]";}//print player's location
   else{
    cout<<"[F"<<f<<"-R"<<r<<"]";}}
    cout<<"\n";}}
    //to do list
void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]){
 cout<<"\nOBJECTIVES\n";    //true or false because bool
 cout<<(objectives[OBJ_MASTER_KEY]?"[X]":"[ ]")<<"Master Key collected\n";
 cout<<(objectives[OBJ_CLUE_4]?"[X]":"[ ]")<<"Clue digit 4 found\n";
 cout<<(objectives[OBJ_CLUE_2]?"[X]":"[ ]")<<"Clue digit 2 found\n";
 cout<<(objectives[OBJ_CLUE_7]?"[X]":"[ ]")<<"Clue digit 7 found\n";
 cout<<(objectives[OBJ_CABINET_UNLOCKED]?"[X]":"[ ]")<<"Cabinet unlocked\n";
 cout<<(objectives[OBJ_TRAIN_KEY]?"[X]":"[ ]")<<"Train Key acquired\n";
 cout<<(objectives[OBJ_FUSE_COLLECTED]?"[X]":"[ ]")<<"Fuse collected\n";
 cout<<(objectives[OBJ_FUSE_INSTALLED]?"[X]":"[ ]")<<"Fuse installed\n";
 cout<<(objectives[OBJ_LIFT_PASS]?"[X]":"[ ]")<<"Lift Pass collected\n";
 cout<<(objectives[OBJ_LIFT2_ACTIVE]?"[X]":"[ ]")<<"Lift 2 active\n";
 cout<<(objectives[OBJ_PASSENGER_RESCUED]?"[X]":"[ ]")<<"Passenger rescued\n";
 cout<<(objectives[OBJ_CAT_CARRIER]?"[X]":"[ ]")<<"Cat Carrier collected\n";
 cout<<(objectives[OBJ_CAT_SECURED]?"[X]":"[ ]")<<"Cat secured\n";
 cout<<(objectives[OBJ_TRAIN_PREPARED]?"[X]":"[ ]")<<"Train prepared\n";
 cout<<(objectives[OBJ_MISSION_WON]?"[X]":"[ ]")<<"Mission won\n";}