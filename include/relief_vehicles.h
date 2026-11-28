// ============================================================================
// ERL-HUB: Unit III - Inheritance, Virtual Base Classes, Containership,
//          Runtime Polymorphism
// ============================================================================
#ifndef RELIEF_VEHICLES_H
#define RELIEF_VEHICLES_H

#include <string>
#include <iostream>
#include <vector>

// ============================================================================
// Containership: Independent composed objects (GPSBeacon & EmergencyLifeSupportUnit)
// These are composed inside vehicle classes, NOT inherited
// ============================================================================
class GPSBeacon {
private:
    double latitude;
    double longitude;
    double altitude;
    bool isActive;
    std::string beaconID;

public:
    GPSBeacon();
    GPSBeacon(const std::string& id, double lat, double lon, double alt);

    void activate();
    void deactivate();
    void updatePosition(double lat, double lon, double alt);
    void displayPosition() const;

    double getLatitude() const;
    double getLongitude() const;
    bool getActive() const;
};

class EmergencyLifeSupportUnit {
private:
    int oxygenCylinders;
    int firstAidKits;
    int stretcherCount;
    bool hasDefibrillator;
    std::string unitID;

public:
    EmergencyLifeSupportUnit();
    EmergencyLifeSupportUnit(const std::string& id, int oxygen, int kits,
                             int stretchers, bool defib);

    void displayStatus() const;
    bool isFullyEquipped() const;
    void replenish(int oxygen, int kits, int stretchers);

    int getOxygenCylinders() const;
    int getFirstAidKits() const;
};

// ============================================================================
// Abstract Base Class: ReliefVehicle
// Contains pure virtual functions for runtime polymorphism
// Composes GPSBeacon and EmergencyLifeSupportUnit (containership)
// ============================================================================
class ReliefVehicle {
protected:
    std::string vehicleID;
    std::string vehicleName;
    double maxPayloadKg;
    double currentPayloadKg;
    double fuelLevel;        // percentage 0-100
    double maxSpeedKmph;
    bool isDeployed;

    // Containership: composed objects
    GPSBeacon gps;
    EmergencyLifeSupportUnit lifeSupportUnit;

    // Static: total operational vehicles
    static int totalOperationalVehicles;

public:
    ReliefVehicle();
    ReliefVehicle(const std::string& id, const std::string& name,
                  double maxPayload, double speed, double fuel);

    // Virtual destructor for proper cleanup in polymorphic deletion
    virtual ~ReliefVehicle();

    // --- Pure virtual functions (abstract) ---
    virtual void executeRoute(const std::string& origin,
                              const std::string& destination) = 0;
    virtual void displayVehicleInfo() const = 0;
    virtual std::string getVehicleType() const = 0;
    virtual double estimateArrivalTime(double distanceKm) const = 0;

    // Concrete virtual function
    virtual void deploy();
    virtual void returnToBase();

    // Non-virtual helpers
    bool loadCargo(double weightKg);
    void unloadCargo();
    void refuel(double amount);

    // Getters
    const std::string& getVehicleID() const;
    double getFuelLevel() const;
    double getCurrentPayload() const;
    bool getDeployed() const;
    GPSBeacon& getGPS();

    static int getTotalOperationalVehicles();
};

// ============================================================================
// Derived Class: GroundConvoy (inherits ReliefVehicle)
// Heavy all-terrain trucks
// ============================================================================
class GroundConvoy : public ReliefVehicle {
private:
    int axleCount;
    bool hasAllTerrainTires;
    std::string terrainType; // "paved", "off-road", "mountainous"

public:
    GroundConvoy();
    GroundConvoy(const std::string& id, const std::string& name,
                 double maxPayload, double speed, double fuel,
                 int axles, bool allTerrain, const std::string& terrain);

    void executeRoute(const std::string& origin,
                      const std::string& destination) override;
    void displayVehicleInfo() const override;
    std::string getVehicleType() const override;
    double estimateArrivalTime(double distanceKm) const override;
};

