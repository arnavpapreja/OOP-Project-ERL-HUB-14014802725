// ============================================================================
// ERL-HUB: Unit II - Implementation of ReliefCargo, DistributionDepot,
//          TransportManifest, IncidentCommander
// ============================================================================
#include "relief_cargo.h"
#include <iomanip>
#include <cstring>

// ============================================================================
// ReliefCargo Implementation
// ============================================================================

// Static member initialization
int ReliefCargo::totalCargoCreated = 0;
double ReliefCargo::totalDispatchedTonnage = 0.0;

// Default constructor
ReliefCargo::ReliefCargo()
    : manifestID(nullptr), supplyType("Unspecified"),
      weightKg(0.0), unitCount(0), priorityLevel(3) {
    manifestID = new char[8];
    std::strcpy(manifestID, "DEFAULT");
    ++totalCargoCreated;
}

// Parameterized constructor
ReliefCargo::ReliefCargo(const std::string& id, const std::string& type,
                         double weight, int units, int priority)
    : manifestID(nullptr), supplyType(type),
      weightKg(weight), unitCount(units), priorityLevel(priority) {
    manifestID = new char[id.length() + 1];
    std::strcpy(manifestID, id.c_str());
    ++totalCargoCreated;
}

// Dynamic constructor: allocates ID buffer based on runtime parameter
ReliefCargo::ReliefCargo(int idLength, const std::string& type,
                         double weight, int units)
    : manifestID(nullptr), supplyType(type),
      weightKg(weight), unitCount(units), priorityLevel(3) {
    manifestID = new char[idLength + 1];
    std::snprintf(manifestID, idLength + 1, "DYN-%04d", totalCargoCreated);
    ++totalCargoCreated;
}

// Deep copy constructor
ReliefCargo::ReliefCargo(const ReliefCargo& other)
    : manifestID(nullptr), supplyType(other.supplyType),
      weightKg(other.weightKg), unitCount(other.unitCount),
      priorityLevel(other.priorityLevel) {
    if (other.manifestID) {
        manifestID = new char[std::strlen(other.manifestID) + 1];
        std::strcpy(manifestID, other.manifestID);
    }
    ++totalCargoCreated;
}

// Destructor
ReliefCargo::~ReliefCargo() {
    delete[] manifestID;
    manifestID = nullptr;
}

// Copy assignment operator
ReliefCargo& ReliefCargo::operator=(const ReliefCargo& other) {
    if (this != &other) {
        delete[] manifestID;
        if (other.manifestID) {
            manifestID = new char[std::strlen(other.manifestID) + 1];
            std::strcpy(manifestID, other.manifestID);
        } else {
            manifestID = nullptr;
        }
        supplyType = other.supplyType;
        weightKg = other.weightKg;
        unitCount = other.unitCount;
        priorityLevel = other.priorityLevel;
    }
    return *this;
}

// += : Restock supplies
ReliefCargo& ReliefCargo::operator+=(const ReliefCargo& other) {
    this->unitCount += other.unitCount;
    this->weightKg += other.weightKg;
    std::cout << "[Cargo] Restocked. New count: " << unitCount
              << ", Total weight: " << weightKg << " kg\n";
    return *this;
}

// -= : Deduct cargo
ReliefCargo& ReliefCargo::operator-=(int unitsToDeduct) {
    if (unitsToDeduct > unitCount) {
        std::cout << "[Cargo] WARNING: Cannot deduct " << unitsToDeduct
                  << " units, only " << unitCount << " available.\n";
        unitsToDeduct = unitCount;
    }
    unitCount -= unitsToDeduct;
    weightKg -= (unitsToDeduct * (weightKg / (unitCount + unitsToDeduct)));
    std::cout << "[Cargo] Deducted " << unitsToDeduct
              << " units. Remaining: " << unitCount << "\n";
    return *this;
}

// == : Verify manifest identity
bool ReliefCargo::operator==(const ReliefCargo& other) const {
    if (manifestID && other.manifestID) {
        return (std::strcmp(manifestID, other.manifestID) == 0) &&
               (supplyType == other.supplyType);
    }
    return false;
}

