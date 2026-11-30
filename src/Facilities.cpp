#include <iostream>
#include <utility>

#include "Facilities.h"
#include "StringUtil.h"

using namespace std;
using namespace scn;

Facilities::Facilities(int buckets) : buckets(buckets), hashTable(buckets, nullptr) {
    
}

void Facilities::ViewFacilities() const {
    if (facilities.empty()) {
        cout << "No facilities available." << endl;
        return;
    }

    cout << "All Facilities:" << endl;

    for (const Facility& facility : facilities) {
        cout << "ID: " << facility.GetId() << endl;
        cout << "Name: " << facility.GetName() << endl;
        cout << "Building: " << facility.GetBuildingName() << endl;
        cout << "Category: " << facility.GetCategory() << endl;
        cout << "------------------------" << endl;
    }
}

void Facilities::ViewCategoryReport() const {
    bool found = false;
    
    vector<pair<string, vector<string>>> categories;

    for (const Facility& fac : facilities) {
        found = false;

        for (pair<string, vector<string>>& p : categories) {
            if (!EqualsIgnoreCase(fac.GetCategory(), p.first)) {
                continue;
            }

            found = true;
            p.second.push_back(fac.GetName());

            break;
        }

        if (!found) {
            categories.push_back(make_pair(fac.GetCategory(), vector<string>({fac.GetName()})));
        }
    }

    if (categories.empty()) {
        cout << "No facilities exist." << endl;
        return;
    }

    for (const pair<string, vector<string>>& p : categories) {
        cout << p.first << ": \n";
        for (const string& fac : p.second) {
            cout << "    " << fac << "\n";
        }
        cout << endl;
    }
}

bool Facilities::HandleSearchById() const {
    string searchId;
    cout << "Enter facility ID: ";
    if (!getline(cin, searchId)) {
        cout << "\nInput ended. Goodbye." << endl;
        return false;
    }

    int hash = HashId(searchId);
    Facility* fac = nullptr;

    if (hash < buckets) {
        fac = hashTable.at(hash);
    }

    if (!fac) {
        cout << "Facility not found." << endl;
        return 0;
    }

    cout << "Facility found:" << endl;
    cout << "ID: " << fac->GetId() << endl;
    cout << "Name: " << fac->GetName() << endl;
    cout << "Building: " << fac->GetBuildingName() << endl;
    cout << "Category: " << fac->GetCategory() << endl;

    return true;
}

bool Facilities::HandleSearchByName() const {
    string searchName;
    cout << "Enter facility name: ";
    if (!getline(cin, searchName)) {
        cout << "\nInput ended. Goodbye." << endl;
        return false;
    }

    for (const Facility& fac : facilities) {
        if (EqualsIgnoreCase(fac.GetName(), searchName)) {
            continue;
        }

        cout << "Facility found:" << endl;
        cout << "ID: " << fac.GetId() << endl;
        cout << "Name: " << fac.GetName() << endl;
        cout << "Building: " << fac.GetBuildingName() << endl;
        cout << "Category: " << fac.GetCategory() << endl;

        break;
    }

    return true;
}

bool Facilities::HandleSearchByCategory() const {
    bool found = false;
    
    string searchCategory;
    cout << "Enter facility category: ";
    if (!getline(cin, searchCategory)) {
        cout << "\nInput ended. Goodbye." << endl;
        return false;
    }

    for (const Facility& fac : facilities) {
        if (!EqualsIgnoreCase(fac.GetCategory(), searchCategory)) {
            continue;
        }

        if (!found) {
            cout << "Facilities found:\n\n" << flush;
            found = true;
        }

        cout << "ID: " << fac.GetId() << "\n";
        cout << "Name: " << fac.GetName() << "\n";
        cout << "Building: " << fac.GetBuildingName() << "\n";
        cout << "Category: " << fac.GetCategory() << "\n\n" << flush;
    }

    return true;
}

void Facilities::ReadFacilities(ifstream& file, const vector<Building>& buildings) {
    int hash;
    
    string id;
    string name;
    string build;
    string cat;

    while (getline(file, id, '|') && getline(file, name, '|') && getline(file, build, '|') && getline(file, cat)) {
        if (id.front() != 'F') {
            continue;
        }

        hash = HashId(id);
        if (hashTable.at(hash) || Building::FindPlaceBuilding(buildings, build) != -1) {
            continue;
        }

        facilities.push_back(Facility(id, name, build, cat));
        hashTable.at(hash) = &facilities.back();

        if (static_cast<float>(facilities.size()) > (buckets * 0.8f)) {
            ResizeTable();
        }
    }
}

void Facilities::ResizeTable() {
    int hash;
    
    buckets *= 2;
    hashTable.clear();
    hashTable.resize(buckets);

    for (int i = 0; i < facilities.size(); ++i) {
        hash = HashId(facilities.at(i).GetId());

        if (hashTable.at(hash)) {
            continue;
        }

        hashTable.at(hash) = &facilities.at(i);
    }
}

int Facilities::HashId(const string& id) const {
    int result = 5381;
    for (int i = 0; i < id.length(); ++i) {
        result = result * 33 + id.at(i);
    }

    result %= buckets;

    return result;
}