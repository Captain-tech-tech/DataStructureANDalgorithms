#include <iostream>
#include <string>

using namespace std;

class LinkedList
{
public:
    struct Node
    {
        int key;
        string value;

        Node *next;
        Node(int k, string v) : key(k), value(v), next(nullptr) {}
    };
private:
    Node *head;

public:
    LinkedList()
    {
        head = nullptr;
    }

    ~LinkedList()
    {
        while (head)
        {
            Node *removalNode = head;
            head = head->next;
            delete removalNode;
        }
    }

    Node *getHead()
    {
        return head;
    }

    // Insert an element at the head of the list without allowing duplicate keys
    bool add(int key, string value)
    {
        Node *temp = head;

        // Check whether the key already exists in the list
        while (temp)
        {
            if (temp->key == key)
            {
                return false; // Duplicate key
            }

            temp = temp->next;
        }

        Node *newNode = new Node(key, value);

        // Prepend the new node to the existing list
        newNode->next = head;
        head = newNode;

        return true; // Success
    }

    // Remove the node containing the specified key
    bool remove(int key)
    {
        if (head == nullptr)
        {
            return false;
        }

        Node *removalNode = nullptr;

        if (head->key == key)
        {
            removalNode = head;
            head = head->next;
        }
        else
        {
            Node *temp = head;

            while (temp->next)
            {
                if (temp->next->key == key)
                {
                    removalNode = temp->next;
                    temp->next = removalNode->next;
                    break;
                }

                temp = temp->next;
            }
        }

        // If no matching node was found, nothing is removed
        if (removalNode == nullptr)
        {
            return false;
        }

        // Free the memory occupied by the removed node
        delete removalNode;

        return true;
    }

    // Return the value corresponding to the specified key
    string get(int key)
    {
        if (head == nullptr)
        {
            return "";
        }

        Node *searchNode = head;

        while (searchNode)
        {
            if (searchNode->key == key)
            {
                return searchNode->value;
            }

            searchNode = searchNode->next;
        }

        return ""; // Sentinel value to indicate not found
    }

    // Display all key-value pairs in the linked list
    void display()
    {
        Node *temp = head;

        cout << "[";
        while (temp)
        {
            cout << "(" << temp->key << ", " << temp->value << ")";

            if (temp->next)
            {
                cout << ", ";
            }

            temp = temp->next;
        }
        cout << "]";
    }
};


class HashTable
{
private:
    LinkedList *table;
    int size;
    int capacity;

    bool isEmpty() { return (size == 0); }
    bool isFull() { return (size == capacity); }

    // Calculate a valid array index through hashing
    int hash(int key) { return key % capacity; }

public:
    HashTable();
    ~HashTable();
    void insert(int key, string value);
    void remove(int key);
    string get(int key);
    void display();
    void reHash();
};

int* findIndices(int* nums, int size, int target);

double currencyConverter(double amount, string fromCurrency, string toCurrency);

int main()
{
    // HashTable hashmap;

    // hashmap.insert(500, "Ahmad");
    // hashmap.insert(52, "Basit");
    // hashmap.insert(273, "Ali");
    // hashmap.insert(77, "Muneeb");
    // hashmap.insert(102, "Noman");
    // hashmap.insert(123, "Omar");

    // // Collision insertions
    // hashmap.insert(49, "Usman");  // Collision at index 5
    // hashmap.insert(60, "Hamza");  // Collision at index 5
    // hashmap.insert(71, "Hassan"); // Collision at index 5
    // hashmap.insert(63, "Zain");   // Collision at index 8
    // hashmap.insert(74, "Saad");   // Collision at index 8

    // hashmap.display();

    // Search example
    // string value = hashmap.get(60);

    int nums1[] = {2, 7, 11, 15};
    int* res1 = findIndices(nums1, 4, 9);
    if (res1 != nullptr)
    {
        cout << "[" << *res1 << "," << *(res1 + 1) << "]" << endl; // [0,1]
        delete[] res1;
    }

    double pkr = currencyConverter(100, "USD", "PKR");
    cout << "100 USD in PKR = " << pkr << endl;

    double gbp = currencyConverter(100000, "PKR", "GBP");
    cout << "100000 PKR in GBP = " << gbp << endl;

    double eur = currencyConverter(50, "USD", "EUR");
    cout << "50 USD in EUR = " << eur << endl;

    return 0;
}


