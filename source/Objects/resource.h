#ifndef RESOURCE_H
#define RESOURCE_H
#include <random>
#include <QString>
#include <QMutex>

/**
 * @class Resource
 * @brief Represents a resource with a limited number of units.
 *
 * The Resource class provides an interface for managing a resource that has a limited number of
 * units, such as a CD, printer, or plotter. The class allows for allocation and deallocation of
 * resource units and provides thread safety mechanisms to ensure that resource allocation is
 * handled correctly in a concurrent environment.
 */
class Resource {
public:
    /**
     * @enum ResourceType
     * @brief Defines the different types of resources.
     */
    enum ResourceType {
        CD,      /**< Represents a CD resource. */
        Printer, /**< Represents a printer resource. */
        Plotter  /**< Represents a plotter resource. */
    };

    /**
     * @brief Constructs a Resource object with a specified ID and type.
     *
     * @param id The unique identifier for the resource.
     * @param type The type of the resource (CD, Printer, or Plotter).
     */
    Resource(int id, ResourceType type);

    /**
     * @brief Constructs a Resource object with a specified ID, type, and total units.
     *
     * @param id The unique identifier for the resource.
     * @param type The type of the resource (CD, Printer, or Plotter).
     * @param totalUnits The total number of units available for this resource.
     */
    Resource(int id, ResourceType type, int totalUnits);

    /**
     * @brief Gets the unique identifier of the resource.
     *
     * @return The unique identifier of the resource.
     */
    int getId() const;

    /**
     * @brief Gets the total number of units of the resource.
     *
     * @return The total number of units of the resource.
     */
    int getTotalUnits() const;

    /**
     * @brief Gets the number of available units of the resource.
     *
     * @return The number of available units of the resource.
     */
    int getAvailableUnits() const;

    /**
     * @brief Gets the type of the resource.
     *
     * @return The type of the resource (CD, Printer, or Plotter).
     */
    ResourceType getType() const;

    /**
     * @brief Allocates a specified number of units of the resource.
     *
     * Attempts to allocate a given number of units. If there are enough units available,
     * the allocation is successful, and the function returns true. Otherwise, it returns false.
     *
     * @param units The number of units to allocate.
     * @return True if the allocation was successful, false otherwise.
     */
    bool allocate(int units);

    /**
     * @brief Releases a specified number of units of the resource.
     *
     * Decreases the number of allocated units by the given amount, making them available again.
     *
     * @param units The number of units to release.
     */
    void release(int units);

    /**
     * @brief Sets the total number of units of the resource.
     *
     * Changes the total number of units available for this resource. This function may be used
     * to increase or decrease the total capacity of the resource.
     *
     * @param newTotalUnits The new total number of units.
     */
    void setTotalUnits(int newTotalUnits);

    /**
     * @brief Sets the number of available units of the resource.
     *
     * Changes the number of available units to a specified value. This is typically used to reset
     * or adjust the availability of the resource.
     *
     * @param newAvailableUnits The new number of available units.
     */
    void setAvailableUnits(int newAvailableUnits);

private:
    int id;                    /**< The unique identifier of the resource. */
    int totalUnits;            /**< The total number of units available for this resource. */
    int availableUnits;        /**< The number of currently available units of this resource. */
    ResourceType type;         /**< The type of the resource (CD, Printer, Plotter). */
    QMutex resourceMutex;      /**< Mutex to ensure thread-safe operations on the resource. */
};

#endif // RESOURCE_H
