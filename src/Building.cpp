#include "Building.h"
#include "StringUtil.h"

using namespace std;
using namespace scn;

int Building::FindPlaceBuilding(const vector<Building>& buildings, const string& name) {
    int i = 0;
    int compare = 0;
    for (; i < buildings.size(); ++i) {
        compare = CompareStrings(name, buildings.at(i).GetName());
        if (compare == 0) {
            return -1;
        } else if (compare < 0) {
            break;
        }
    }

    return i;
}

Building::Building(const string& name) : name(name) {

}

const string& Building::GetName() const {
    return name;
}
