#include "resource.h"

// Constructor that initializes all attributes, including available units
Resource::Resource(int id, ResourceType type, int totalUnits)
    : id(id), type(type), totalUnits(totalUnits), availableUnits(totalUnits) {}

// Constructor that initializes without totalUnits, should be set later
Resource::Resource(int id, ResourceType type)
    : id(id), type(type) {}

// Get the ID of the resource
int Resource::getId() const {
    return id;
}

// Get the total units of the resource
int Resource::getTotalUnits() const {
    return totalUnits;
}

// Get the currently available units of the resource
int Resource::getAvailableUnits() const {
    return availableUnits;
}

// Get the type of the resource
Resource::ResourceType Resource::getType() const {
    return type;
}

// Allocate units if available; return true if successful, false otherwise
bool Resource::allocate(int units) {
    QMutexLocker locker(&resourceMutex); // Lock mutex for thread safety
    if (units <= availableUnits) {
        availableUnits -= units; // Deduct allocated units
        return true;
    }
    return false; // Allocation failed due to insufficient available units
}

// Release units back to available pool
void Resource::release(int units) {
    QMutexLocker locker(&resourceMutex); // Lock mutex for thread safety
    availableUnits += units; // Add released units back to available pool
    if (availableUnits > totalUnits) {
        availableUnits = totalUnits; // Ensure available units do not exceed the total units
    }
}

// Set a new total for units
void Resource::setTotalUnits(int newTotalUnits) {
    totalUnits = newTotalUnits;
}

// Set a new available units value
void Resource::setAvailableUnits(int newAvailableUnits) {
    availableUnits = newAvailableUnits;
}
