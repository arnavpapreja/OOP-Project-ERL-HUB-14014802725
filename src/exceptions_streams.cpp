// ============================================================================
// ERL-HUB: Unit IV - Implementation of File Streams, STL Analytics
// ============================================================================
#include "exceptions_streams.h"
#include <cstring>
#include <numeric>

// ============================================================================
// TransitLogManager Implementation (Binary File I/O with rollback)
// ============================================================================
TransitLogManager::TransitLogManager(const std::string& path) : logFilePath(path) {
    // Create file if it doesn't exist
    std::ofstream createFile(logFilePath, std::ios::binary | std::ios::app);
    createFile.close();
}

void TransitLogManager::writeEntry(const TransitLogEntry& entry) {
    std::ofstream file(logFilePath, std::ios::binary | std::ios::app);
    if (!file) {
        throw std::runtime_error("Failed to open transit log file for writing");
    }
    file.write(reinterpret_cast<const char*>(&entry), sizeof(TransitLogEntry));
    file.close();
    std::cout << timestamp << " Transit log entry written for vehicle '"
              << entry.vehicleID << "'\n";
}

std::vector<TransitLogEntry> TransitLogManager::readAllEntries() {
    std::vector<TransitLogEntry> entries;
    std::ifstream file(logFilePath, std::ios::binary);
    if (!file) return entries;

    TransitLogEntry entry;
    while (file.read(reinterpret_cast<char*>(&entry), sizeof(TransitLogEntry))) {
        entries.push_back(entry);
    }
    file.close();
    return entries;
}

TransitLogEntry TransitLogManager::readEntry(int index) {
    std::ifstream file(logFilePath, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Failed to open transit log file for reading");
    }

    // Use seekg() to jump to specific entry
    file.seekg(static_cast<std::streampos>(index) * sizeof(TransitLogEntry), std::ios::beg);

    TransitLogEntry entry;
    if (!file.read(reinterpret_cast<char*>(&entry), sizeof(TransitLogEntry))) {
        throw std::runtime_error("Invalid entry index in transit log");
    }
    file.close();
    return entry;
}

void TransitLogManager::rollbackEntries(int count) {
    std::fstream file(logFilePath, std::ios::binary | std::ios::in | std::ios::out);
    if (!file) {
        throw std::runtime_error("Failed to open transit log file for rollback");
    }

    // Get file size
    file.seekg(0, std::ios::end);
    std::streampos fileSize = file.tellg();
    int totalEntries = static_cast<int>(fileSize) / sizeof(TransitLogEntry);

    if (count > totalEntries) count = totalEntries;

    // Close file before rewriting
    file.close();

    // Read valid entries, rewrite file
    std::vector<TransitLogEntry> entries = readAllEntries();
    int newCount = totalEntries - count;

    std::ofstream outFile(logFilePath, std::ios::binary | std::ios::trunc);
    for (int i = 0; i < newCount; ++i) {
        outFile.write(reinterpret_cast<const char*>(&entries[i]), sizeof(TransitLogEntry));
    }
    outFile.close();

    std::cout << timestamp << " Rolled back " << count << " entries. "
              << "Remaining: " << newCount << "\n";
}

void TransitLogManager::displayAllEntries() {
    auto entries = readAllEntries();
    std::cout << manifestSeparator
              << "  TRANSIT LOG - " << entries.size() << " entries\n"
              << manifestSeparator;

    std::cout << std::left
              << TableColumn(14) << "Vehicle"
              << TableColumn(18) << "Origin"
              << TableColumn(18) << "Destination"
              << TableColumn(10) << "Weight"
              << TableColumn(6) << "Pri"
              << TableColumn(6) << "Done" << "\n"
              << rowSeparator;

    for (const auto& e : entries) {
        std::cout << std::left
                  << std::setw(14) << e.vehicleID
                  << std::setw(18) << e.origin
                  << std::setw(18) << e.destination
                  << std::setw(10) << std::fixed << std::setprecision(1) << e.cargoWeight
                  << std::setw(6) << e.priorityLevel
                  << std::setw(6) << (e.completed ? "YES" : "NO") << "\n";
    }
    std::cout << manifestSeparator;
}