// << : Stream insertion
std::ostream& operator<<(std::ostream& os, const ReliefCargo& cargo) {
    os << "┌─── Relief Cargo Manifest ───┐\n"
       << "│ ID:       " << std::setw(18) << std::left
       << (cargo.manifestID ? cargo.manifestID : "N/A") << "│\n"
       << "│ Type:     " << std::setw(18) << cargo.supplyType << "│\n"
       << "│ Weight:   " << std::setw(14) << std::fixed << std::setprecision(1)
       << cargo.weightKg << " kg │\n"
       << "│ Units:    " << std::setw(18) << cargo.unitCount << "│\n"
       << "│ Priority: " << std::setw(18) << cargo.priorityLevel << "│\n"
       << "└─────────────────────────────┘";
    return os;
}

// >> : Stream extraction
std::istream& operator>>(std::istream& is, ReliefCargo& cargo) {
    std::string id;
    std::cout << "Enter Manifest ID: ";
    is >> id;
    delete[] cargo.manifestID;
    cargo.manifestID = new char[id.length() + 1];
    std::strcpy(cargo.manifestID, id.c_str());

    std::cout << "Enter Supply Type: ";
    is >> cargo.supplyType;
    std::cout << "Enter Weight (kg): ";
    is >> cargo.weightKg;
    std::cout << "Enter Unit Count: ";
    is >> cargo.unitCount;
    std::cout << "Enter Priority (1-3): ";
    is >> cargo.priorityLevel;
    return is;
}

// Getters
const char* ReliefCargo::getManifestID() const { return manifestID; }
const std::string& ReliefCargo::getSupplyType() const { return supplyType; }
double ReliefCargo::getWeight() const { return weightKg; }
int ReliefCargo::getUnitCount() const { return unitCount; }
int ReliefCargo::getPriority() const { return priorityLevel; }

// Static member functions
int ReliefCargo::getTotalCargoCreated() { return totalCargoCreated; }
double ReliefCargo::getTotalDispatchedTonnage() { return totalDispatchedTonnage; }

void ReliefCargo::addDispatchedTonnage(double tonnes) {
    totalDispatchedTonnage += tonnes;
}

void ReliefCargo::displayGlobalStats() {
    std::cout << "\n========== GLOBAL LOGISTICS ANALYTICS ==========\n"
              << "  Total Cargo Manifests Created: " << totalCargoCreated << "\n"
              << "  Total Dispatched Tonnage:      " << std::fixed << std::setprecision(2)
              << totalDispatchedTonnage << " tonnes\n"
              << "=================================================\n";
}

// ============================================================================
// DistributionDepot Implementation
// ============================================================================
int DistributionDepot::totalActiveDepots = 0;

DistributionDepot::DistributionDepot()
    : depotID("UNKNOWN"), location("Unassigned"),
      latitude(0.0), longitude(0.0),
      maxCapacityUnits(0), currentStockUnits(0), isOperational(false) {
}

DistributionDepot::DistributionDepot(const std::string& id, const std::string& loc,
                                     double lat, double lon, int maxCap)
    : depotID(id), location(loc), latitude(lat), longitude(lon),
      maxCapacityUnits(maxCap), currentStockUnits(0), isOperational(true) {
    ++totalActiveDepots;
}

DistributionDepot::~DistributionDepot() {
    if (isOperational) --totalActiveDepots;
}

DistributionDepot& DistributionDepot::operator+=(int units) {
    int spaceLeft = maxCapacityUnits - currentStockUnits;
    int toAdd = std::min(units, spaceLeft);
    currentStockUnits += toAdd;
    if (toAdd < units) {
        std::cout << "[Depot " << depotID << "] Partial restock: " << toAdd
                  << " of " << units << " (capacity full)\n";
    } else {
        std::cout << "[Depot " << depotID << "] Restocked " << toAdd
                  << " units. Stock: " << currentStockUnits << "/" << maxCapacityUnits << "\n";
    }
    return *this;
}

DistributionDepot& DistributionDepot::operator-=(int units) {
    int toRemove = std::min(units, currentStockUnits);
    currentStockUnits -= toRemove;
    std::cout << "[Depot " << depotID << "] Dispatched " << toRemove
              << " units. Stock: " << currentStockUnits << "/" << maxCapacityUnits << "\n";
    return *this;
}

std::ostream& operator<<(std::ostream& os, const DistributionDepot& depot) {
    os << "Depot[" << depot.depotID << "] @ " << depot.location
       << " (" << depot.latitude << ", " << depot.longitude << ")"
       << " Stock: " << depot.currentStockUnits << "/" << depot.maxCapacityUnits
       << (depot.isOperational ? " [ACTIVE]" : " [OFFLINE]");
    return os;
}

