#include "Database.h"

// constructor when an object is created it ha sthe following as initials
Database::Database()
{
    table.resize(10);
    entryCount = 0;
    loadFromfile();
}

// hash function this calculates the bucket where we should store the key
int Database::hashFunction(const string &key, int capacity)
{
    unsigned long long hash = 0;
    for (unsigned char character : key)
    {
        hash += character;
    }
    return hash % capacity;
}

void Database::saveTofile()
{
    ofstream file("myredis.db");
    if (!file.is_open())
    {
        cerr << "Failed to save to database" << endl;
        return;
    }

    // we are going loop through all entries to find occupied ones
    for (const Entry &entry : table)
    {
        if (entry.state == State::OCCUPIED)
        {
            file << quoted(entry.key) << " " << quoted(entry.value) << endl;
        }
    }
    file.close();
}
void Database::loadFromfile()
{
    ifstream file("myredis.db");
    if (!file.is_open())
    {
        cerr << "Failed to load file" << endl;
        return;
    }

    string key;
    string value;

    // loop through all content

    while (file >> quoted(key) >> quoted(value))
    {
        insertIntoTable(table, key, value);
        entryCount++;
    }
    file.close();

    cout << "Successfully restored" << endl;
}

void Database::appendTOAOF(const string &command)
{
    ofstream file("myredis.aof", ios::app);
    if (!file.is_open())
    {
        cerr << "Failed to load file" << endl;
        return;
    }

    file << command << endl;
    file.close();
}

// insert in to the table - it handles inserting an entry into a specified table. used wen rehashing and line probin
void Database::insertIntoTable(vector<Entry> &target, const string &key, const string &value)
{
    int index = hashFunction(key, target.size());
    for (int i = 0; i < target.size(); i++)
    {
        int position = (index + i) % target.size();
        if (target[position].state != State::OCCUPIED)
        {
            target[position].key = key;
            target[position].value = value;
            target[position].state = State::OCCUPIED;
            return; // return to the loop
        }
    }
}

// resize Table this will double our capacity and reinserts only occupied entries

void Database::resizeTable()
{
    vector<Entry> oldTable = table;

    vector<Entry> newTable(table.size() * 2); // new table has new size
    for (const auto &entry : oldTable)
    {
        if (entry.state == State::OCCUPIED)
        {
            insertIntoTable(newTable, entry.key, entry.value);
        }
    }
    table.swap(newTable);
    cout << "Table resized to " << table.size() << " buckets!" << endl;
}

// SET FXN
void Database::set(const string &key, const string &value)
{
    int index = hashFunction(key, table.size());
    int firstDeleted = -1;
    int firstEmpty = -1; // -1 means " NOT" like we are moving fro 0 to tablesize -1

    // search for existing key or avaliable bucket
    for (int i = 0; i < table.size(); i++)
    {
        int position = (index + i) % table.size();
        if (table[position].state == State::EMPTY)
        {
            firstEmpty = position;
            break;
        }
        if (table[position].state == State::DELETED)
        {
            if (firstDeleted == -1)
            {
                firstDeleted = position;
            }
        }
        else if (table[position].key == key)
        {
            table[position].value = value;
            cout << "Updated: " << key << endl;
            saveTofile();
            return;
        }
    }
    // check load factor before inserting
    double loadFactor = static_cast<double>(entryCount) / table.size();

    if (loadFactor > MAX_LOAD_FACTOR)
    {
        resizeTable();
        insertIntoTable(table, key, value);

        entryCount++;
        cout << "Stored: " << key << endl;
        return;
    }

    // prefer reusing a deleted bucket
    int position = (firstDeleted != -1) ? firstDeleted : firstEmpty;

    if (position == -1)
    {
        resizeTable();
        insertIntoTable(table, key, value);
    }
    else
    {
        table[position].key = key;
        table[position].value = value;
        table[position].state = State::OCCUPIED;
    }
    entryCount++;
    cout << "Stored: " << key << endl;
    ostringstream command;
    command << "SET" << quoted(key) << " " << quoted(value) << endl;
    appendTOAOF(command.str());
    saveTofile();
}

// GET FXN search for a key, skips tombstone and returns it's value
void Database::get(const string &key)
{
    int index = hashFunction(key, table.size());

    for (int i = 0; i < table.size(); i++)
    {
        int position = (index + i) % table.size();

        if (table[position].state == State::EMPTY)
        {
            break;
        }

        if (table[position].state == State::DELETED)
        {
            continue;
        }

        if (table[position].key == key)
        {
            cout << "Value: " << table[position].value << endl;
            return;
        }
    }

    cout << "Key not found!" << endl;
}
// DEL FXN
void Database::del(const string &key)
{
    int index = hashFunction(key, table.size());
    for (int i = 0; i < table.size(); i++)
    {
        int position = (index + i) % table.size();
        if (table[position].state == State::EMPTY)
        {
            break;
        }
        if (table[position].state == State::OCCUPIED && table[position].key == key)
        {
            table[position].key.clear();
            table[position].value.clear();
            table[position].state = State::DELETED;

            entryCount--;
            cout << "Deleted: " << key << endl;
            saveTofile();

            ostringstream command;
            command << "DEL " << quoted(key);
            appendTOAOF(command.str());

            return;
        }
    }
}

void Database::display()
{
    cout << "\n--- DATABASE STORAGE ---\n";

    for (int i = 0; i < table.size(); i++)
    {
        cout << "Bucket " << i << ": ";

        if (table[i].state == State::OCCUPIED)
        {
            cout << table[i].key << " -> " << table[i].value;
        }
        else if (table[i].state == State::DELETED)
        {
            cout << "DELETED (TOMBSTONE)";
        }
        else
        {
            cout << "EMPTY";
        }
        cout << endl;
    }

    cout << "\nEntries: " << entryCount << endl;
    cout << "Capacity: " << table.size() << endl;
    cout << "LoadFactor: " << static_cast<double>(entryCount) / table.size() << endl;
}