// a stand alone function
int* findIndices(int *nums, int size, int target)
{
    HashTable hashmap;

    int *arr = new int[2];
    *(arr+0) = -1;
    *(arr+1) = -1;
    for(int i=0;i<size;i++)
    {
        int first = *(nums+i);
        int second = target - first;

        string found = hashmap.get(second);
        if(found != "")
        {
            *(arr+0) = i;
            *(arr+1) = stoi(found);
            break;
        }
        hashmap.insert(first, to_string(i));
    }

    return arr;    // arr contains the indices of element which add up to target (Two Sum)
}

int encodeCurrency(string currency)
{
    int key = 0;
    for (char ch : currency)
    {
        key = key * 31 + int(ch);
    }
    return key;
}

double currencyConverter(double amount, string fromCurrency, string toCurrency)
{
    HashTable rates;
    rates.insert(encodeCurrency("PKR"), "1.00");
    rates.insert(encodeCurrency("USD"), "277.20");
    rates.insert(encodeCurrency("GBP"), "359.52");
    rates.insert(encodeCurrency("EUR"), "300.26");

    string fromstr = rates.get(encodeCurrency(fromCurrency));
    string tostr = rates.get(encodeCurrency(toCurrency));

    if(fromstr == "" || fromstr == "")
    {
        cout<<"unsupported currency symbol"<<endl;
        return -1;
    }

    double fromrate = stod(fromstr);
    double torate = stod(tostr);

    return amount * (fromrate/torate);
}

HashTable::HashTable()
{
    capacity = 11; // Prime number

    // Dynamically allocate an array of linked lists (buckets)
    table = new LinkedList[capacity];

    size = 0;
}

HashTable::~HashTable()
{
    // Deallocate the array of linked lists
    // Each LinkedList destructor automatically clears its own nodes
    delete[] table;
}

void HashTable::reHash()
{
    int newcapacity = 2*capacity;

        int flag = 1;
        while(flag)  // this prime logic needs a little improvement
        {
            for(int i=2;i<newcapacity;i++)
            {
                if(newcapacity%i == 0)
                {
                    newcapacity++;
                    flag = 1;
                    break;
                }
                else
                {
                    flag = 0;
                }
            }
        }

        LinkedList *newTable = new LinkedList[newcapacity];

        for(int i=0;i<capacity;i++)
        {
            LinkedList::Node *curr = (table+i)->getHead();
            while(curr)
            {
                int newindex = curr->key % newcapacity;
                (newTable+newindex)->add(curr->key, curr->value);
                curr = curr->next;
            }
        }

        delete[] table;
        table = newTable;
        capacity = newcapacity;
}
// Insert a key-value pair into the hash table
void HashTable::insert(int key, string value)
{
    float loadfactor = float(size)/float(capacity);
    if(loadfactor>0.7)
    {
        reHash();
    }
    if (isFull())
    {
        cout << "Table is full." << endl;
        return;
    }

    int hashedIndex = hash(key);

    // Insert into the linked list at the calculated index
    // If a collision occurs, the new node is prepended to that list
    int success = (table + hashedIndex)->add(key, value);

    if (success == false)
    {
        cout << "Duplicate keys not allowed." << endl;
        return;
    }

    size++;
}

// Remove the key-value pair containing the specified key
void HashTable::remove(int key)
{
    if (isEmpty())
    {
        cout << "Table is empty." << endl;
        return;
    }

    int hashedIndex = hash(key);

    int success = (table + hashedIndex)->remove(key);

    if (success == false)
    {
        cout << "Given key does not exist." << endl;
        return;
    }

    size--;
}

// Search for a key and return its value
string HashTable::get(int key)
{
    if (isEmpty())
    {
        cout << "Table is empty." << endl;
        return "";
    }

    int hashedIndex = hash(key);

    string value = (table + hashedIndex)->get(key);

    if (value == "")
    {
        cout << "Given key does not exist." << endl;
    }

    return value;
}

// Display all buckets with their linked lists
void HashTable::display()
{
    cout << "[\n";

    for (int i = 0; i < capacity; i++)
    {
        cout << i << ": ";
        (table + i)->display();

        if (i < capacity - 1)
        {
            cout << ",";
        }

        cout << endl;
    }

    cout << "]\n";
}








// linear probing
// #include <iostream>

// // Define the maximum size of the hash table
// const int SIZE = 10;

// /**
//  * Purpose: Hash Function
//  * Computes the initial index for a given key using the modulus operator.
//  * This is a simple division hash method.
//  */
// int hashFunction(int key) {
//     return key % SIZE;
// }

