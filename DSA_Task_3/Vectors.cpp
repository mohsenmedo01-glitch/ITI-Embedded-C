#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
using namespace std;

int main()
{
    // 1. Create Vector
    vector<int> v = {5, 2, 8, 2, 10, 3, 5, 7, 2};

    // 2. Vector Traversing using Iterators
    for (vector<int>::iterator it = v.begin(); it != v.end(); it++)
    {
        cout << *it << " ";
    }
    cout << endl;

    // Using auto
    for (auto it = v.begin(); it != v.end(); it++)
    {
        cout << *it << " ";
    }
    cout << endl;

    // 3. Try data()
    int* ptr = v.data();
    cout << "First element: " << *ptr << endl;

    // 4. Swap 2 vectors
    vector<int> v2 = {100, 200, 300};
    v.swap(v2);

    // 5. Sort Vector
    sort(v.begin(), v.end());

    // 6. Reverse Vector
    reverse(v.begin(), v.end());

    // 7. Search for key in vector
    int key = 200;
    auto it = find(v.begin(), v.end(), key);

    if (it != v.end())
        cout << "Key found at index: " << distance(v.begin(), it) << endl;
    else
        cout << "Key not found" << endl;

    // 8. Print key frequencies
    key = 200;
    cout << "Frequency: " << count(v.begin(), v.end(), key) << endl;

    // 9. Get Min / Max
    if (!v.empty())
    {
        cout << "Minimum: " << *min_element(v.begin(), v.end()) << endl;
        cout << "Maximum: " << *max_element(v.begin(), v.end()) << endl;
    }

    // 10. Sum of vector
    int sum = accumulate(v.begin(), v.end(), 0);
    cout << "Sum: " << sum << endl;

    // 11. Use ranges for sort / reverse / search / count

    sort(v.begin(), v.end());

    reverse(v.begin(), v.end());

    auto searchIt = find(v.begin(), v.end(), key);

    int frequency = count(v.begin(), v.end(), key);

    // 12. Remove duplicates
    sort(v.begin(), v.end());

    auto last = unique(v.begin(), v.end());

    v.erase(last, v.end());

    // Print final vector
    cout << "Vector after removing duplicates: ";

    for (int x : v)
    {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}