int TransitLogManager::getEntryCount() {
    std::ifstream file(logFilePath, std::ios::binary | std::ios::ate);
    if (!file) return 0;
    return static_cast<int>(file.tellg()) / sizeof(TransitLogEntry);
}

TransitLogEntry TransitLogManager::createEntry(const std::string& vID,
                                                const std::string& orig,
                                                const std::string& dest,
                                                double weight, int priority,
                                                bool completed) {
    TransitLogEntry entry;
    std::memset(&entry, 0, sizeof(entry));
    std::strncpy(entry.vehicleID, vID.c_str(), sizeof(entry.vehicleID) - 1);
    std::strncpy(entry.origin, orig.c_str(), sizeof(entry.origin) - 1);
    std::strncpy(entry.destination, dest.c_str(), sizeof(entry.destination) - 1);
    entry.cargoWeight = weight;
    entry.priorityLevel = priority;
    entry.timestamp = std::time(nullptr);
    entry.completed = completed;
    return entry;
}

// ============================================================================
// FleetAnalytics Implementation (STL containers + algorithms)
// ============================================================================
void FleetAnalytics::recordDispatch(const DispatchItem& item) {
    dispatchHistory.push_back(item);
    destinationFrequency[item.destination]++;
    destinationTonnage[item.destination] += item.weightKg / 1000.0;
}

void FleetAnalytics::sortByUrgency() {
    UrgentMedicalSorter sorter;
    std::sort(dispatchHistory.begin(), dispatchHistory.end(), sorter);
}

void FleetAnalytics::displayDispatchHistory(std::ostream& os) const {
    os << manifestSeparator
       << "  DISPATCH HISTORY (" << dispatchHistory.size() << " records)\n"
       << manifestSeparator;

    os << std::left
       << std::setw(30) << "Description"
       << std::setw(10) << "Urgency"
       << std::setw(12) << "Weight(kg)"
       << std::setw(20) << "Destination" << "\n"
       << rowSeparator;

    // std::for_each with lambda for display
    std::for_each(dispatchHistory.begin(), dispatchHistory.end(),
        [&os](const DispatchItem& item) {
            os << std::left
               << std::setw(30) << item.description
               << std::setw(10) << item.urgency
               << std::setw(12) << std::fixed << std::setprecision(1) << item.weightKg
               << std::setw(20) << item.destination << "\n";
        });

    os << manifestSeparator;
}

void FleetAnalytics::displayDestinationStats(std::ostream& os) const {
    os << "\n=== Destination Statistics ===\n";
    for (const auto& pair : destinationFrequency) {
        auto it = destinationTonnage.find(pair.first);
        double tonnage = (it != destinationTonnage.end()) ? it->second : 0.0;
        os << "  " << std::left << std::setw(25) << pair.first
           << " Dispatches: " << std::setw(5) << pair.second
           << " Tonnage: " << std::fixed << std::setprecision(2) << tonnage << " t\n";
    }
}

void FleetAnalytics::applyToAll(std::function<void(DispatchItem&)> func) {
    std::for_each(dispatchHistory.begin(), dispatchHistory.end(), func);
}

std::string FleetAnalytics::getMostFrequentDestination() const {
    std::string maxDest = "None";
    int maxCount = 0;
    for (const auto& pair : destinationFrequency) {
        if (pair.second > maxCount) {
            maxCount = pair.second;
            maxDest = pair.first;
        }
    }
    return maxDest;
}

double FleetAnalytics::getTotalDispatchedWeight() const {
    double total = 0.0;
    std::for_each(dispatchHistory.begin(), dispatchHistory.end(),
        [&total](const DispatchItem& item) {
            total += item.weightKg;
        });
    return total;
}

size_t FleetAnalytics::getDispatchCount() const {
    return dispatchHistory.size();
}
