#include <iostream>
using namespace std;

int main()
{
    int M, N;
    int maximumPower = 0;

    cout << "Enter total rows (M): ";
    cin >> M;
    cout << "Enter total columns (N): ";
    cin >> N;

    int** hunterMatrix = new int* [M];
    for (int i = 0; i < M; i++)
    {
        hunterMatrix[i] = new int[N];
    }

    for (int i = 0; i < M; i++)
    {
        cout << "Enter " << N << " Values in Row " << i + 1 << " (Space-Separated): ";
        for (int j = 0; j < N; j++)
        {
            cin >> hunterMatrix[i][j];
        }
    }

    if (M == 1)
    {
        int maximum = hunterMatrix[0][0];

        for (int i = 0; i < N; i++)
        {
            if (hunterMatrix[0][i] > maximum)
            {
                maximum = hunterMatrix[0][i];
            }
        }

        maximumPower = maximum;
    }
    else
    {
        int** dynamicProgrammingArray = new int* [M];
        for (int i = 0; i < M; i++)
        {
            dynamicProgrammingArray[i] = new int[N];
            for (int j = 0; j < N; j++)
            {
                dynamicProgrammingArray[i][j] = 0;
            }
        }

        for (int i = 0; i < M; i++)
        {
            dynamicProgrammingArray[i][0] = hunterMatrix[i][0];
        }

        for (int j = 1; j < N; j++)
        {
            for (int i = 0; i < M; i++)
            {
                int maximumPower = hunterMatrix[i][j];

                for (int k = 0; k < M; k++)
                {
                    if (k != i)
                    { 
                        maximumPower = max(maximumPower, dynamicProgrammingArray[k][j - 1] + hunterMatrix[i][j]);
                    }
                }

                dynamicProgrammingArray[i][j] = maximumPower;
            }
        }

        
        for (int i = 0; i < M; i++)
        {
            maximumPower = max(maximumPower, dynamicProgrammingArray[i][N - 1]);
        }

        for (int i = 0; i < M; i++)
        {
            delete[] dynamicProgrammingArray[i];
        }

        delete[] dynamicProgrammingArray;
    }

    cout << "Maximum Power: " << maximumPower << endl;

    for (int i = 0; i < M; ++i)
    {
        delete[] hunterMatrix[i];
    }
    delete[] hunterMatrix;

    return 0;
}