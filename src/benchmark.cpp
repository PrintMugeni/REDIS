#include <iostream>
#include <unordered_map>
#include <string>
#include <chrono>

using namespace std;
using namespace chrono;

int main()
{
    unordered_map<string, string> database;
    const int TOTAL = 100000;

    // START INSERTION TIMER

    auto start = high_resolution_clock::now();
    for (int i = 0; i < TOTAL; i++)
    {
        database["key" + to_string(i)] = "value" + to_string(i);
    }
    auto end = high_resolution_clock::now();

    auto insertionTime = duration_cast<microseconds>(end - start);
    cout << "Insertion time: " << insertionTime.count() << "microseconds" << endl;

    // START SEARCH TIMER
    start = high_resolution_clock::now();

    for (int i = 0; i < TOTAL; i++)
    {
        auto result = database.find("key" + to_string(i));
        if (result == database.end())
        {
            cout << "Key missing!" << endl;
            return 1;
        }
    }
    end = high_resolution_clock::now();
    auto searchTime = duration_cast<microseconds>(end - start);

    cout << "Search time: " << searchTime.count() << "microseconds" << endl;
    cout << "Database size: " << database.size() << endl;

    return 0;
}