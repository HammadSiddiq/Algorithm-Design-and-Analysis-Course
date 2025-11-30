#include <iostream>
using namespace std;

const int INF = 1e9;

int CalculateStrategicValue(int* strategicValues, int start, int end)
{
    int finalResult = 0;

    for (int i = start; i <= end; i++)
    {
        for (int j = i + 1; j <= end; j++)
        {
            finalResult += strategicValues[i] * strategicValues[j];
        }
    }

    return finalResult;
}

int FindMinStrategicValue(int* strategicValues, int depots, int attacks)
{
    int minimumStrategicValue;
    int currentStrategicValue;

    if (attacks == 0)
    {
        return CalculateStrategicValue(strategicValues, 0, depots - 1);
    }

    int** dynamicProgrammingArray = new int* [attacks + 1];
    for (int i = 0; i <= attacks; i++)
    {
        dynamicProgrammingArray[i] = new int[depots];
    }

    for (int j = 0; j < depots; j++)
    {
        dynamicProgrammingArray[0][j] = CalculateStrategicValue(strategicValues, 0, j);
    }

    for (int i = 1; i <= attacks; i++)
    {
        for (int j = 0; j < depots; j++)
        {
            minimumStrategicValue = INF;
            for (int k = 0; k < j; k++)
            {
                currentStrategicValue = dynamicProgrammingArray[i - 1][k] + CalculateStrategicValue(strategicValues, k + 1, j);
                if (currentStrategicValue < minimumStrategicValue)
                {
                    minimumStrategicValue = currentStrategicValue;
                }
            }
            dynamicProgrammingArray[i][j] = minimumStrategicValue;
        }
    }

    int finalResult = dynamicProgrammingArray[attacks][depots - 1];

    for (int i = 0; i <= attacks; i++)
    {
        delete[] dynamicProgrammingArray[i];
    }
    delete[] dynamicProgrammingArray;

    return finalResult;
}

int main()
{
    int depots;
    int attacks;
    int minimumStrategicValue;

    cout << "Enter number of depots: ";
    cin >> depots;
    cout << "Enter number of attacks: ";
    cin >> attacks;

    int* strategicValues = new int[depots];
    cout << "Enter strategic values of depots" << endl;
    for (int i = 0; i < depots; i++) 
    {
        cout << "Enter strategic value " << i + 1 << ": ";
        cin >> strategicValues[i];
    }

    minimumStrategicValue = FindMinStrategicValue(strategicValues, depots, attacks);
    cout << "Minimum Strategic Value: " << minimumStrategicValue << endl;

    delete[] strategicValues;
}