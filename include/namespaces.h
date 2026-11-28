// ============================================================================
// ERL-HUB: Post-Earthquake Multi-Agency Emergency Relief Logistics Hub
// Unit I - Namespaces, Inline Functions, Function Overloading, Call Semantics
// ============================================================================
#ifndef NAMESPACES_H
#define NAMESPACES_H

#include <string>
#include <iostream>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ---- UNIT I: Namespaces (ReliefOps::Logistics and ReliefOps::Inventory) ----

namespace ReliefOps {

    namespace Logistics {
        // Inline utility: Haversine distance between two GPS coordinates (km)
        inline double computeDistance(double lat1, double lon1, double lat2, double lon2) {
            const double R = 6371.0; // Earth radius in km
            double dLat = (lat2 - lat1) * M_PI / 180.0;
            double dLon = (lon2 - lon1) * M_PI / 180.0;
            double a = sin(dLat / 2) * sin(dLat / 2) +
                       cos(lat1 * M_PI / 180.0) * cos(lat2 * M_PI / 180.0) *
                       sin(dLon / 2) * sin(dLon / 2);
            double c = 2 * atan2(sqrt(a), sqrt(1 - a));
            return R * c;
        }

        // Inline utility: estimated travel time (hours) given distance and speed
        inline double estimateTravelTime(double distanceKm, double speedKmph) {
            return (speedKmph > 0) ? distanceKm / speedKmph : -1.0;
        }

        // Inline utility: payload capacity utilization percentage
        inline double payloadUtilization(double currentLoad, double maxCapacity) {
            return (maxCapacity > 0) ? (currentLoad / maxCapacity) * 100.0 : 0.0;
        }

        // --- FUNCTION OVERLOADING for supply allocation ---
        // Overload 1: Volume-based payload allocation
        double allocateSupplies(double volumeAvailable, double volumePerUnit, int unitsRequested);

        // Overload 2: Priority emergency medical triage allocation
        double allocateSupplies(int priorityLevel, double weightKg, const std::string& supplyType);

        // Overload 3: Simple count-based allocation
        int allocateSupplies(int totalAvailable, int requested);

        // --- CALL BY REFERENCE: update stock in-place ---
        void updateStockInventory(int& currentStock, int dispatched);

        // --- RETURN BY REFERENCE: get reference to mission parameter ---
        double& getMissionFuelLevel(double& fuelTank);

        // Dispatch routing evaluation
        void evaluateRoute(const std::string& origin, const std::string& destination,
                           double distanceKm, bool isDamaged);
    }

    namespace Inventory {
        // Track supply categories
        enum class SupplyCategory {
            RATION_KIT,
            TRAUMA_MEDICINE,
            CLEAN_WATER,
            THERMAL_BLANKET,
            FUEL,
            GENERAL
        };

        // Convert enum to string
        inline std::string categoryToString(SupplyCategory cat) {
            switch (cat) {
                case SupplyCategory::RATION_KIT:       return "Ration Kit";
                case SupplyCategory::TRAUMA_MEDICINE:   return "Trauma Medicine";
                case SupplyCategory::CLEAN_WATER:       return "Clean Water Tank";
                case SupplyCategory::THERMAL_BLANKET:   return "Thermal Blanket";
                case SupplyCategory::FUEL:              return "Fuel";
                case SupplyCategory::GENERAL:           return "General Supplies";
                default:                                return "Unknown";
            }
        }

        // Inline rapid stock check
        inline bool isStockCritical(int currentStock, int threshold = 10) {
            return currentStock < threshold;
        }

        // Inventory record structure
        struct InventoryRecord {
            SupplyCategory category;
            int quantity;
            double weightPerUnit; // kg
            std::string location;

            double totalWeight() const { return quantity * weightPerUnit; }
        };

        // Manage inventory updates via reference
        void restockSupplies(InventoryRecord& record, int additionalUnits);
        void consumeSupplies(InventoryRecord& record, int unitsUsed);
    }

} // namespace ReliefOps

#endif // NAMESPACES_H
