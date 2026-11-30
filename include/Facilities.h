#ifndef FACILITIES_H
#define FACILITIES_H

#include <vector>
#include <fstream>

#include "Facility.h"
#include "Building.h"

class Facilities {
    public:
        Facilities(int buckets);

        void ViewFacilities() const;
        void ViewCategoryReport() const;

        bool HandleSearchById() const;
        bool HandleSearchByName() const;
        bool HandleSearchByCategory() const;

        void ReadFacilities(std::ifstream& file, const std::vector<Building>& buildings);
    private:
        int count;
        int buckets;
        std::vector<Facility> facilities;
        std::vector<Facility*> hashTable;

        // Uses DJB2 hash method
        int HashId(const std::string& id) const;

        void ResizeTable();
};

#endif // FACILITIES_H
