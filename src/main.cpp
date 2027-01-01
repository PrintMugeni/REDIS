#include "Database.h"

#include <sstream>
#include <algorithm>
#include <cctype>

int main()
{
    // create database object
    Database myDatabase; // from database.h

    string line;
    string command;
    string key;
    string value;

    cout << "Welcome to Redis!" << endl;
    cout << "Type HELP to see available commands" << endl;

    // keep terminal running until EXIST
    while (true)
    {
        cout << "redis> ";

        // read the complete line
        getline(cin, line);

        // extract  command
        stringstream input(line);

        input >> command;
        // ignore empty

        if (command.empty())
        {
            continue;
        }
        // convert command to uppercase
        transform(command.begin(), command.end(), command.begin(), [](unsigned char c)
                  { return toupper(c); });

        if (command == "SET")
        {
            key.clear();
            value.clear();

            input >> key;

            getline(input, value);

            // Remove leading spaces from value
            size_t start = value.find_first_not_of(" \t");

            if (key.empty() || start == string::npos)
            {
                cout << "ERR: Usage SET key value" << endl;
                continue;
            }

            value = value.substr(start);

            myDatabase.set(key, value);
        }
        // GET COMMAND
        else if (command == "GET")
        {
            key.clear();
            input >> key;

            if (key.empty())
            {
                cout << "ERR: Usage GET Key " << endl;
                continue;
            }

            myDatabase.get(key);
        }
        // DEL
        else if (command == "DEL")
        {
            key.clear();
            input >> key;
            if (key.empty())
            {
                cout << "ERR: Usage DEL key" << endl;
                continue;
            }
            myDatabase.del(key);
        }

        // PING Command
        else if (command == "PING")
        {
            cout << "PONG" << endl;
        }

        // DISPLAY comand
        else if (command == "DISPLAY")
        {
            myDatabase.display();
        }

        // HELP Command
        else if (command == "HELP")
        {
            cout << "\nAvailable commands:\n";
            cout << "SET key value - Store a value\n";
            cout << "GET key       - Retrieve a value\n";
            cout << "DEL key       - Delete a value\n";
            cout << "PING          - Test database connection\n";
            cout << "DISPLAY       - Display database storage\n";
            cout << "HELP          - Show available commands\n";
            cout << "EXIT          - Close database\n";
        }
        // EXIST Command
        else if (command == "EXIST" || command == "exist")
        {
            cout << "Goodbye!" << endl;
            break;
        }
        else if (command == "REWRITE")
        {
            myDatabase.rewriteAOF();
        }
        else
        {
            // unknow command
            cout << "ERR: Unknow command" << endl;
        }
    }

    return 0;
}