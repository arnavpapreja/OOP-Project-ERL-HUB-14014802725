// ============================================================================
// ERL-HUB: Unit IV - Custom Exceptions, File Streams, Templates, STL,
//          Functors, Custom I/O Manipulators
// ============================================================================
#ifndef EXCEPTIONS_STREAMS_H
#define EXCEPTIONS_STREAMS_H

#include <exception>
#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <functional>
#include <iomanip>
#include <ctime>
#include <sstream>

// ============================================================================
// Custom Exception Classes (derived from std::exception)
// ============================================================================

class CargoOverweightException : public std::exception {
private:
    std::string message;
    double currentWeight;
    double maxWeight;

public:
    CargoOverweightException(double current, double max)
        : currentWeight(current), maxWeight(max) {
        std::ostringstream oss;
        oss << "CargoOverweightException: Payload " << current
            << " kg exceeds maximum " << max << " kg (excess: "
            << (current - max) << " kg)";
        message = oss.str();
    }

    const char* what() const noexcept override {
        return message.c_str();
    }

    double getExcess() const { return currentWeight - maxWeight; }
};

class FuelDepletionException : public std::exception {
private:
    std::string message;
    double currentFuel;
    double requiredFuel;

public:
    FuelDepletionException(double current, double required)
        : currentFuel(current), requiredFuel(required) {
        std::ostringstream oss;
        oss << "FuelDepletionException: Fuel at " << current
            << "% but " << required << "% needed for mission (deficit: "
            << (required - current) << "%)";
        message = oss.str();
    }

    const char* what() const noexcept override {
        return message.c_str();
    }

    double getDeficit() const { return requiredFuel - currentFuel; }
};

class DamagedCorridorException : public std::exception {
private:
    std::string message;
    std::string corridorName;
    int damageLevel;

public:
    DamagedCorridorException(const std::string& corridor, int damage)
        : corridorName(corridor), damageLevel(damage) {
        std::ostringstream oss;
        oss << "DamagedCorridorException: Route '" << corridor
            << "' is damaged (severity: " << damage << "/10). "
            << "Rerouting required.";
        message = oss.str();
    }

    const char* what() const noexcept override {
        return message.c_str();
    }

    const std::string& getCorridor() const { return corridorName; }
    int getDamageLevel() const { return damageLevel; }
};

// ============================================================================
// Generic Template Class: PriorityDispatchQueue<T>
// ============================================================================
template <typename T>
class PriorityDispatchQueue {
private:
    struct QueueItem {
        T data;
        int priority; // Lower = higher priority (1 = most urgent)

        bool operator<(const QueueItem& other) const {
            return priority < other.priority;
        }
    };

    std::vector<QueueItem> items;

public:
    void enqueue(const T& item, int priority) {
        items.push_back({item, priority});
        std::sort(items.begin(), items.end());
    }

    T dequeue() {
        if (items.empty()) {
            throw std::runtime_error("PriorityDispatchQueue: Queue is empty!");
        }
        T front = items.front().data;
        items.erase(items.begin());
        return front;
    }

    const T& peek() const {
        if (items.empty()) {
            throw std::runtime_error("PriorityDispatchQueue: Queue is empty!");
        }
        return items.front().data;
    }

    bool empty() const { return items.empty(); }
    size_t size() const { return items.size(); }

    void displayAll(std::ostream& os) const {
        os << "=== Priority Dispatch Queue (" << items.size() << " items) ===\n";
        for (const auto& item : items) {
            os << "  [P" << item.priority << "] " << item.data << "\n";
        }
    }
};

// ============================================================================
// Custom Functor: UrgentMedicalSorter
// Sorts dispatch items by urgency for medical triage
// ============================================================================
struct DispatchItem {
    std::string description;
    int urgency;        // 1=Critical, 2=High, 3=Medium, 4=Low
    double weightKg;
    std::string destination;

    friend std::ostream& operator<<(std::ostream& os, const DispatchItem& item) {
        os << item.description << " [Urgency:" << item.urgency
           << ", " << item.weightKg << "kg -> " << item.destination << "]";
        return os;
    }
};

class UrgentMedicalSorter {
public:
    bool operator()(const DispatchItem& a, const DispatchItem& b) const {
        if (a.urgency != b.urgency)
            return a.urgency < b.urgency;  // Lower urgency number = more urgent
        return a.weightKg > b.weightKg;     // Heavier cargo first within same urgency
    }
};

// ============================================================================
// Custom Stream Manipulators for Tabular Manifest Printing
// ============================================================================

// Column width manipulator
struct TableColumn {
    int width;
    char fill;
    TableColumn(int w, char f = ' ') : width(w), fill(f) {}
};

inline std::ostream& operator<<(std::ostream& os, const TableColumn& col) {
    os << std::setw(col.width) << std::setfill(col.fill);
    return os;
}

// Manifest header separator
inline std::ostream& manifestSeparator(std::ostream& os) {
    os << std::setfill('=') << std::setw(72) << "" << std::setfill(' ') << "\n";
    return os;
}

// Manifest row separator
inline std::ostream& rowSeparator(std::ostream& os) {
    os << std::setfill('-') << std::setw(72) << "" << std::setfill(' ') << "\n";
    return os;
}

// Timestamp manipulator
inline std::ostream& timestamp(std::ostream& os) {
    std::time_t t = std::time(nullptr);
    std::tm* tm_ptr = std::localtime(&t);
    char buffer[64];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_ptr);
    os << "[" << buffer << "]";
    return os;
}

// ============================================================================
// Transit Log Manager: Binary file stream operations
// Persistent file logging with seekp()/seekg() rollback support
// ============================================================================
struct TransitLogEntry {
    char vehicleID[32];
    char origin[64];
    char destination[64];
    double cargoWeight;
    int priorityLevel;
    time_t timestamp;
    bool completed;
};

class TransitLogManager {
private:
    std::string logFilePath;

public:
    TransitLogManager(const std::string& path);

    // Write a transit log entry (binary)
    void writeEntry(const TransitLogEntry& entry);

    // Read all entries
    std::vector<TransitLogEntry> readAllEntries();

    // Read entry at specific index
    TransitLogEntry readEntry(int index);

    // Rollback: remove last N entries using seekp()
    void rollbackEntries(int count);

    // Display all entries formatted
    void displayAllEntries();

    // Get total entry count
    int getEntryCount();

    // Create a TransitLogEntry from parameters
    static TransitLogEntry createEntry(const std::string& vID,
                                       const std::string& orig,
                                       const std::string& dest,
                                       double weight, int priority,
                                       bool completed);
};

// ============================================================================
// STL-based Analytics: Fleet Manager using containers & algorithms
// ============================================================================
class FleetAnalytics {
private:
    // STL containers
    std::vector<DispatchItem> dispatchHistory;
    std::unordered_map<std::string, int> destinationFrequency;
    std::unordered_map<std::string, double> destinationTonnage;

public:
    void recordDispatch(const DispatchItem& item);

    // STL algorithms
    void sortByUrgency();
    void displayDispatchHistory(std::ostream& os) const;
    void displayDestinationStats(std::ostream& os) const;

    // std::for_each with lambda
    void applyToAll(std::function<void(DispatchItem&)> func);

    // Find most frequent destination
    std::string getMostFrequentDestination() const;

    // Get total dispatched weight
    double getTotalDispatchedWeight() const;

    size_t getDispatchCount() const;
};

#endif // EXCEPTIONS_STREAMS_H
