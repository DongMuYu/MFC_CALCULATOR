#pragma once

#include "Calculator.h"

class CTest
{
public:
    CTest();
    ~CTest();

    // ≤‚ ‘∂‘œÛ
    Calculator calc;

    void TestSyntaxValidator();
    void TestBuildInfix();
    void TestInfixToPostfix();
    void TestCalculatorStack();
    void TestVariantToCString();
    void TestNumberHandling();
    void TestMemoryFunctions();
    void TestAllFunctions();

private:
    void ResetCalculator();
    void PrintTestResult(const CString& testName, bool passed, const CString& details = _T(""));
};