// /**
//  * Purpose: Linear Probing (Collision Resolution)
//  * If a collision occurs (the index is already filled), this function scans 
//  * the hash table sequentially (index + 1, index + 2, ...) to find the next available empty spot (0).
//  */
// int probe(int H[], int key) {
//     int index = hashFunction(key);
//     int i = 0;
    
//     // Linearly scan the table until an empty space (value 0) is found
//     while (H[(index + i) % SIZE] != 0) {
//         i++;
//     }
    
//     return (index + i) % SIZE;
// }

// /**
//  * Purpose: Insert Key
//  * Inserts a unique key into the hash table. If the direct index is occupied,
//  * it invokes the probe function to find the correct open address.
//  */
// void Insert(int H[], int key) {
//     int index = hashFunction(key);
    
//     // Check if a collision occurred (slot is not empty)
//     if (H[index] != 0) {
//         index = probe(H, key);
//     }
    
//     // Place the key into the open index
//     H[index] = key;
// }

// /**
//  * Purpose: Search Key
//  * Searches for a key in the hash table by computing its initial index 
//  * and using linear probing to trace it if it was shifted due to a collision.
//  */
// int Search(int H[], int key) {
//     int index = hashFunction(key);
//     int i = 0;
    
//     // Linearly scan until the key is found 
//     // Note: In production code, you should also handle bounds to prevent an infinite loop if the key doesn't exist
//     while (H[(index + i) % SIZE] != key) {
//         i++;
//     }
    
//     return (index + i) % SIZE;
// }

// int main() {
//     // Initialize Hash Table (HT) with all zeros representing empty spaces
//     int HT[SIZE] = {0};

//     // Inserting values from the images
//     Insert(HT, 12); // Hashes to index 2
//     Insert(HT, 25); // Hashes to index 5
//     Insert(HT, 35); // Hashes to index 5 -> Collides, probes to index 6
//     Insert(HT, 26); // Hashes to index 6 -> Collides, probes to index 7

//     // Displaying the contents of the Hash Table
//     std::cout << "Hash Table contents:" << std::endl;
//     for (int i = 0; i < SIZE; i++) {
//         std::cout << "Index " << i << " -> " << HT[i] << std::endl;
//     }

//     // Testing the Search function
//     int searchKey = 35;
//     std::cout << "\nSearching for key " << searchKey << "..." << std::endl;
//     std::cout << "Found at index: " << Search(HT, searchKey) << std::endl;

//     return 0;
// }











// quadratic probing
// #include <iostream>

// // Define the maximum size of the hash table
// const int SIZE = 10;

// /**
//  * Purpose: Hash Function
//  * Computes the initial index for a given key using the modulus operator.
//  */
// int hashFunction(int key) {
//     return key % SIZE;
// }

// /**
//  * Purpose: Quadratic Probing (Collision Resolution)
//  * Scans the hash table using a quadratic offset (i * i) to find the next 
//  * available empty slot (0). Slots checked: index, index+1, index+4, index+9...
//  */
// int probe(int H[], int key) {
//     int index = hashFunction(key);
//     int i = 0;
    
//     // Quadratically scan the table until an empty space (value 0) is found
//     while (H[(index + i * i) % SIZE] != 0) {
//         i++;
//     }
    
//     return (index + i * i) % SIZE;
// }

// /**
//  * Purpose: Insert Key
//  * Inserts a unique key into the hash table. If the direct index is occupied,
//  * it invokes the quadratic probe function to find the open address.
//  */
// void Insert(int H[], int key) {
//     int index = hashFunction(key);
    
//     // Check if a collision occurred (slot is not empty)
//     if (H[index] != 0) {
//         index = probe(H, key);
//     }
    
//     // Place the key into the calculated open index
//     H[index] = key;
// }

// /**
//  * Purpose: Search Key
//  * Searches for a key in the hash table by computing its initial index 
//  * and using quadratic probing (index + i * i) to track its location.
//  */
// int Search(int H[], int key) {
//     int index = hashFunction(key);
//     int i = 0;
    
//     // Quadratically scan until the key is found
//     while (H[(index + i * i) % SIZE] != key) {
//         i++;
//     }
    
//     return (index + i * i) % SIZE;
// }

// int main() {
//     // Initialize Hash Table (HT) with all zeros representing empty spaces
//     int HT[SIZE] = {0};

