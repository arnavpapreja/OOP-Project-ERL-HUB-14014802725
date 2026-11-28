// ============================================================================
// ERL-HUB: Unit III - Implementation of Inheritance, Containership,
//          Virtual Base Classes, Runtime Polymorphism
// ============================================================================
#include "relief_vehicles.h"
#include <iomanip>
#include <cmath>

// ============================================================================
// GPSBeacon Implementation (Containership)
// ============================================================================
GPSBeacon::GPSBeacon()
    : latitude(0.0), longitude(0.0), altitude(0.0),
      isActive(false), beaconID("UNASSIGNED") {
}

GPSBeacon::GPSBeacon(const std::string& id, double lat, double lon, double alt)
    : latitude(lat), longitude(lon), altitude(alt),
      isActive(true), beaconID(id) {
}

void GPSBeacon::activate() { isActive = true; }
void GPSBeacon::deactivate() { isActive = false; }

void GPSBeacon::updatePosition(double lat, double lon, double alt) {
    latitude = lat; longitude = lon; altitude = alt;
}

void GPSBeacon::displayPosition() const {
    std::cout << "GPS[" << beaconID << "] "
              << (isActive ? "ACTIVE" : "INACTIVE")
              << " (" << std::fixed << std::setprecision(4)
              << latitude << ", " << longitude << ", alt=" << altitude << "m)\n";
}

double GPSBeacon::getLatitude() const { return latitude; }
double GPSBeacon::getLongitude() const { return longitude; }
bool GPSBeacon::getActive() const { return isActive; }

// ============================================================================
// EmergencyLifeSupportUnit Implementation (Containership)
// ============================================================================
EmergencyLifeSupportUnit::EmergencyLifeSupportUnit()
    : oxygenCylinders(0), firstAidKits(0), stretcherCount(0),
      hasDefibrillator(false), unitID("UNASSIGNED") {
}

EmergencyLifeSupportUnit::EmergencyLifeSupportUnit(const std::string& id,
    int oxygen, int kits, int stretchers, bool defib)
    : oxygenCylinders(oxygen), firstAidKits(kits), stretcherCount(stretchers),
      hasDefibrillator(defib), unitID(id) {
}

void EmergencyLifeSupportUnit::displayStatus() const {
    std::cout << "LifeSupport[" << unitID << "] O2:" << oxygenCylinders
              << " FAK:" << firstAidKits << " Stretch:" << stretcherCount
              << (hasDefibrillator ? " [DEFIB]" : "") << "\n";
}

bool EmergencyLifeSupportUnit::isFullyEquipped() const {
    return oxygenCylinders > 0 && firstAidKits > 0 &&
           stretcherCount > 0 && hasDefibrillator;
}

void EmergencyLifeSupportUnit::replenish(int oxygen, int kits, int stretchers) {
    oxygenCylinders += oxygen;
    firstAidKits += kits;
    stretcherCount += stretchers;
}

int EmergencyLifeSupportUnit::getOxygenCylinders() const { return oxygenCylinders; }
int EmergencyLifeSupportUnit::getFirstAidKits() const { return firstAidKits; }

// ============================================================================
// ReliefVehicle (Abstract Base) Implementation
// ============================================================================
int ReliefVehicle::totalOperationalVehicles = 0;

ReliefVehicle::ReliefVehicle()
    : vehicleID("UNASSIGNED"), vehicleName("Unknown"),
      maxPayloadKg(0.0), currentPayloadKg(0.0),
      fuelLevel(0.0), maxSpeedKmph(0.0), isDeployed(false) {
}

ReliefVehicle::ReliefVehicle(const std::string& id, const std::string& name,
                             double maxPayload, double speed, double fuel)
    : vehicleID(id), vehicleName(name),
      maxPayloadKg(maxPayload), currentPayloadKg(0.0),
      fuelLevel(fuel), maxSpeedKmph(speed), isDeployed(false),
      gps(id + "-GPS", 0.0, 0.0, 0.0),
      lifeSupportUnit(id + "-LSU", 4, 10, 2, true) {
    ++totalOperationalVehicles;
}

ReliefVehicle::~ReliefVehicle() {
    if (totalOperationalVehicles > 0) --totalOperationalVehicles;
}

void ReliefVehicle::deploy() {
    isDeployed = true;
    gps.activate();
    std::cout << "[" << vehicleID << "] Deployed for mission.\n";
}

void ReliefVehicle::returnToBase() {
    isDeployed = false;
    currentPayloadKg = 0.0;
    std::cout << "[" << vehicleID << "] Returned to base.\n";
}