const std::string& DistributionDepot::getDepotID() const { return depotID; }
const std::string& DistributionDepot::getLocation() const { return location; }
int DistributionDepot::getCurrentStock() const { return currentStockUnits; }
int DistributionDepot::getMaxCapacity() const { return maxCapacityUnits; }
bool DistributionDepot::getOperational() const { return isOperational; }
double DistributionDepot::getLatitude() const { return latitude; }
double DistributionDepot::getLongitude() const { return longitude; }
void DistributionDepot::setOperational(bool status) {
    if (isOperational && !status) --totalActiveDepots;
    if (!isOperational && status) ++totalActiveDepots;
    isOperational = status;
}
int DistributionDepot::getTotalActiveDepots() { return totalActiveDepots; }

// ============================================================================
// TransportManifest Implementation (Dynamic Memory Management)
// ============================================================================
TransportManifest::TransportManifest()
    : entries(nullptr), entryCount(0), capacity(0) {
}

TransportManifest::TransportManifest(int initialCapacity)
    : entryCount(0), capacity(initialCapacity) {
    entries = new std::string[capacity];
}

// Deep copy constructor
TransportManifest::TransportManifest(const TransportManifest& other)
    : entryCount(other.entryCount), capacity(other.capacity) {
    entries = new std::string[capacity];
    for (int i = 0; i < entryCount; ++i) {
        entries[i] = other.entries[i];
    }
}

TransportManifest::~TransportManifest() {
    delete[] entries;
    entries = nullptr;
}

TransportManifest& TransportManifest::operator=(const TransportManifest& other) {
    if (this != &other) {
        delete[] entries;
        capacity = other.capacity;
        entryCount = other.entryCount;
        entries = new std::string[capacity];
        for (int i = 0; i < entryCount; ++i) {
            entries[i] = other.entries[i];
        }
    }
    return *this;
}

void TransportManifest::addEntry(const std::string& entry) {
    if (entryCount >= capacity) {
        // Grow dynamically
        int newCapacity = (capacity == 0) ? 4 : capacity * 2;
        std::string* newEntries = new std::string[newCapacity];
        for (int i = 0; i < entryCount; ++i) {
            newEntries[i] = entries[i];
        }
        delete[] entries;
        entries = newEntries;
        capacity = newCapacity;
    }
    entries[entryCount++] = entry;
}

void TransportManifest::display() const {
    std::cout << "--- Transport Manifest (" << entryCount << " entries) ---\n";
    for (int i = 0; i < entryCount; ++i) {
        std::cout << "  " << (i + 1) << ". " << entries[i] << "\n";
    }
}

int TransportManifest::getEntryCount() const { return entryCount; }

// ============================================================================
// IncidentCommander Implementation (Friend Class - Unit I)
// ============================================================================
IncidentCommander::IncidentCommander(const std::string& name, const std::string& id)
    : commanderName(name), commanderID(id) {
}

void IncidentCommander::triageOverride(ReliefCargo& cargo, int newPriority) {
    std::cout << "[COMMANDER " << commanderID << "] TRIAGE OVERRIDE: Changing cargo '"
              << cargo.manifestID << "' priority from " << cargo.priorityLevel
              << " to " << newPriority << "\n";
    cargo.priorityLevel = newPriority;  // Direct private access via friend
}

void IncidentCommander::inspectCargoDetails(const ReliefCargo& cargo) const {
    std::cout << "[COMMANDER " << commanderID << "] INSPECTION REPORT:\n"
              << "  Manifest: " << (cargo.manifestID ? cargo.manifestID : "N/A") << "\n"
              << "  Type: " << cargo.supplyType << "\n"
              << "  Weight: " << cargo.weightKg << " kg\n"
              << "  Units: " << cargo.unitCount << "\n"
              << "  Priority: " << cargo.priorityLevel << "\n";
}

void IncidentCommander::forceRestockCargo(ReliefCargo& cargo,
                                          int additionalUnits, double additionalWeight) {
    std::cout << "[COMMANDER " << commanderID << "] FORCE RESTOCK: Adding "
              << additionalUnits << " units to cargo '" << cargo.manifestID << "'\n";
    cargo.unitCount += additionalUnits;       // Direct private access
    cargo.weightKg += additionalWeight;        // Direct private access
}