// ============================================================================
// Derived Class: AerialTransport (inherits ReliefVehicle)
// Emergency medical helicopters, search-and-rescue quadcopters
// ============================================================================
class AerialTransport : public ReliefVehicle {
private:
    double maxAltitude;
    double rotorDiameter;
    std::string aircraftType; // "helicopter", "quadcopter"
    bool canHover;

public:
    AerialTransport();
    AerialTransport(const std::string& id, const std::string& name,
                    double maxPayload, double speed, double fuel,
                    double alt, double rotor, const std::string& type, bool hover);

    void executeRoute(const std::string& origin,
                      const std::string& destination) override;
    void displayVehicleInfo() const override;
    std::string getVehicleType() const override;
    double estimateArrivalTime(double distanceKm) const override;

    void performAerialSurvey(const std::string& area);
};

// ============================================================================
// Derived Class: AmphibiousCraft (inherits ReliefVehicle)
// Amphibious boats for water crossings
// ============================================================================
class AmphibiousCraft : public ReliefVehicle {
private:
    double hullDraft;      // meters
    bool hasWaterJet;
    std::string waterType; // "river", "floodplain", "coastal"

public:
    AmphibiousCraft();
    AmphibiousCraft(const std::string& id, const std::string& name,
                    double maxPayload, double speed, double fuel,
                    double draft, bool waterJet, const std::string& water);

    void executeRoute(const std::string& origin,
                      const std::string& destination) override;
    void displayVehicleInfo() const override;
    std::string getVehicleType() const override;
    double estimateArrivalTime(double distanceKm) const override;
};

// ============================================================================
// Diamond Inheritance: Virtual Base Classes
//
// ReliefVehicle (virtual base)
//   |                    |
//   v                    v
// GroundConvoy    AmphibiousCraft  (virtually inherited from ReliefVehicle)
//   \                  /
//    v                v
// AmphibiousMobileMedicalUnit (resolves diamond problem)
// ============================================================================

// Virtual inheritance wrappers for diamond resolution
class VGroundConvoy : virtual public ReliefVehicle {
protected:
    int axleCount;
    bool hasAllTerrainTires;
    std::string terrainType;

public:
    VGroundConvoy();
    VGroundConvoy(const std::string& id, const std::string& name,
                  double maxPayload, double speed, double fuel,
                  int axles, bool allTerrain, const std::string& terrain);

    virtual void executeRoute(const std::string& origin,
                              const std::string& destination) override;
    void displayVehicleInfo() const override;
    std::string getVehicleType() const override;
    double estimateArrivalTime(double distanceKm) const override;
};

class VAmphibiousCraft : virtual public ReliefVehicle {
protected:
    double hullDraft;
    bool hasWaterJet;
    std::string waterType;

public:
    VAmphibiousCraft();
    VAmphibiousCraft(const std::string& id, const std::string& name,
                     double maxPayload, double speed, double fuel,
                     double draft, bool waterJet, const std::string& water);

    virtual void executeRoute(const std::string& origin,
                              const std::string& destination) override;
    void displayVehicleInfo() const override;
    std::string getVehicleType() const override;
    double estimateArrivalTime(double distanceKm) const override;
};

// Diamond-resolved hybrid vehicle
class AmphibiousMobileMedicalUnit : public VGroundConvoy, public VAmphibiousCraft {
private:
    int medicalBeds;
    bool hasSurgicalBay;
    std::string currentMode; // "land" or "water"

public:
    AmphibiousMobileMedicalUnit();
    AmphibiousMobileMedicalUnit(const std::string& id, const std::string& name,
                                 double maxPayload, double speed, double fuel,
                                 int beds, bool surgical);

    void executeRoute(const std::string& origin,
                      const std::string& destination) override;
    void displayVehicleInfo() const override;
    std::string getVehicleType() const override;
    double estimateArrivalTime(double distanceKm) const override;

    void switchMode(const std::string& mode);
    void admitPatient(const std::string& patientInfo);
};

#endif // RELIEF_VEHICLES_H
