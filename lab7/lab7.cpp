#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>

using namespace std;



//                      TASK 1.4
//   Template function for average value in an array
//   Specialization for char*


// General template — returns average value of an array
template <typename T>
double average(T* arr, int n) {
    double sum = 0;
    for (int i = 0; i < n; i++)
        sum += arr[i];
    return sum / n;
}

// Specialization for char* — returns average string length
template <>
double average<char*>(char** arr, int n) {
    double sum = 0;
    for (int i = 0; i < n; i++)
        sum += strlen(arr[i]);
    return sum / n;
}



//                      TASK 2.4
//   Template sorting function using Selection Sort
//   Specialization for char*


// General template
template <typename T>
void selectionSort(T* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++)
            if (arr[j] < arr[minIdx])
                minIdx = j;
        if (minIdx != i) {
            T tmp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = tmp;
        }
    }
}

// Specialization for char*
template <>
void selectionSort<char*>(char** arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++)
            if (strcmp(arr[j], arr[minIdx]) < 0)
                minIdx = j;
        if (minIdx != i) {
            char* tmp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = tmp;
        }
    }
}

// Helper function to print an array
template <typename T>
void printArray(T* arr, int n, const string& label) {
    cout << label << ": ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

// Specialization of print for char**
void printCharArray(char** arr, int n, const string& label) {
    cout << label << ": ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}



//                      TASK 3.4
//   Parameterized cyclic queue


template <typename T, int SIZE = 10>
class CyclicQueue {
private:
    T   data[SIZE];
    int head;   // read index
    int tail;   // write index
    int count;  // number of elements

public:
    CyclicQueue() : head(0), tail(0), count(0) {}

    bool isEmpty() const { return count == 0; }
    bool isFull()  const { return count == SIZE; }
    int  size()    const { return count; }

    // Add to queue
    bool enqueue(const T& val) {
        if (isFull()) {
            cout << "Queue is full!\n";
            return false;
        }
        data[tail] = val;
        tail = (tail + 1) % SIZE;
        count++;
        return true;
    }

    // Remove from queue
    bool dequeue(T& val) {
        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return false;
        }
        val = data[head];
        head = (head + 1) % SIZE;
        count--;
        return true;
    }

    // Peek at the first element without removing
    bool peek(T& val) const {
        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return false;
        }
        val = data[head];
        return true;
    }

    // Print all elements
    void print() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }
        cout << "Queue [" << count << " elem.]: ";
        for (int i = 0; i < count; i++)
            cout << data[(head + i) % SIZE] << " ";
        cout << endl;
    }

    // Save to file
    void saveToFile(const string& filename) const {
        ofstream fout(filename);
        fout << count << "\n";
        for (int i = 0; i < count; i++)
            fout << data[(head + i) % SIZE] << "\n";
        fout.close();
        cout << "Saved to file: " << filename << endl;
    }

    // Load from file
    void loadFromFile(const string& filename) {
        ifstream fin(filename);
        if (!fin) { cout << "File not found!\n"; return; }
        head = tail = count = 0;
        int n; fin >> n;
        for (int i = 0; i < n; i++) {
            T val; fin >> val;
            enqueue(val);
        }
        fin.close();
        cout << "Loaded from file: " << filename << endl;
    }
};



//                      TASK 4.4
//   Parameterized array class with iterator


template <typename T>
class Array {
private:
    T* data;
    int capacity;
    int sz;

public:
    // Constructors / Destructor
    Array(int cap = 10) : capacity(cap), sz(0) {
        data = new T[capacity];
    }

    Array(const Array& other) : capacity(other.capacity), sz(other.sz) {
        data = new T[capacity];
        for (int i = 0; i < sz; i++)
            data[i] = other.data[i];
    }

    ~Array() { delete[] data; }

    // Operators
    Array& operator=(const Array& other) {
        if (this == &other) return *this;
        delete[] data;
        capacity = other.capacity;
        sz = other.sz;
        data = new T[capacity];
        for (int i = 0; i < sz; i++)
            data[i] = other.data[i];
        return *this;
    }

    T& operator[](int idx) {
        if (idx < 0 || idx >= sz) {
            cout << "Index out of bounds!\n";
            return data[0];
        }
        return data[idx];
    }

    const T& operator[](int idx) const {
        return data[idx];
    }

    // Array concatenation
    Array operator+(const Array& other) const {
        Array result(sz + other.sz);
        for (int i = 0; i < sz; i++)
            result.push(data[i]);
        for (int i = 0; i < other.sz; i++)
            result.push(other.data[i]);
        return result;
    }

    Array& operator+=(const Array& other) {
        for (int i = 0; i < other.sz; i++)
            push(other.data[i]);
        return *this;
    }

    // Methods
    int size() const { return sz; }

    void push(const T& val) {
        if (sz == capacity) {
            // Expand array by doubling
            capacity *= 2;
            T* tmp = new T[capacity];
            for (int i = 0; i < sz; i++)
                tmp[i] = data[i];
            delete[] data;
            data = tmp;
        }
        data[sz++] = val;
    }

