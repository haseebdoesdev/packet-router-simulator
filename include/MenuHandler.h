// include/MenuHandler.h
#ifndef MENUHANDLER_H
#define MENUHANDLER_H

#include "Simulator.h"
#include "Graph.h"

namespace MenuHandler {

// Display the main menu
void displayMainMenu();

// Display topology selection menu
void displayTopologyMenu();

// Display simulation options menu
void displaySimulationMenu();

// Display event type menu
void displayEventTypeMenu();

// Display export options menu
void displayExportMenu();

// Get topology choice from user
Topology getTopologyChoice();

// Process main menu choice
bool processMainMenuChoice(int choice, Simulator& simulator);

// Process simulation menu choice
bool processSimulationMenuChoice(int choice, Simulator& simulator);

// Print welcome banner
void printWelcomeBanner();

// Print goodbye message
void printGoodbyeMessage();

} // namespace MenuHandler

#endif // MENUHANDLER_H

