#include "pch.h"
#include "CppUnitTest.h"
#include "../main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace SimpleMatrixTests
{
    TEST_CLASS(SimpleMatrixTests)
    {
    public:

        TEST_METHOD(Test_MIN)
        {
            Assert::AreEqual(3, MIN(3, 5));
            Assert::AreEqual(-2, MIN(-2, 7));
            Assert::AreEqual(0, MIN(0, 10));
        }

        TEST_METHOD(Test_SumInColResult)
        {
            const int rows = 3, cols = 3;
            int** a = new int* [rows];
            for (int i = 0; i < rows; i++)
                a[i] = new int[cols];

            int values[3][3] = {
                {1, -2, 3},
                {4, -5, 6},
                {7, -8, 9}
            };

            for (int i = 0; i < rows; ++i)
                for (int j = 0; j < cols; ++j)
                    a[i][j] = values[i][j];

            int sum = 0;
            bool result = false;

            SumInColResult(a, rows, cols, sum, result, 0);

            Assert::IsTrue(result); 
            Assert::AreEqual(30, sum);

            for (int i = 0; i < rows; i++) delete[] a[i];
            delete[] a;
        }

        TEST_METHOD(Test_sumDiagonalFirst)
        {
            const int n = 3;
            int** a = new int* [n];
            for (int i = 0; i < n; i++)
                a[i] = new int[n];

            int values[3][3] = {
                {1, 2, 3},
                {4, 5, 6},
                {7, 8, 9}
            };

            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    a[i][j] = values[i][j];

            int sum = sumDiagonalFirst(a, 2, 0, n);

            Assert::AreEqual(15, sum);

            for (int i = 0; i < n; i++) delete[] a[i];
            delete[] a;
        }

        TEST_METHOD(Test_sumDiagonalSecond)
        {
            const int n = 3;
            int** a = new int* [n];
            for (int i = 0; i < n; i++)
                a[i] = new int[n];

            int values[3][3] = {
                {1, 2, 3},
                {4, 5, 6},
                {7, 8, 9}
            };

            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    a[i][j] = values[i][j];

            int sum = sumDiagonalSecond(a, 0, 2, n, n);

            Assert::AreEqual(15, sum);

            for (int i = 0; i < n; i++) delete[] a[i];
            delete[] a;
        }
    };
}