    void print(const string& label = "Array") const {
        cout << label << " [" << sz << " elem.]: ";
        for (int i = 0; i < sz; i++)
            cout << data[i] << " ";
        cout << endl;
    }

    void saveToFile(const string& filename) const {
        ofstream fout(filename);
        fout << sz << "\n";
        for (int i = 0; i < sz; i++)
            fout << data[i] << "\n";
        fout.close();
        cout << "Saved to file: " << filename << endl;
    }

    void loadFromFile(const string& filename) {
        ifstream fin(filename);
        if (!fin) { cout << "File not found!\n"; return; }
        sz = 0;
        int n; fin >> n;
        for (int i = 0; i < n; i++) {
            T val; fin >> val;
            push(val);
        }
        fin.close();
        cout << "Loaded from file: " << filename << endl;
    }


    //                       ITERATOR

    class Iterator {
    private:
        T* ptr;
        T* begin_ptr;
        T* end_ptr;

    public:
        Iterator(T* p, T* b, T* e)
            : ptr(p), begin_ptr(b), end_ptr(e) {
        }

        // Dereference — returns current element
        T& operator*() { return *ptr; }

        // Member access via ->
        T* operator->() { return ptr; }

        // Prefix ++
        Iterator& operator++() {
            if (ptr < end_ptr) ptr++;
            return *this;
        }

        // Postfix ++
        Iterator operator++(int) {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        // Prefix --
        Iterator& operator--() {
            if (ptr > begin_ptr) ptr--;
            return *this;
        }

        // Postfix --
        Iterator operator--(int) {
            Iterator tmp = *this;
            --(*this);
            return tmp;
        }

        bool operator==(const Iterator& other) const { return ptr == other.ptr; }
        bool operator!=(const Iterator& other) const { return ptr != other.ptr; }

        Iterator& operator=(const Iterator& other) {
            ptr = other.ptr;
            begin_ptr = other.begin_ptr;
            end_ptr = other.end_ptr;
            return *this;
        }
    };