bool ReliefVehicle::loadCargo(double weightKg) {
    if (currentPayloadKg + weightKg > maxPayloadKg) {
        std::cout << "[" << vehicleID << "] OVERWEIGHT: Cannot load "
                  << weightKg << " kg. Capacity remaining: "
                  << (maxPayloadKg - currentPayloadKg) << " kg\n";
        return false;
    }
    currentPayloadKg += weightKg;
    std::cout << "[" << vehicleID << "] Loaded " << weightKg
              << " kg. Payload: " << currentPayloadKg << "/"
              << maxPayloadKg << " kg\n";
    return true;
}

void ReliefVehicle::unloadCargo() {
    std::cout << "[" << vehicleID << "] Unloaded " << currentPayloadKg << " kg of cargo.\n";
    currentPayloadKg = 0.0;
}

void ReliefVehicle::refuel(double amount) {
    fuelLevel = std::min(100.0, fuelLevel + amount);
    std::cout << "[" << vehicleID << "] Refueled to " << fuelLevel << "%\n";
}

const std::string& ReliefVehicle::getVehicleID() const { return vehicleID; }
double ReliefVehicle::getFuelLevel() const { return fuelLevel; }
double ReliefVehicle::getCurrentPayload() const { return currentPayloadKg; }
bool ReliefVehicle::getDeployed() const { return isDeployed; }
GPSBeacon& ReliefVehicle::getGPS() { return gps; }
int ReliefVehicle::getTotalOperationalVehicles() { return totalOperationalVehicles; }

// ============================================================================
// GroundConvoy Implementation
// ============================================================================
GroundConvoy::GroundConvoy() : ReliefVehicle(), axleCount(2),
    hasAllTerrainTires(false), terrainType("paved") {
}

GroundConvoy::GroundConvoy(const std::string& id, const std::string& name,
                           double maxPayload, double speed, double fuel,
                           int axles, bool allTerrain, const std::string& terrain)
    : ReliefVehicle(id, name, maxPayload, speed, fuel),
      axleCount(axles), hasAllTerrainTires(allTerrain), terrainType(terrain) {
}

void GroundConvoy::executeRoute(const std::string& origin,
                                const std::string& destination) {
    std::cout << "[GROUND] " << vehicleID << " (" << vehicleName << ")\n"
              << "  Route: " << origin << " --> " << destination << "\n"
              << "  Terrain: " << terrainType
              << (hasAllTerrainTires ? " [ALL-TERRAIN]" : " [STANDARD]") << "\n";
    deploy();
}

void GroundConvoy::displayVehicleInfo() const {
    std::cout << "=== Ground Convoy ===\n"
              << "  ID: " << vehicleID << " | " << vehicleName << "\n"
              << "  Axles: " << axleCount << " | Terrain: " << terrainType << "\n"
              << "  Payload: " << currentPayloadKg << "/" << maxPayloadKg << " kg\n"
              << "  Fuel: " << fuelLevel << "% | Speed: " << maxSpeedKmph << " km/h\n"
              << "  Status: " << (isDeployed ? "DEPLOYED" : "STANDBY") << "\n";
    gps.displayPosition();
    lifeSupportUnit.displayStatus();
}

std::string GroundConvoy::getVehicleType() const { return "GroundConvoy"; }

double GroundConvoy::estimateArrivalTime(double distanceKm) const {
    double terrainFactor = 1.0;
    if (terrainType == "off-road") terrainFactor = 1.5;
    else if (terrainType == "mountainous") terrainFactor = 2.0;
    return (distanceKm / maxSpeedKmph) * terrainFactor;
}

// ============================================================================
// AerialTransport Implementation
// ============================================================================
AerialTransport::AerialTransport() : ReliefVehicle(),
    maxAltitude(0.0), rotorDiameter(0.0),
    aircraftType("unknown"), canHover(false) {
}

AerialTransport::AerialTransport(const std::string& id, const std::string& name,
                                 double maxPayload, double speed, double fuel,
                                 double alt, double rotor, const std::string& type,
                                 bool hover)
    : ReliefVehicle(id, name, maxPayload, speed, fuel),
      maxAltitude(alt), rotorDiameter(rotor),
      aircraftType(type), canHover(hover) {
}

void AerialTransport::executeRoute(const std::string& origin,
                                   const std::string& destination) {
    std::cout << "[AERIAL] " << vehicleID << " (" << vehicleName << ")\n"
              << "  Route: " << origin << " --> " << destination << "\n"
              << "  Aircraft: " << aircraftType << " | Alt: " << maxAltitude << "m\n";
    deploy();
}

