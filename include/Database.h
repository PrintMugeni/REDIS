
#ifndef DATABASE_H
#define DATABASE_H

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <sstream>

using namespace std;

enum class State
{
    EMPTY,
    OCCUPIED,
    DELETED
};

struct Entry
{
    string key;
    string value;
    State state = State::EMPTY; // here it's initialized to empty default
};

class Database
{
private:
    // Internal Storage
    vector<Entry> table;

    // Number of records
    int entryCount;

    bool isReplaying = false;

    // Maximum load factor
    const double MAX_LOAD_FACTOR = 0.7;

    // Internal functions //methods
    int hashFunction(const string &key, int capacity);

    void insertIntoTable(vector<Entry> &target, const string &key, const string &value);

    void resizeTable();

    void saveTofile();
    void loadFromfile();
    void appendTOAOF(const string &command);
    void loadAOF();

public:
    // constructor
    Database();

    // Database command
    void set(const string &key, const string &value);
    void get(const string &key);
    void del(const string &key);
    void display();
    void rewriteAOF();
};

#endif