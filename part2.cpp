#include <iostream>
#include <vector>
#include <algorithm>
#include <iterator>

using namespace std;

int main() {
    vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    vector<int> result;

    // Копирование только чётных элементов
    copy_if(numbers.begin(), numbers.end(), back_inserter(result),
            [](int x) { return x % 2 == 0; });

    cout << "Original array: ";
    for (int x : numbers) cout << x << " ";
    cout << "\nEven elements: ";
    for (int x : result) cout << x << " ";
    cout << endl;
    return 0;
}
