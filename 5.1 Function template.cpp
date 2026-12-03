#include <iostream>
#include <typeinfo>
using namespace std;

template <typename T>
T findMax(const T& a, const T& b) {
    return (a > b) ? a : b;
}

template <typename T>
T findMin(const T& a, const T& b) {
    return (a < b) ? a : b;
}

template <typename T>
void swapValues(T& a, T& b) {
    T temp = a;
    a = b;
    b = temp;
}

template <typename T>
T findMax3(const T& a, const T& b, const T& c) {
    T maxVal = a;
    if (b > maxVal) maxVal = b;
    if (c > maxVal) maxVal = c;
    return maxVal;
}

template <typename T>
T findMin3(const T& a, const T& b, const T& c) {
    T minVal = a;
    if (b < minVal) minVal = b;
    if (c < minVal) minVal = c;
    return minVal;
}

// Two different template parameters: the arguments can be of different types
template <typename T, typename U>
void displayComparison(T a, U b) {
    cout << "Comparing " << a << " (type " << typeid(a).name() << ") and "
         << b << " (type " << typeid(b).name() << ")" << endl;
    cout << "Max : " << ((a > b) ? a : b) << endl;
    cout << "Min : " << ((a < b) ? a : b) << endl;
}

int main() {
    int int1 = 10, int2 = 20;
    cout << "Integer values : " << int1 << ", " << int2 << endl;
    cout << "Max : " << findMax(int1, int2) << endl;
    cout << "Min : " << findMin(int1, int2) << endl;
    swapValues(int1, int2);
    cout << "After swap : " << int1 << ", " << int2 << endl;

    float f1 = 3.14f, f2 = 2.71f, f3 = 4.2f;
    cout << "\nFloat values : " << f1 << ", " << f2 << ", " << f3 << endl;
    cout << "Max : " << findMax3(f1, f2, f3) << endl;
    cout << "Min : " << findMin3(f1, f2, f3) << endl;

    cout << endl;
    displayComparison(10, 3.14);
    cout << endl;
    displayComparison('B', 65);

    return 0;
}
