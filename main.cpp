#include <iostream>
#include <iomanip>
#include <time.h>
#include <cmath>

using namespace std;

void PrintRow(int** a, const int rowNo, const int colCount, int colNo);
void PrintRows(int** a, const int rowCount, const int colCount, int rowNo);
void InputRow(int** a, const int rowNo, const int colCount, int colNo);
void InputRows(int** a, const int rowCount, const int colCount, int rowNo);
void sumInCol(int** a, int& sum, bool& isThereNegative, int i, int j, const int rowCount);
void SumInColResult(int** a, const int rowCount, const int colCount, int& sum, bool& result, int i);
int MIN(int a, int b);
int sumDiagonalFirst(int** a, int i, int j, int rowCount);
int sumDiagonalSecond(int** a, int i, int j, int rowCount, int colCount);
void minDiagonals(int** a, const int rowCount, const int colCount, int i, int& result, string status);

int main()
{
	srand((unsigned)time(NULL));

	int rowCount, colCount, sum;

	cout << "rowCount = "; cin >> rowCount;
	cout << "colCount = "; cin >> colCount;

	int** a = new int* [rowCount];
	for (int i = 0; i < rowCount; i++)
		a[i] = new int[colCount];

	InputRows(a, rowCount, colCount, 0);
	PrintRows(a, rowCount, colCount, 0);

	sum = 0;
	bool result = false;

	SumInColResult(a, rowCount, colCount, sum, result, 0);

	if(result)
		cout << "Sum in columns without negative numbers: " << sum << endl;
	else
		cout << "There is at least 1 negative number in every column" << endl;
	cout << endl;

	minDiagonals(a, rowCount, colCount, 0, a[0][0], "first");


	for (int i = 0; i < rowCount; i++)
		delete[] a[i];
	delete[] a;

	return 0;
}

void PrintRow(int** a, const int rowNo, const int colCount, int colNo)
{
	cout << setw(4) << a[rowNo][colNo];
	if (colNo < colCount - 1)
		PrintRow(a, rowNo, colCount, colNo + 1);
	else
		cout << endl;
}

void PrintRows(int** a, const int rowCount, const int colCount, int rowNo)
{
	PrintRow(a, rowNo, colCount, 0);
	if (rowNo < rowCount - 1)
		PrintRows(a, rowCount, colCount, rowNo + 1);
	else
		cout << endl;
}

void InputRow(int** a, const int rowNo, const int colCount, int colNo)
{
	cout << "a[" << rowNo << "][" << colNo << "] = ";
	cin >> a[rowNo][colNo];
	if (colNo < colCount - 1)
		InputRow(a, rowNo, colCount, colNo + 1);
	else
		cout << endl;
}

void InputRows(int** a, const int rowCount, const int colCount, int rowNo)
{
	InputRow(a, rowNo, colCount, 0);
	if (rowNo < rowCount - 1)
		InputRows(a, rowCount, colCount, rowNo + 1);
	else
		cout << endl;
}

void sumInCol(int** a, int& sum, bool& isThereNegative, int i, int j, const int rowCount)
{
	if (j < rowCount)
	{
		if (a[j][i] < 0)
		{
			isThereNegative = true;
		}
		sum += a[j][i];
		sumInCol(a, sum, isThereNegative, i, j + 1, rowCount);
	}
}

void SumInColResult(int** a, const int rowCount, const int colCount, int& sum, bool& result, int i)
{
	if (i < colCount)
	{
		bool isThereNegative = false;
		int sumCol = 0;
		int j = 0;
		sumInCol(a, sumCol, isThereNegative, i, j, rowCount);
		if (!isThereNegative)
		{
			result = true;
			sum += sumCol;
		}
		SumInColResult(a, rowCount, colCount, sum, result, i + 1);
	}
}

int MIN(int a, int b)
{
	return (a < b) ? a : b;
}

int sumDiagonalFirst(int** a, int i, int j, int rowCount)
{
	if (i >= 0 && j <= rowCount - 1)
		return abs(a[j][i]) + sumDiagonalFirst(a, i - 1, j + 1, rowCount);
	else
		return 0;
}

int sumDiagonalSecond(int** a, int i, int j, int rowCount, int colCount)
{
	if (j >= 0 && i <= colCount - 1)
		return abs(a[j][i]) + sumDiagonalSecond(a, i + 1, j - 1, rowCount, colCount);
	else
		return 0;
}

void minDiagonals(int** a, const int rowCount, const int colCount, int i, int& result, string status)
{
	if (status == "first")
	{
		if (i != colCount - 1)
		{
			result = MIN(result, sumDiagonalFirst(a, i, 0, rowCount));
			minDiagonals(a, rowCount, colCount, i + 1, result, "first");
		}
		else
			minDiagonals(a, rowCount, colCount, colCount - 1, result, "second");
	}
	else
	{
		if (i >= colCount - MIN(colCount, rowCount) + 1)
		{
			result = MIN(result, sumDiagonalSecond(a, colCount - 1, rowCount - 1, rowCount, colCount));
			minDiagonals(a, rowCount, colCount, i - 1, result, "second");
		}
		else
			cout << "Minimum among the sums of the absolute values of the elements of the diagonals parallel to the secondary diagonal of the matrix: " << result << endl;
	}
}