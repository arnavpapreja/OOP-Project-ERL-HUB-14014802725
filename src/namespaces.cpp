// ============================================================================
// ERL-HUB: Unit I - Implementation of Namespaces, Overloading, Call Semantics
// ============================================================================
#include "namespaces.h"
#include <iostream>
#include <algorithm>

namespace ReliefOps {

    namespace Logistics {

        // Overload 1: Volume-based payload allocation
        double allocateSupplies(double volumeAvailable, double volumePerUnit, int unitsRequested) {
            double volumeNeeded = volumePerUnit * unitsRequested;
            if (volumeNeeded <= volumeAvailable) {
                std::cout << "[Logistics] Allocated " << unitsRequested
                          << " units (volume-based). Volume used: " << volumeNeeded << " m^3\n";
                return volumeNeeded;
            } else {
                int maxUnits = static_cast<int>(volumeAvailable / volumePerUnit);
                std::cout << "[Logistics] Partial allocation: " << maxUnits
                          << " of " << unitsRequested << " units (volume constraint)\n";
                return maxUnits * volumePerUnit;
            }
        }

        // Overload 2: Priority emergency medical triage allocation
        double allocateSupplies(int priorityLevel, double weightKg, const std::string& supplyType) {
            double multiplier = 1.0;
            if (priorityLevel == 1) multiplier = 2.0;       // Critical
            else if (priorityLevel == 2) multiplier = 1.5;   // Urgent
            // else normal

            double allocated = weightKg * multiplier;
            std::cout << "[Logistics] Triage allocation for '" << supplyType
                      << "' (priority " << priorityLevel << "): " << allocated << " kg\n";
            return allocated;
        }

        // Overload 3: Simple count-based allocation
        int allocateSupplies(int totalAvailable, int requested) {
            int allocated = std::min(totalAvailable, requested);
            std::cout << "[Logistics] Count allocation: " << allocated
                      << " of " << requested << " requested (available: "
                      << totalAvailable << ")\n";
            return allocated;
        }

        // Call by reference: update stock in-place
        void updateStockInventory(int& currentStock, int dispatched) {
            if (dispatched > currentStock) {
                std::cout << "[Logistics] WARNING: Cannot dispatch " << dispatched
                          << " units, only " << currentStock << " available.\n";
                dispatched = currentStock;
            }
            currentStock -= dispatched;
            std::cout << "[Logistics] Stock updated. Remaining: " << currentStock << "\n";
        }

        // Return by reference: direct access to fuel level
        double& getMissionFuelLevel(double& fuelTank) {
            return fuelTank;
        }

        // Dispatch routing evaluation
        void evaluateRoute(const std::string& origin, const std::string& destination,
                           double distanceKm, bool isDamaged) {
            std::cout << "[Routing] " << origin << " -> " << destination
                      << " (" << distanceKm << " km)";
            if (isDamaged) {
                std::cout << " [DAMAGED CORRIDOR - Alternate route required]";
            }
            std::cout << "\n";
        }
    }

    namespace Inventory {

        void restockSupplies(InventoryRecord& record, int additionalUnits) {
            record.quantity += additionalUnits;
            std::cout << "[Inventory] Restocked " << categoryToString(record.category)
                      << " at " << record.location << ". New quantity: "
                      << record.quantity << "\n";
        }

        void consumeSupplies(InventoryRecord& record, int unitsUsed) {
            if (unitsUsed > record.quantity) {
                std::cout << "[Inventory] WARNING: Insufficient "
                          << categoryToString(record.category) << " stock!\n";
                unitsUsed = record.quantity;
            }
            record.quantity -= unitsUsed;
            std::cout << "[Inventory] Consumed " << unitsUsed << " units of "
                      << categoryToString(record.category) << ". Remaining: "
                      << record.quantity << "\n";
        }
    }

} // namespace ReliefOps