void AerialTransport::displayVehicleInfo() const {
    std::cout << "=== Aerial Transport ===\n"
              << "  ID: " << vehicleID << " | " << vehicleName << "\n"
              << "  Type: " << aircraftType << " | Max Alt: " << maxAltitude << "m\n"
              << "  Rotor: " << rotorDiameter << "m | Hover: "
              << (canHover ? "YES" : "NO") << "\n"
              << "  Payload: " << currentPayloadKg << "/" << maxPayloadKg << " kg\n"
              << "  Fuel: " << fuelLevel << "% | Speed: " << maxSpeedKmph << " km/h\n"
              << "  Status: " << (isDeployed ? "DEPLOYED" : "STANDBY") << "\n";
    gps.displayPosition();
    lifeSupportUnit.displayStatus();
}

std::string AerialTransport::getVehicleType() const { return "AerialTransport"; }

double AerialTransport::estimateArrivalTime(double distanceKm) const {
    // Aerial: straight-line distance, faster
    return distanceKm / maxSpeedKmph;
}

void AerialTransport::performAerialSurvey(const std::string& area) {
    std::cout << "[AERIAL SURVEY] " << vehicleID << " surveying area: " << area << "\n";
}

// ============================================================================
// AmphibiousCraft Implementation
// ============================================================================
AmphibiousCraft::AmphibiousCraft() : ReliefVehicle(),
    hullDraft(0.0), hasWaterJet(false), waterType("unknown") {
}

AmphibiousCraft::AmphibiousCraft(const std::string& id, const std::string& name,
                                 double maxPayload, double speed, double fuel,
                                 double draft, bool waterJet, const std::string& water)
    : ReliefVehicle(id, name, maxPayload, speed, fuel),
      hullDraft(draft), hasWaterJet(waterJet), waterType(water) {
}

void AmphibiousCraft::executeRoute(const std::string& origin,
                                   const std::string& destination) {
    std::cout << "[AMPHIBIOUS] " << vehicleID << " (" << vehicleName << ")\n"
              << "  Route: " << origin << " --> " << destination << "\n"
              << "  Water: " << waterType
              << (hasWaterJet ? " [WATER JET]" : " [PROPELLER]") << "\n";
    deploy();
}

void AmphibiousCraft::displayVehicleInfo() const {
    std::cout << "=== Amphibious Craft ===\n"
              << "  ID: " << vehicleID << " | " << vehicleName << "\n"
              << "  Draft: " << hullDraft << "m | Water Jet: "
              << (hasWaterJet ? "YES" : "NO") << "\n"
              << "  Water Type: " << waterType << "\n"
              << "  Payload: " << currentPayloadKg << "/" << maxPayloadKg << " kg\n"
              << "  Fuel: " << fuelLevel << "% | Speed: " << maxSpeedKmph << " km/h\n"
              << "  Status: " << (isDeployed ? "DEPLOYED" : "STANDBY") << "\n";
    gps.displayPosition();
    lifeSupportUnit.displayStatus();
}

std::string AmphibiousCraft::getVehicleType() const { return "AmphibiousCraft"; }

double AmphibiousCraft::estimateArrivalTime(double distanceKm) const {
    double waterFactor = hasWaterJet ? 1.0 : 1.3;
    return (distanceKm / maxSpeedKmph) * waterFactor;
}

// ============================================================================
// VGroundConvoy (Virtual Inheritance) Implementation
// ============================================================================
VGroundConvoy::VGroundConvoy() : ReliefVehicle(), axleCount(2),
    hasAllTerrainTires(false), terrainType("paved") {
}

VGroundConvoy::VGroundConvoy(const std::string& id, const std::string& name,
                             double maxPayload, double speed, double fuel,
                             int axles, bool allTerrain, const std::string& terrain)
    : ReliefVehicle(id, name, maxPayload, speed, fuel),
      axleCount(axles), hasAllTerrainTires(allTerrain), terrainType(terrain) {
}

void VGroundConvoy::executeRoute(const std::string& origin,
                                 const std::string& destination) {
    std::cout << "[V-GROUND] " << vehicleID << " route: "
              << origin << " -> " << destination << "\n";
}

void VGroundConvoy::displayVehicleInfo() const {
    std::cout << "=== V-Ground Component ===\n"
              << "  Axles: " << axleCount << " | Terrain: " << terrainType << "\n";
}

std::string VGroundConvoy::getVehicleType() const { return "VGroundConvoy"; }

double VGroundConvoy::estimateArrivalTime(double distanceKm) const {
    return distanceKm / maxSpeedKmph * 1.5;
}

// ============================================================================
// VAmphibiousCraft (Virtual Inheritance) Implementation
// ============================================================================
VAmphibiousCraft::VAmphibiousCraft() : ReliefVehicle(),
    hullDraft(0.0), hasWaterJet(false), waterType("river") {
}

