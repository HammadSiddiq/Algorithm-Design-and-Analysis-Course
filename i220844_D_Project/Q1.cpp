#include <cstring>
#include <iostream>
using namespace std;

int memoizationArray[202][202];

int GenerateAllStructures(const int N)
{
    memset(memoizationArray, 0, sizeof(memoizationArray));

    for (int previousStructureHeight = 1; previousStructureHeight <= N; previousStructureHeight++)
    {
        memoizationArray[0][previousStructureHeight] = 1;
    }

    for (int totalRemainingBlocks = 1; totalRemainingBlocks <= N; totalRemainingBlocks++)
    {
        for (int previousStructureHeight = 1; previousStructureHeight <= N; previousStructureHeight++)
        {
            int totalStructures = 0;
            for (int heightOfStructure = 1; heightOfStructure <= totalRemainingBlocks && heightOfStructure < previousStructureHeight; heightOfStructure++)
            {
                totalStructures += memoizationArray[totalRemainingBlocks - heightOfStructure][heightOfStructure];
            }
            memoizationArray[totalRemainingBlocks][previousStructureHeight] = totalStructures;
        }
    }
    return memoizationArray[N][N];
}

int main()
{
    int N;
    int totalStructuresFormed;

    cout << "Enter the value of N (3 to 200): ";
    cin >> N;

    if (N >= 3 && N <= 200)
    {
        totalStructuresFormed = GenerateAllStructures(N);
        cout << "Total structures for N = " << N << ": " << totalStructuresFormed << endl;
    }
    else
    {
        cout << "Enter a value between 3 and 200" << endl;
    }

    return 0;
}