//     // Inserting values to observe quadratic probing behavior
//     Insert(HT, 12); // Hashes to index 2
//     Insert(HT, 25); // Hashes to index 5
//     Insert(HT, 35); // Hashes to index 5 -> Collides. Checks (5 + 1^2)%10 = 6. Index 6 is free.
//     Insert(HT, 26); // Hashes to index 6 -> Collides. Checks (6 + 1^2)%10 = 7. Index 7 is free.

//     // Displaying the contents of the Hash Table
//     std::cout << "Quadratic Probing Hash Table contents:" << std::endl;
//     for (int i = 0; i < SIZE; i++) {
//         std::cout << "Index " << i << " -> " << HT[i] << std::endl;
//     }

//     // Testing the Search function
//     int searchKey = 35;
//     std::cout << "\nSearching for key " << searchKey << "..." << std::endl;
//     std::cout << "Found at index: " << Search(HT, searchKey) << std::endl;

//     return 0;
// }








// // double hashing
// #include <iostream>

// // M is the size of the hash table
// const int M = 11; 

// // R is a prime number smaller than M (used for the second hash function)
// const int R = 7;  

// /**
//  * Purpose: First Hash Function (h1)
//  * Computes the base/initial index for a given key.
//  */
// int h1(int key) {
//     return key % M;
// }

// /**
//  * Purpose: Second Hash Function (h2)
//  * Computes the step size for probing when a collision happens.
//  * It must never return 0, otherwise the probe would get stuck in an infinite loop.
//  */
// int h2(int key) {
//     // Formula 1: h2(k) = 1 + (k % R)
//     return 1 + (key % R);

//     // Formula 2: h2(k) = R - (key % R)
//     // To use Formula 2, uncomment the line below and comment out the line above:
//     // return R - (key % R);
// }

// /**
//  * Purpose: Double Hashing Probing 
//  * Calculates the next available index step-by-step using the step size from h2(key).
//  */
// int probe(int H[], int key) {
//     int index = h1(key);
//     int stepSize = h2(key);
//     int i = 0;
    
//     // Move forward by multiplying 'i' with the step size until an empty spot (0) is found
//     while (H[(index + i * stepSize) % M] != 0) {
//         i++;
//     }
    
//     return (index + i * stepSize) % M;
// }

// /**
//  * Purpose: Insert Key
//  * Inserts a key into its primary index. If occupied, it resolves the 
//  * collision by calculating a dynamic offset via double hashing.
//  */
// void Insert(int H[], int key) {
//     int index = h1(key);
    
//     // Check if a collision occurred (slot is not empty)
//     if (H[index] != 0) {
//         index = probe(H, key);
//     }
    
//     // Place the key into the open index
//     H[index] = key;
// }

// /**
//  * Purpose: Search Key
//  * Finds the index of a key by calculating its base hash and tracking its location
//  * step-by-step using the same step size multiplier from h2.
//  */
// int Search(int H[], int key) {
//     int index = h1(key);
//     int stepSize = h2(key);
//     int i = 0;
    
//     // Step forward dynamically until the key is matched
//     while (H[(index + i * stepSize) % M] != key) {
//         i++;
//     }
    
//     return (index + i * stepSize) % M;
// }

// int main() {
//     // Initialize Hash Table (H) with all zeros representing empty spaces
//     int HT[M] = {0};

//     // Inserting values to demonstrate double hashing
//     Insert(HT, 5);   // h1(5) = 5%11 = 5
//     Insert(HT, 16);  // h1(16) = 16%11 = 5 -> Collision! 
//                      // h2(16) = 1 + (16%7) = 1 + 2 = 3 step size.
//                      // Next check: (5 + 1*3) % 11 = 8. Index 8 is free.
                     
//     Insert(HT, 27);  // h1(27) = 27%11 = 5 -> Collision!
//                      // h2(27) = 1 + (27%7) = 1 + 6 = 7 step size.
//                      // Next check: (5 + 1*7) % 11 = 12 % 11 = 1. Index 1 is free.

//     // Displaying the contents of the Hash Table
//     std::cout << "Double Hashing Table contents (M=11, R=7):" << std::endl;
//     for (int i = 0; i < M; i++) {
//         std::cout << "Index " << i << " -> " << HT[i] << std::endl;
//     }

//     // Testing the Search function
//     int searchKey = 16;
//     std::cout << "\nSearching for key " << searchKey << "..." << std::endl;
//     std::cout << "Found at index: " << Search(HT, searchKey) << std::endl;

//     return 0;
// }