    // Methods to obtain iterators
    Iterator begin() { return Iterator(data, data, data + sz); }
    Iterator end() { return Iterator(data + sz, data, data + sz); }
};



//                            MAIN


int main() {
    srand((unsigned)time(nullptr));

    int choice;

    do {
        cout << "\n========== MENU ==========\n";
        cout << "1 - Task 1.4 (Average value)\n";
        cout << "2 - Task 2.4 (Selection Sort)\n";
        cout << "3 - Task 3.4 (Cyclic queue)\n";
        cout << "4 - Task 4.4 (Array + Iterator)\n";
        cout << "0 - Exit\n";
        cout << "Choose: ";
        cin >> choice;

        switch (choice) {


            // TASK 1.4
        case 1: {
            cout << "\nTASK 1.4 — Average value\n";

            const int N = 5;

            // int from keyboard
            int arrInt[N];
            cout << "\nEnter " << N << " integers:\n";
            for (int i = 0; i < N; i++) {
                cout << "  [" << i << "]: ";
                cin >> arrInt[i];
            }
            printArray(arrInt, N, "int array");
            cout << "Average (int): " << average(arrInt, N) << endl;

            // double random
            double arrDbl[N];
            cout << "\ndouble array (random):\n";
            for (int i = 0; i < N; i++)
                arrDbl[i] = (rand() % 1000) / 10.0;
            printArray(arrDbl, N, "double array");
            cout << "Average (double): " << average(arrDbl, N) << endl;

            // char from file
            {
                ofstream fout("chars.txt");
                fout << "5\na b c d e\n";
                fout.close();
                ifstream fin("chars.txt");
                int n; fin >> n;
                char arrCh[N];
                for (int i = 0; i < n; i++) fin >> arrCh[i];
                fin.close();
                printArray(arrCh, N, "char array (file)");
                cout << "Average (char as int): " << average(arrCh, N) << endl;
            }

            // char* specialization
            char* strs[] = {
                (char*)"hello",
                (char*)"world",
                (char*)"cpp",
                (char*)"template",
                (char*)"ok"
            };
            printCharArray(strs, N, "char* array");
            cout << "Average string length: " << average<char*>(strs, N) << endl;

            break;
        }


              // TASK 2.4
        case 2: {
            cout << "\nTASK 2.4 — Selection Sort\n";

            const int N = 6;

            // int from keyboard
            int arrInt[N];
            cout << "\nEnter " << N << " integers:\n";
            for (int i = 0; i < N; i++) {
                cout << "  [" << i << "]: ";
                cin >> arrInt[i];
            }
            printArray(arrInt, N, "Before sorting");
            selectionSort(arrInt, N);
            printArray(arrInt, N, "After sorting");

            // double random
            double arrDbl[N];
            cout << "\ndouble (random):\n";
            for (int i = 0; i < N; i++)
                arrDbl[i] = (rand() % 100) / 10.0;
            printArray(arrDbl, N, "Before sorting");
            selectionSort(arrDbl, N);
            printArray(arrDbl, N, "After sorting");

            // char from file
            {
                ofstream fout("chars2.txt");
                fout << "6\nf a d b e c\n";
                fout.close();
                ifstream fin("chars2.txt");
                int n; fin >> n;
                char arrCh[N];
                for (int i = 0; i < n; i++) fin >> arrCh[i];
                fin.close();
                printArray(arrCh, N, "char before sorting");
                selectionSort(arrCh, N);
                printArray(arrCh, N, "char after sorting");
            }

            // char* specialization
            char* strs[N] = {
                (char*)"banana",
                (char*)"apple",
                (char*)"mango",
                (char*)"cherry",
                (char*)"fig",
                (char*)"date"
            };
            printCharArray(strs, N, "char* before sorting");
            selectionSort<char*>(strs, N);
            printCharArray(strs, N, "char* after sorting");

            break;
        }


              // TASK 3.4
        case 3: {
            cout << "\nTASK 3.4 — Cyclic queue\n";

            CyclicQueue<int, 8> q;

            // From keyboard
            int n, val;
            cout << "\nHow many elements to add? ";
            cin >> n;
            for (int i = 0; i < n; i++) {
                cout << "  Element [" << i << "]: ";
                cin >> val;
                q.enqueue(val);
            }
            q.print();

            // Save to file
            q.saveToFile("queue.txt");

            // Remove 2 elements
            cout << "\nRemoving 2 elements:\n";
            for (int i = 0; i < 2; i++) {
                if (q.dequeue(val))
                    cout << "  Removed: " << val << endl;
            }
            q.print();

            // Add random elements
            cout << "\nAdding 3 random elements:\n";
            for (int i = 0; i < 3; i++) {
                int rv = rand() % 100;
                cout << "  Adding: " << rv << endl;
                q.enqueue(rv);
            }
            q.print();

            // Load from file
            CyclicQueue<int, 8> q2;
            q2.loadFromFile("queue.txt");
            q2.print();

            // double queue
            CyclicQueue<double, 5> qd;
            qd.enqueue(1.1); qd.enqueue(2.2); qd.enqueue(3.3);
            qd.print();

            break;
        }


              // TASK 4.4
        case 4: {
            cout << "\nTASK 4.4 — Array + Iterator\n";

            Array<int> arr1;

            // From keyboard
            int n;
            cout << "\nHow many elements to enter? ";
            cin >> n;
            for (int i = 0; i < n; i++) {
                int v;
                cout << "  [" << i << "]: ";
                cin >> v;
                arr1.push(v);
            }
            arr1.print("arr1 (entered)");

            // Save to file
            arr1.saveToFile("array.txt");

            // Random elements
            Array<int> arr2;
            cout << "\narr2 (random):\n";
            for (int i = 0; i < 5; i++)
                arr2.push(rand() % 100);
            arr2.print("arr2");

            // Operator +
            Array<int> arr3 = arr1 + arr2;
            arr3.print("arr3 = arr1 + arr2");

            // Operator +=
            arr1 += arr2;
            arr1.print("arr1 += arr2");

            // Operator []
            cout << "\narr3[0] = " << arr3[0] << endl;
            cout << "arr3[" << arr3.size() - 1 << "] = " << arr3[arr3.size() - 1] << endl;

            // Iterator forward
            cout << "\nTraverse arr3 via iterator (forward):\n  ";
            for (Array<int>::Iterator it = arr3.begin(); it != arr3.end(); ++it)
                cout << *it << " ";
            cout << endl;

            // Iterator backward
            cout << "Traverse arr3 via iterator (backward):\n  ";
            Array<int>::Iterator it = arr3.end();
            --it;
            Array<int>::Iterator beg = arr3.begin();
            while (true) {
                cout << *it << " ";
                if (it == beg) break;
                --it;
            }
            cout << endl;

            // Modify elements via iterator (×2)
            cout << "\nMultiply each element of arr2 by 2 via iterator:\n";
            for (Array<int>::Iterator it2 = arr2.begin(); it2 != arr2.end(); ++it2)
                *it2 *= 2;
            arr2.print("arr2 after x2");

            // Load from file
            Array<int> arr4;
            arr4.loadFromFile("array.txt");
            arr4.print("arr4 (from file)");

            // Array<double>
            Array<double> arrD;
            for (int i = 0; i < 4; i++)
                arrD.push((rand() % 100) / 10.0);
            arrD.print("arrD (double)");
            cout << "Traverse arrD via iterator:\n  ";
            for (Array<double>::Iterator it2 = arrD.begin(); it2 != arrD.end(); ++it2)
                cout << *it2 << " ";
            cout << endl;

            break;
        }


        case 0:
            cout << "Exit...\n";
            break;

        default:
            cout << "Wrong choice!\n";
        }

    } while (choice != 0);

    return 0;
}