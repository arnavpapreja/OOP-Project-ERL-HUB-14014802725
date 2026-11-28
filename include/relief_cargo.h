// ============================================================================
// ERL-HUB: Unit II - ReliefCargo, DistributionDepot, TransportVehicle
// Encapsulation, Dynamic Memory, Operator Overloading, Static Members
// Friend Class: IncidentCommander
// ============================================================================
#ifndef RELIEF_CARGO_H
#define RELIEF_CARGO_H

#include <string>
#include <iostream>
#include <cstring>

// Forward declarations for friend relationships
class IncidentCommander;

// ============================================================================
// ReliefCargo: Represents a shipment of relief supplies
// Demonstrates: encapsulation, const correctness, dynamic memory,
//               copy constructor, destructor, operator overloading
// ============================================================================
class ReliefCargo {
private:
    char* manifestID;         // Dynamically allocated manifest ID
    std::string supplyType;
    double weightKg;
    int unitCount;
    int priorityLevel;        // 1=Critical, 2=Urgent, 3=Normal

    // Static members for logistics analytics
    static int totalCargoCreated;
    static double totalDispatchedTonnage;

public:
    // Default constructor
    ReliefCargo();

    // Parameterized constructor
    ReliefCargo(const std::string& id, const std::string& type,
                double weight, int units, int priority);

    // Dynamic constructor (allocates based on runtime size)
    ReliefCargo(int idLength, const std::string& type, double weight, int units);

    // Deep copy constructor
    ReliefCargo(const ReliefCargo& other);

    // Destructor
    ~ReliefCargo();

    // Copy assignment operator
    ReliefCargo& operator=(const ReliefCargo& other);

    // --- Operator Overloading ---

    // += : Restock supplies at transit depots
    ReliefCargo& operator+=(const ReliefCargo& other);

    // -= : Deduct cargo upon vehicle departure
    ReliefCargo& operator-=(int unitsToDeduct);

    // == : Verify manifest identity / check for duplicate cargo
    bool operator==(const ReliefCargo& other) const;

    // << and >> : Standard I/O and manifest serialization
    friend std::ostream& operator<<(std::ostream& os, const ReliefCargo& cargo);
    friend std::istream& operator>>(std::istream& is, ReliefCargo& cargo);

    // --- Friend class for critical triage overrides ---
    friend class IncidentCommander;

    // --- Getters (const correctness) ---
    const char* getManifestID() const;
    const std::string& getSupplyType() const;
    double getWeight() const;
    int getUnitCount() const;
    int getPriority() const;

    // --- Static member functions ---
    static int getTotalCargoCreated();
    static double getTotalDispatchedTonnage();
    static void addDispatchedTonnage(double tonnes);
    static void displayGlobalStats();
};

// ============================================================================
// DistributionDepot: Represents a field distribution hub
// Demonstrates: encapsulation, static members, operator overloading
// ============================================================================
class DistributionDepot {
private:
    std::string depotID;
    std::string location;
    double latitude, longitude;
    int maxCapacityUnits;
    int currentStockUnits;
    bool isOperational;

    static int totalActiveDepots;

public:
    DistributionDepot();
    DistributionDepot(const std::string& id, const std::string& loc,
                      double lat, double lon, int maxCap);
    ~DistributionDepot();

    // += : Restock depot
    DistributionDepot& operator+=(int units);
    // -= : Deduct from depot
    DistributionDepot& operator-=(int units);

    // << for formatted output
    friend std::ostream& operator<<(std::ostream& os, const DistributionDepot& depot);

    // Getters
    const std::string& getDepotID() const;
    const std::string& getLocation() const;
    int getCurrentStock() const;
    int getMaxCapacity() const;
    bool getOperational() const;
    double getLatitude() const;
    double getLongitude() const;

    void setOperational(bool status);

    static int getTotalActiveDepots();
};

// ============================================================================
// TransportVehicle (Unit II basic version - non-polymorphic)
// Tracks dynamic manifest with deep copy semantics
// ============================================================================
class TransportManifest {
private:
    std::string* entries;    // Dynamic array of manifest entry strings
    int entryCount;
    int capacity;

public:
    TransportManifest();
    TransportManifest(int initialCapacity);
    TransportManifest(const TransportManifest& other);  // Deep copy
    ~TransportManifest();

    TransportManifest& operator=(const TransportManifest& other);
    void addEntry(const std::string& entry);
    void display() const;
    int getEntryCount() const;
};

// ============================================================================
// IncidentCommander: Friend class that can access private members
// of ReliefCargo for critical triage overrides (Unit I requirement)
// ============================================================================
class IncidentCommander {
private:
    std::string commanderName;
    std::string commanderID;

public:
    IncidentCommander(const std::string& name, const std::string& id);

    // Override access barriers during critical triage
    void triageOverride(ReliefCargo& cargo, int newPriority);
    void inspectCargoDetails(const ReliefCargo& cargo) const;
    void forceRestockCargo(ReliefCargo& cargo, int additionalUnits, double additionalWeight);
};

#endif // RELIEF_CARGO_H
