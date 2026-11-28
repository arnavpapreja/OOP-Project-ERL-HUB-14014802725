# ERL-HUB: Post-Earthquake Multi-Agency Emergency Relief Logistics Hub

**Subject:** Object-Oriented Programming Using C++ (CIC-211)  
**Project Option:** Option 2 — ERL-HUB

---

## Domain

Following a major seismic disaster, national disaster response forces (NDRF), paramilitary relief convoys, and emergency medical teams establish regional field distribution hubs. This system manages heterogeneous transport agents (trucks, helicopters, quadcopters, amphibious boats), allocates critical supplies (ration kits, trauma medicine, clean water, thermal blankets), and ensures reliable dispatch routing amid damaged infrastructure.

---

## Project Structure

```
oops project/
├── include/
│   ├── namespaces.h           # Unit I: Namespaces, inline functions, declarations
│   ├── relief_cargo.h         # Unit II: Classes, operators, friend class
│   ├── relief_vehicles.h      # Unit III: Inheritance, containership, diamond
│   └── exceptions_streams.h   # Unit IV: Exceptions, templates, STL, streams
├── src/
│   ├── namespaces.cpp         # Unit I: Implementation
│   ├── relief_cargo.cpp       # Unit II: Implementation
│   ├── relief_vehicles.cpp    # Unit III: Implementation
│   ├── exceptions_streams.cpp # Unit IV: Implementation
│   └── main.cpp               # Main driver with interactive menu
├── obj/                       # Object files (generated)
├── Makefile                   # Build system
├── erl_hub.exe                # Compiled executable (Windows)
└── README.md                  # This file
```

---

## How to Compile and Run

### Windows (MinGW g++)
```bash
g++ -std=c++17 -Wall -Wextra -I include -c src/namespaces.cpp -o obj/namespaces.o
g++ -std=c++17 -Wall -Wextra -I include -c src/relief_cargo.cpp -o obj/relief_cargo.o
g++ -std=c++17 -Wall -Wextra -I include -c src/relief_vehicles.cpp -o obj/relief_vehicles.o
g++ -std=c++17 -Wall -Wextra -I include -c src/exceptions_streams.cpp -o obj/exceptions_streams.o
g++ -std=c++17 -Wall -Wextra -I include -c src/main.cpp -o obj/main.o
g++ -std=c++17 -o erl_hub.exe obj/*.o
./erl_hub.exe
```

### Linux / macOS (make)
```bash
make
./erl_hub
```

---

## Syllabus Coverage

### Unit I — Core Foundations & Call Semantics
- **Namespaces:** `ReliefOps::Logistics` and `ReliefOps::Inventory`
- **Inline functions:** `computeDistance()`, `estimateTravelTime()`, `payloadUtilization()`
- **Function overloading:** `allocateSupplies()` — 3 overloads (volume-based, priority triage, count-based)
- **Call by reference:** `updateStockInventory()` modifies stock in-place
- **Return by reference:** `getMissionFuelLevel()` returns reference to fuel variable
- **Friend class:** `IncidentCommander` accesses private members of `ReliefCargo`

### Unit II — Encapsulation, Dynamic Memory & Operator Overloading
- **Classes:** `ReliefCargo`, `DistributionDepot`, `TransportManifest`
- **Static members/functions:** `totalCargoCreated`, `totalDispatchedTonnage`, `totalActiveDepots`
- **Dynamic memory:** `char* manifestID` (new/delete), `TransportManifest` with dynamic array growth
- **Copy constructor:** Deep copy for `ReliefCargo` and `TransportManifest`
- **Operator overloading:** `+=` (restock), `-=` (deduct), `==` (verify manifest), `<<` and `>>` (I/O)

### Unit III — Inheritance, Containership & Polymorphism
- **Abstract base class:** `ReliefVehicle` with pure virtual functions `executeRoute()`, `displayVehicleInfo()`, etc.
- **Derived classes:** `GroundConvoy`, `AerialTransport`, `AmphibiousCraft`
- **Diamond inheritance:** `VGroundConvoy` ← (virtual) `ReliefVehicle` → (virtual) `VAmphibiousCraft` → `AmphibiousMobileMedicalUnit`
- **Containership:** `GPSBeacon` and `EmergencyLifeSupportUnit` composed inside vehicle classes
- **Runtime polymorphism:** `vector<ReliefVehicle*>` fleet with vtable dispatch
- **Virtual destructor:** Proper cleanup during polymorphic deletion

### Unit IV — Streams, Persistence, Exception Safety & STL
- **Custom exceptions:** `CargoOverweightException`, `FuelDepletionException`, `DamagedCorridorException` (all from `std::exception`)
- **Binary file streams:** `TransitLogManager` using `std::fstream` for serialization with `seekp()`/`seekg()` rollback
- **Template class:** `PriorityDispatchQueue<T>` — generic priority queue
- **STL containers:** `std::vector`, `std::unordered_map`
- **STL algorithms:** `std::sort`, `std::for_each` with lambdas
- **Custom functor:** `UrgentMedicalSorter`
- **Custom I/O manipulators:** `manifestSeparator`, `rowSeparator`, `timestamp`, `TableColumn`

---

## Interactive Menu

The program provides an interactive menu:
1. **Unit I demo** — Namespaces, function overloading, call semantics
2. **Unit II demo** — Encapsulation, operators, dynamic memory
3. **Unit III demo** — Inheritance hierarchy, polymorphism, diamond resolution
4. **Unit IV demo** — Exceptions, binary streams, templates, STL analytics
5. **Run ALL** — Execute all demonstrations sequentially
0. **Exit**