VAmphibiousCraft::VAmphibiousCraft(const std::string& id, const std::string& name,
                                   double maxPayload, double speed, double fuel,
                                   double draft, bool waterJet, const std::string& water)
    : ReliefVehicle(id, name, maxPayload, speed, fuel),
      hullDraft(draft), hasWaterJet(waterJet), waterType(water) {
}

void VAmphibiousCraft::executeRoute(const std::string& origin,
                                    const std::string& destination) {
    std::cout << "[V-AMPHIBIOUS] " << vehicleID << " route: "
              << origin << " -> " << destination << "\n";
}

void VAmphibiousCraft::displayVehicleInfo() const {
    std::cout << "=== V-Amphibious Component ===\n"
              << "  Draft: " << hullDraft << "m | Water: " << waterType << "\n";
}

std::string VAmphibiousCraft::getVehicleType() const { return "VAmphibiousCraft"; }

double VAmphibiousCraft::estimateArrivalTime(double distanceKm) const {
    return distanceKm / maxSpeedKmph * 1.3;
}

// ============================================================================
// AmphibiousMobileMedicalUnit (Diamond Resolved) Implementation
// ============================================================================
AmphibiousMobileMedicalUnit::AmphibiousMobileMedicalUnit()
    : ReliefVehicle(), VGroundConvoy(), VAmphibiousCraft(),
      medicalBeds(0), hasSurgicalBay(false), currentMode("land") {
}

AmphibiousMobileMedicalUnit::AmphibiousMobileMedicalUnit(
    const std::string& id, const std::string& name,
    double maxPayload, double speed, double fuel,
    int beds, bool surgical)
    : ReliefVehicle(id, name, maxPayload, speed, fuel),
      VGroundConvoy(id, name, maxPayload, speed, fuel, 4, true, "off-road"),
      VAmphibiousCraft(id, name, maxPayload, speed, fuel, 1.2, true, "floodplain"),
      medicalBeds(beds), hasSurgicalBay(surgical), currentMode("land") {
}

void AmphibiousMobileMedicalUnit::executeRoute(const std::string& origin,
                                                const std::string& destination) {
    std::cout << "[HYBRID MEDICAL] " << vehicleID << " (" << vehicleName << ")\n"
              << "  Mode: " << currentMode << "\n"
              << "  Route: " << origin << " --> " << destination << "\n"
              << "  Medical Beds: " << medicalBeds
              << (hasSurgicalBay ? " [SURGICAL BAY ACTIVE]" : "") << "\n";
    deploy();
}

void AmphibiousMobileMedicalUnit::displayVehicleInfo() const {
    std::cout << "=== Amphibious Mobile Medical Unit ===\n"
              << "  ID: " << vehicleID << " | " << vehicleName << "\n"
              << "  Mode: " << currentMode << "\n"
              << "  Ground: " << axleCount << " axles, " << terrainType << "\n"
              << "  Water: draft=" << hullDraft << "m, " << waterType << "\n"
              << "  Medical: " << medicalBeds << " beds"
              << (hasSurgicalBay ? ", surgical bay" : "") << "\n"
              << "  Payload: " << currentPayloadKg << "/" << maxPayloadKg << " kg\n"
              << "  Fuel: " << fuelLevel << "% | Speed: " << maxSpeedKmph << " km/h\n"
              << "  Status: " << (isDeployed ? "DEPLOYED" : "STANDBY") << "\n";
    gps.displayPosition();
    lifeSupportUnit.displayStatus();
}

std::string AmphibiousMobileMedicalUnit::getVehicleType() const {
    return "AmphibiousMobileMedicalUnit";
}

double AmphibiousMobileMedicalUnit::estimateArrivalTime(double distanceKm) const {
    if (currentMode == "water")
        return distanceKm / maxSpeedKmph * 1.3;
    else
        return distanceKm / maxSpeedKmph * 1.5;
}

void AmphibiousMobileMedicalUnit::switchMode(const std::string& mode) {
    currentMode = mode;
    std::cout << "[HYBRID MEDICAL] " << vehicleID << " switched to "
              << currentMode << " mode.\n";
}

void AmphibiousMobileMedicalUnit::admitPatient(const std::string& patientInfo) {
    if (medicalBeds > 0) {
        --medicalBeds;
        std::cout << "[MEDICAL] Patient admitted: " << patientInfo
                  << " (" << medicalBeds << " beds remaining)\n";
    } else {
        std::cout << "[MEDICAL] WARNING: No beds available for: " << patientInfo << "\n";
    }
}
