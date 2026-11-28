// ============================================================================
// ERL-HUB: Post-Earthquake Multi-Agency Emergency Relief Logistics Hub
// Main Driver Program - Demonstrates ALL Syllabus Requirements
//
// CIC-211: Object-Oriented Programming Using C++
// Option 2: ERL-HUB
// ============================================================================

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <unordered_map>
#include <algorithm>
#include <functional>
#include <limits>
#include <cstdio>

#include "namespaces.h"
#include "relief_cargo.h"
#include "relief_vehicles.h"
#include "exceptions_streams.h"

using namespace std;

// ============================================================================
// UTILITY: Print section headers
// ============================================================================
void printHeader(const string& title) {
    cout << "\n";
    cout << string(72, '=') << "\n";
    cout << "  " << title << "\n";
    cout << string(72, '=') << "\n\n";
}

void printSubHeader(const string& title) {
    cout << "\n--- " << title << " ---\n";
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ============================================================================
// DEMO FUNCTIONS - Each demonstrates a specific unit's requirements
// ============================================================================

// ---- UNIT I DEMO ----
void demoUnitI() {
    printHeader("UNIT I: Namespaces, Inline Functions, Function Overloading, Call Semantics");

    // Namespaces
    printSubHeader("1. Namespaces: ReliefOps::Logistics and ReliefOps::Inventory");

    // Inline functions
    printSubHeader("2. Inline Utility Functions");
    double dist = ReliefOps::Logistics::computeDistance(28.6139, 77.2090, 30.3165, 78.0322);
    cout << "Distance Delhi -> Dehradun: " << fixed << setprecision(2) << dist << " km\n";

    double eta = ReliefOps::Logistics::estimateTravelTime(dist, 60.0);
    cout << "ETA at 60 km/h: " << eta << " hours\n";

    double util = ReliefOps::Logistics::payloadUtilization(3500, 5000);
    cout << "Payload utilization: " << util << "%\n";

    // Function overloading
    printSubHeader("3. Function Overloading (allocateSupplies)");

    // Overload 1: Volume-based
    cout << "\n[Overload 1 - Volume-based]:\n";
    ReliefOps::Logistics::allocateSupplies(50.0, 2.5, 15);

    // Overload 2: Priority triage
    cout << "\n[Overload 2 - Priority triage]:\n";
    ReliefOps::Logistics::allocateSupplies(1, 200.0, string("Trauma Kits"));

    // Overload 3: Count-based
    cout << "\n[Overload 3 - Count-based]:\n";
    ReliefOps::Logistics::allocateSupplies(100, 75);

    // Call by reference
    printSubHeader("4. Call by Reference (updateStockInventory)");
    int stock = 500;
    cout << "Stock before dispatch: " << stock << "\n";
    ReliefOps::Logistics::updateStockInventory(stock, 120);
    cout << "Stock after dispatch: " << stock << "\n";

    // Return by reference
    printSubHeader("5. Return by Reference (getMissionFuelLevel)");
    double fuelTank = 75.0;
    cout << "Fuel before: " << fuelTank << "%\n";
    double& fuelRef = ReliefOps::Logistics::getMissionFuelLevel(fuelTank);
    fuelRef = 90.0;  // Modify via returned reference
    cout << "Fuel after modification via reference: " << fuelTank << "%\n";

    // Routing
    printSubHeader("6. Route Evaluation");
    ReliefOps::Logistics::evaluateRoute("Base Camp Alpha", "Village Chamoli", 45.0, false);
    ReliefOps::Logistics::evaluateRoute("Depot Rishikesh", "Joshimath", 120.0, true);

    // Inventory namespace
    printSubHeader("7. ReliefOps::Inventory Namespace");
    ReliefOps::Inventory::InventoryRecord medRec = {
        ReliefOps::Inventory::SupplyCategory::TRAUMA_MEDICINE,
        200, 0.5, "Depot-Alpha"
    };
    cout << "Supply: " << ReliefOps::Inventory::categoryToString(medRec.category)
         << " | Qty: " << medRec.quantity
         << " | Total Weight: " << medRec.totalWeight() << " kg\n";

    ReliefOps::Inventory::restockSupplies(medRec, 100);
    ReliefOps::Inventory::consumeSupplies(medRec, 50);
    cout << "Critical stock? " << (ReliefOps::Inventory::isStockCritical(medRec.quantity) ? "YES" : "NO") << "\n";

    // Friend class (IncidentCommander)
    printSubHeader("8. Friend Class: IncidentCommander");
    ReliefCargo cargo1("MED-001", "Trauma Medicine", 500.0, 100, 3);
    IncidentCommander commander("Col. Sharma", "IC-001");

    cout << "Before triage override:\n";
    commander.inspectCargoDetails(cargo1);

    commander.triageOverride(cargo1, 1); // Override priority via friend access
    commander.forceRestockCargo(cargo1, 50, 25.0);

    cout << "\nAfter triage override:\n";
    commander.inspectCargoDetails(cargo1);
}

// ---- UNIT II DEMO ----
void demoUnitII() {
    printHeader("UNIT II: Encapsulation, Dynamic Memory, Operator Overloading, Static Members");

    // ReliefCargo - parameterized constructor
    printSubHeader("1. ReliefCargo (Parameterized Constructor, Encapsulation)");
    ReliefCargo cargo1("RC-001", "Ration Kits", 1200.0, 500, 2);
    cout << cargo1 << "\n\n";

    // Dynamic constructor
    printSubHeader("2. Dynamic Constructor");
    ReliefCargo cargo2(16, "Water Tanks", 3000.0, 100);
    cout << cargo2 << "\n\n";

    // Deep copy constructor
    printSubHeader("3. Deep Copy Constructor");
    ReliefCargo cargo3(cargo1);
    cout << "Original: " << cargo1.getManifestID() << "\n";
    cout << "Copy:     " << cargo3.getManifestID() << "\n";
    cout << "Are they equal (==)? " << (cargo1 == cargo3 ? "YES" : "NO") << "\n\n";

    // Operator overloading
    printSubHeader("4. Operator Overloading");

    // += Restock
    cout << "[+=] Restocking cargo1 with cargo2:\n";
    cargo1 += cargo2;
    cout << cargo1 << "\n\n";

    // -= Deduct
    cout << "[-=] Deducting 200 units from cargo1:\n";
    cargo1 -= 200;
    cout << "Units remaining: " << cargo1.getUnitCount() << "\n\n";

    // == Verify
    cout << "[==] cargo1 == cargo3? " << (cargo1 == cargo3 ? "YES (same manifest)" : "NO (different)") << "\n";
    cout << "[==] cargo1 == cargo2? " << (cargo1 == cargo2 ? "YES" : "NO (different manifest)") << "\n\n";

    // Static members
    printSubHeader("5. Static Members & Functions");
    ReliefCargo::addDispatchedTonnage(1.2);
    ReliefCargo::addDispatchedTonnage(3.0);
    ReliefCargo::displayGlobalStats();

    // DistributionDepot
    printSubHeader("6. DistributionDepot Operations");
    DistributionDepot depot1("DEP-01", "Dehradun Forward Base", 30.3165, 78.0322, 5000);
    DistributionDepot depot2("DEP-02", "Haridwar Relief Center", 29.9457, 78.1642, 3000);
    cout << depot1 << "\n";
    cout << depot2 << "\n";

    depot1 += 2000;   // Restock
    depot1 -= 500;    // Dispatch
    cout << "Active depots: " << DistributionDepot::getTotalActiveDepots() << "\n\n";

    // TransportManifest (dynamic memory)
    printSubHeader("7. TransportManifest (Dynamic Memory)");
    TransportManifest manifest(3);
    manifest.addEntry("500x Ration Kits -> Zone A");
    manifest.addEntry("200x Medical Supplies -> Zone B");
    manifest.addEntry("100x Thermal Blankets -> Zone C");
    manifest.addEntry("50x Water Tanks -> Zone D"); // Triggers dynamic grow
    manifest.display();

    // Deep copy test
    TransportManifest manifestCopy(manifest);
    cout << "\nDeep copy of manifest:\n";
    manifestCopy.addEntry("COPY: 75x Fuel Drums -> Zone E");
    manifestCopy.display();
    cout << "\nOriginal manifest (unchanged):\n";
    manifest.display();
}

// ---- UNIT III DEMO ----
void demoUnitIII() {
    printHeader("UNIT III: Inheritance, Containership, Virtual Base Classes, Polymorphism");

    // Containership
    printSubHeader("1. Containership: GPSBeacon & EmergencyLifeSupportUnit");
    GPSBeacon gps("GPS-CENTRAL", 28.6139, 77.2090, 216.0);
    gps.displayPosition();

    EmergencyLifeSupportUnit lsu("LSU-01", 10, 20, 5, true);
    lsu.displayStatus();
    cout << "Fully equipped? " << (lsu.isFullyEquipped() ? "YES" : "NO") << "\n";

    // Derived classes
    printSubHeader("2. Derived Classes (GroundConvoy, AerialTransport, AmphibiousCraft)");

    GroundConvoy truck("GC-01", "NDRF Heavy Truck", 8000.0, 80.0, 95.0,
                       6, true, "mountainous");
    AerialTransport heli("AT-01", "SAR Helicopter Mi-17", 4000.0, 250.0, 85.0,
                         6000.0, 21.3, "helicopter", true);
    AmphibiousCraft boat("AC-01", "NDRF Amphibious Rescue", 2000.0, 40.0, 70.0,
                         1.5, true, "floodplain");

    truck.displayVehicleInfo();
    cout << "\n";
    heli.displayVehicleInfo();
    cout << "\n";
    boat.displayVehicleInfo();

    // Runtime polymorphism via base pointers
    printSubHeader("3. Runtime Polymorphism (Base Pointer Vector)");
    vector<ReliefVehicle*> fleet;
    fleet.push_back(&truck);
    fleet.push_back(&heli);
    fleet.push_back(&boat);

    cout << "Fleet sweep - executing routes via base pointers (vtable dispatch):\n\n";
    for (auto* vehicle : fleet) {
        cout << "[" << vehicle->getVehicleType() << "] ";
        vehicle->executeRoute("Command Center", "Disaster Zone Alpha");
        double eta = vehicle->estimateArrivalTime(150.0);
        cout << "  ETA for 150 km: " << fixed << setprecision(2) << eta << " hours\n\n";
    }

    // Cargo loading
    printSubHeader("4. Cargo Operations");
    truck.loadCargo(5000.0);
    truck.loadCargo(2500.0);
    truck.loadCargo(2000.0); // Should warn about overweight

    heli.loadCargo(3500.0);
    heli.refuel(15.0);

    // Diamond Inheritance
    printSubHeader("5. Diamond Inheritance: AmphibiousMobileMedicalUnit");
    AmphibiousMobileMedicalUnit hybridMed("HM-01", "Hybrid Medical Unit",
                                           6000.0, 60.0, 90.0, 8, true);
    hybridMed.displayVehicleInfo();
    cout << "\n";

    hybridMed.executeRoute("Base Camp", "Flood Zone Bravo");
    hybridMed.switchMode("water");
    hybridMed.admitPatient("Patient A - Fracture, Priority 1");
    hybridMed.admitPatient("Patient B - Hypothermia, Priority 2");

    // Polymorphism with diamond class
    printSubHeader("6. Polymorphism with Hybrid Vehicle");
    ReliefVehicle* polyHybrid = &hybridMed;
    cout << "Type via base pointer: " << polyHybrid->getVehicleType() << "\n";
    polyHybrid->displayVehicleInfo();

    cout << "\nTotal operational vehicles: "
         << ReliefVehicle::getTotalOperationalVehicles() << "\n";
}

// ---- UNIT IV DEMO ----
void demoUnitIV() {
    printHeader("UNIT IV: Exceptions, File Streams, Templates, STL, Functors, Manipulators");

    // Custom exceptions
    printSubHeader("1. Custom Exception Classes");

    // CargoOverweightException
    try {
        double payload = 9500.0, maxPayload = 8000.0;
        if (payload > maxPayload) {
            throw CargoOverweightException(payload, maxPayload);
        }
    } catch (const CargoOverweightException& e) {
        cout << "CAUGHT: " << e.what() << "\n";
        cout << "  Excess weight: " << e.getExcess() << " kg\n\n";
    }

    // FuelDepletionException
    try {
        double fuel = 15.0, required = 40.0;
        if (fuel < required) {
            throw FuelDepletionException(fuel, required);
        }
    } catch (const FuelDepletionException& e) {
        cout << "CAUGHT: " << e.what() << "\n";
        cout << "  Fuel deficit: " << e.getDeficit() << "%\n\n";
    }

    // DamagedCorridorException
    try {
        string route = "NH-58 Rishikesh-Joshimath";
        int damage = 8;
        if (damage > 5) {
            throw DamagedCorridorException(route, damage);
        }
    } catch (const DamagedCorridorException& e) {
        cout << "CAUGHT: " << e.what() << "\n";
        cout << "  Corridor: " << e.getCorridor()
             << " (Severity: " << e.getDamageLevel() << "/10)\n\n";
    }

    // Nested exception handling
    try {
        cout << "Attempting multi-step operation...\n";
        try {
            throw FuelDepletionException(5.0, 50.0);
        } catch (const FuelDepletionException& e) {
            cout << "Inner catch: " << e.what() << "\n";
            throw DamagedCorridorException("Alt Route via NH-7", 7);
        }
    } catch (const DamagedCorridorException& e) {
        cout << "Outer catch: " << e.what() << "\n\n";
    }

    // PriorityDispatchQueue template
    printSubHeader("2. Generic Template: PriorityDispatchQueue<T>");
    PriorityDispatchQueue<string> stringQueue;
    stringQueue.enqueue("Blood Plasma Units", 1);
    stringQueue.enqueue("Thermal Blankets", 3);
    stringQueue.enqueue("Trauma Surgery Kits", 1);
    stringQueue.enqueue("Ration Packs", 2);
    stringQueue.enqueue("Clean Water Drums", 2);
    stringQueue.displayAll(cout);

    cout << "\nDequeuing in priority order:\n";
    while (!stringQueue.empty()) {
        cout << "  Dispatched: " << stringQueue.dequeue() << "\n";
    }

    // PriorityDispatchQueue with DispatchItem
    printSubHeader("3. PriorityDispatchQueue<DispatchItem>");
    PriorityDispatchQueue<DispatchItem> itemQueue;
    itemQueue.enqueue({"Surgical Supplies", 1, 500.0, "Field Hospital A"}, 1);
    itemQueue.enqueue({"Food Rations", 3, 2000.0, "Shelter Camp B"}, 3);
    itemQueue.enqueue({"IV Fluid Sets", 1, 150.0, "Trauma Center"}, 1);
    itemQueue.enqueue({"Tents & Tarps", 2, 800.0, "Refugee Camp C"}, 2);
    itemQueue.displayAll(cout);

    // Binary file stream logging
    printSubHeader("4. Binary File Stream Logging (std::fstream)");
    // Remove old log file for clean demo
    std::remove("transit_log.bin");
    TransitLogManager logMgr("transit_log.bin");

    // Write entries
    logMgr.writeEntry(TransitLogManager::createEntry(
        "GC-01", "Dehradun Base", "Joshimath", 5000.0, 1, true));
    logMgr.writeEntry(TransitLogManager::createEntry(
        "AT-01", "Haridwar Helipad", "Chamoli", 1500.0, 1, true));
    logMgr.writeEntry(TransitLogManager::createEntry(
        "AC-01", "Rishikesh Dock", "Srinagar (UK)", 2000.0, 2, false));
    logMgr.writeEntry(TransitLogManager::createEntry(
        "HM-01", "Mobile Base", "Flood Zone Alpha", 3000.0, 1, true));

    cout << "\nAll transit log entries:\n";
    logMgr.displayAllEntries();

    // Rollback demo
    cout << "\nRolling back last 1 entry:\n";
    logMgr.rollbackEntries(1);
    logMgr.displayAllEntries();

    // Read specific entry
    cout << "Reading entry at index 0:\n";
    TransitLogEntry firstEntry = logMgr.readEntry(0);
    cout << "  Vehicle: " << firstEntry.vehicleID
         << " | Route: " << firstEntry.origin << " -> " << firstEntry.destination << "\n";

    // STL containers & algorithms
    printSubHeader("5. STL Containers, Algorithms, Functors");
    FleetAnalytics analytics;

    analytics.recordDispatch({"Trauma Kits Batch A", 1, 500.0, "Field Hospital A"});
    analytics.recordDispatch({"Water Purifiers", 2, 300.0, "Shelter Camp B"});
    analytics.recordDispatch({"Ration Packs Set 1", 3, 2000.0, "Refugee Camp C"});
    analytics.recordDispatch({"Surgical Equipment", 1, 400.0, "Field Hospital A"});
    analytics.recordDispatch({"Thermal Blankets", 2, 150.0, "Shelter Camp B"});
    analytics.recordDispatch({"Portable Generators", 3, 1200.0, "Command Post D"});
    analytics.recordDispatch({"IV Fluids & Meds", 1, 250.0, "Field Hospital A"});
    analytics.recordDispatch({"Emergency Tents", 2, 600.0, "Refugee Camp C"});

    // Sort by urgency (custom functor)
    analytics.sortByUrgency();
    analytics.displayDispatchHistory(cout);
    analytics.displayDestinationStats(cout);

    cout << "\nMost frequent destination: " << analytics.getMostFrequentDestination() << "\n";
    cout << "Total dispatched weight: " << fixed << setprecision(1)
         << analytics.getTotalDispatchedWeight() << " kg\n";
    cout << "Total dispatches: " << analytics.getDispatchCount() << "\n";

    // std::for_each with lambda to modify
    printSubHeader("6. std::for_each with Lambda (apply urgency upgrade)");
    cout << "Upgrading all urgency-3 items to urgency-2...\n";
    analytics.applyToAll([](DispatchItem& item) {
        if (item.urgency == 3) {
            item.urgency = 2;
            cout << "  Upgraded: " << item.description << "\n";
        }
    });
    analytics.sortByUrgency();
    analytics.displayDispatchHistory(cout);

    // Custom I/O manipulators
    printSubHeader("7. Custom I/O Manipulators");
    cout << timestamp << " System status: ALL OPERATIONAL\n";
    cout << manifestSeparator;
    cout << std::left
         << TableColumn(20) << "Module"
         << TableColumn(15) << "Status"
         << TableColumn(20) << "Last Updated" << "\n";
    cout << rowSeparator;
    cout << std::left
         << setw(20) << "Logistics"
         << setw(15) << "ACTIVE"
         << setw(20) << "2026-11-27" << "\n";
    cout << setw(20) << "Fleet Mgmt"
         << setw(15) << "ACTIVE"
         << setw(20) << "2026-11-27" << "\n";
    cout << setw(20) << "Medical"
         << setw(15) << "ALERT"
         << setw(20) << "2026-11-27" << "\n";
    cout << manifestSeparator;

    // STL map and unordered_map usage
    printSubHeader("8. STL std::unordered_map (Vehicle Registry)");
    unordered_map<string, string> vehicleRegistry;
    vehicleRegistry["GC-01"] = "NDRF Heavy Truck - Deployed";
    vehicleRegistry["AT-01"] = "SAR Helicopter - On Mission";
    vehicleRegistry["AC-01"] = "Amphibious Craft - Standby";
    vehicleRegistry["HM-01"] = "Hybrid Medical - In Transit";

    cout << "Vehicle Registry:\n";
    for (const auto& pair : vehicleRegistry) {
        cout << "  " << pair.first << " : " << pair.second << "\n";
    }
}

// ============================================================================
// INTERACTIVE MENU
// ============================================================================
void showMainMenu() {
    cout << "\n"
         << string(60, '*') << "\n"
         << "*   ERL-HUB: Emergency Relief Logistics Hub                *\n"
         << "*   Post-Earthquake Multi-Agency Coordination System       *\n"
         << string(60, '*') << "\n\n"
         << "  [1] Unit I  - Namespaces, Overloading, Call Semantics\n"
         << "  [2] Unit II - Encapsulation, Dynamic Memory, Operators\n"
         << "  [3] Unit III - Inheritance, Polymorphism, Containership\n"
         << "  [4] Unit IV - Exceptions, Streams, Templates, STL\n"
         << "  [5] Run ALL Demonstrations\n"
         << "  [0] Exit\n\n"
         << "  Select option: ";
}

// ============================================================================
// MAIN
// ============================================================================
int main() {
    int choice;

    do {
        showMainMenu();
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                demoUnitI();
                pauseScreen();
                break;
            case 2:
                demoUnitII();
                pauseScreen();
                break;
            case 3:
                demoUnitIII();
                pauseScreen();
                break;
            case 4:
                demoUnitIV();
                pauseScreen();
                break;
            case 5:
                demoUnitI();
                demoUnitII();
                demoUnitIII();
                demoUnitIV();
                pauseScreen();
                break;
            case 0:
                cout << "\n[ERL-HUB] System shutdown. Stay safe.\n";
                break;
            default:
                cout << "\nInvalid option. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
