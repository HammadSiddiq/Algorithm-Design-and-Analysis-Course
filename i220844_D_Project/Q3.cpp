#include <iostream>
using namespace std;

int FindMinimumNotPresentNumber(int* numbers, int startingIndex, int endingIndex)
{
    int arraySize = endingIndex - startingIndex + 1;
    bool* present = new bool[arraySize + 1]();
    int mnpn = 0;

    for (int i = startingIndex; i <= endingIndex; ++i)
    {
        if (numbers[i] >= 0 && numbers[i] <= arraySize)
        {
            present[numbers[i]] = true;
        }
    }
    
    for (int i = 0; i <= arraySize; ++i)
    {
        if (!present[i])
        {
            mnpn = i;
            break;
        }
    }

    delete[] present;
    return mnpn;
}

int main()
{
    int arraySize;
    cout << "Enter number of integers in the array: ";
    cin >> arraySize;

    int* numbers = new int[arraySize];
    cout << "Enter array elements" << endl;
    for (int i = 0; i < arraySize; i++)
    {
        cout << "Enter element " << i + 1 << ": ";
        cin >> numbers[i];
    }

    bool found = false;
    for (int i = 0; i < arraySize - 1; ++i)
    {
        int firstMNP = FindMinimumNotPresentNumber(numbers, 0, i);
        int secondMNP = FindMinimumNotPresentNumber(numbers, i + 1, arraySize - 1);

        if (firstMNP == secondMNP)
        {
            found = true;
            cout << "2 Divisions" << endl;
            cout << "From index 1 to " << i + 1 << endl;
            cout << "From index " << i + 2 << " to " << arraySize << endl;
            break;
        }
    }

    if (!found)
    {
        cout << "No Divisions Possible" << endl;
        cout << "-1" << endl;
    }

    delete[] numbers;
    return 0;
}