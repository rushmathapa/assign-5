#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

const int MAX_SIZE = 100;

class ItemType {
public:
    // Constructor
    ItemType(int value = 0) : value(value) {}

    // Getter and Setter
    int getValue() const { return value; }
    void setValue(int value) { this->value = value; }

private:
    int value;
};

class SortedList {
public:
    // Constructor
    SortedList();

    // Operations
    void insert(ItemType item);
    bool search(ItemType item);

private:
    ItemType items[MAX_SIZE];
    int length;

    // Helper function for binary search
    int binarySearch(ItemType item, int low, int high);
};

SortedList::SortedList() {
    length = 0;
}

void SortedList::insert(ItemType item) {
    if (length == MAX_SIZE) {
        std::cout << "Error: List is full. Cannot insert item.\n";
        return;
    }

    int index = length - 1;
    while (index >= 0 && items[index].getValue() > item.getValue()) {
        items[index + 1] = items[index];
        index--;
    }

    items[index + 1] = item;
    length++;
}

bool SortedList::search(ItemType item) {
    int index = binarySearch(item, 0, length - 1);
    return (index != -1);
}

int SortedList::binarySearch(ItemType item, int low, int high) {
    if (high < low) {
        return -1; // Not found
    }

    int mid = (low + high) / 2;
    if (item.getValue() == items[mid].getValue()) {
        return mid; // Found
    } else if (item.getValue() < items[mid].getValue()) {
        return binarySearch(item, low, mid - 1); // Search in the left half
    } else {
        return binarySearch(item, mid + 1, high); // Search in the right half
    }
}

int main() {
    // Open input and output files
    std::ifstream inputFile("input.txt");
    std::ofstream outputFile("output.txt");

    if (!inputFile) {
        std::cerr << "Error: Failed to open input file.\n";
        return 1;
    }

    if (!outputFile) {
        std::cerr << "Error: Failed to open output file.\n";
        return 1;
    }

    SortedList list;
    std::string line;
    std::string command;
    int value;

    while (getline(inputFile, line)){
        if (line.empty()) continue; //skipping empty lines
        std::stringstream ss(line);
        ss >> command;

        //std::cout << command << "\n";
        if (command == "INSERT"){
            if (ss >> value){
                ItemType item(value);
                list.insert(item);
                std::cout << "Inserted " << value << "\n";
                outputFile << "Inserted " << value << "\n";

            } else {
                std::cout << "No valid entry\n";
                outputFile << "No valid value to perform INSERT operation\n";
            }
        }
         else if (command == "SEARCH"){
            if (ss >> value){
                bool found = list.search(value);
                std::cout << value << " is " << (found ? "Found" : "NOT FOUND") << "\n";
                outputFile << value << " is " << (found ? "Found" : "NOT FOUND") << "\n";
            } else {
                std::cout << "Not a valid entry\n";
                outputFile << "No valid value to perform SEARCH operation\n";
            }
        } else {
            std::cout << "Not a valid command\n";
            outputFile << "Not a valid command\n";

        }
    }
    // Read input and perform operations
    /*int value;
    while (inputFile >> value) {
        ItemType item(value);
        list.insert(item);
    }

    // Close input file
    inputFile.close();

    // Reopen input file for search operations
    inputFile.open("input.txt");

    // Perform search and write output
    while (inputFile >> value) {
        ItemType item(value);
        bool found = list.search(item);
        outputFile << (found ? "Found" : "Not Found") << '\n';
    }*/

    // Close input and output files
    inputFile.close();
    outputFile.close();

    return 0;
}