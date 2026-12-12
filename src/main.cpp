#include <iostream>
#include "list.h"
#include "loader.h"
#include "validator.h"
#include "feature.h"
using namespace std;

int main() {
    PaperList* list = list_create();

    int loaded = loadRecords("data/records.csv", list);
    if (loaded < 0) {
        cout << "Could not load records" << endl;
        list_destroy(list);
        return 1;
    }
    cout << "Loaded " << loaded << " papers" << endl;

    int bad = checkEdgesFile("data/edges.csv", list);
    cout << "Invalid edges: " << bad << endl;

    runFeature(list);

    list_destroy(list);
    return 0;
}
