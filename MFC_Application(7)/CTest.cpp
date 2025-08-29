#include "pch.h"
#include "CTest.h"
#include "Calculator.h"
#include <cassert>


CTest::CTest() {

}

CTest::~CTest() {

}

// 语法验证器测试示例
void CTest::TestSyntaxValidator()
{
    AfxMessageBox(L"开始语法验证器测试...", MB_OK | MB_ICONINFORMATION);

    int testCount = 0;
    int passedCount = 0;

    // 测试用例1：正确的基本表达式
    // 1 + 2 * 3
    testCount++;
    calc.m_values = { 1.0, CString(L"+"), 2.0, CString(L"×"), 3.0 };
    if (calc.ValidateInfixSyntax() == true) {
        passedCount++;
        AfxMessageBox(L"测试1通过: 1 + 2 * 3", MB_OK | MB_ICONINFORMATION);
    }
    else {
        AfxMessageBox(L"测试1失败: 1 + 2 * 3", MB_OK | MB_ICONERROR);
    }

    // 测试用例2：带括号的正确表达式  
    // (1 + 2) * 3
    testCount++;
    calc.m_values = { CString(L"("), 1.0, CString(L"+"), 2.0, CString(L")"), CString(L"×"), 3.0 };
    if (calc.ValidateInfixSyntax() == true) {
        passedCount++;
        AfxMessageBox(L"测试2通过: (1 + 2) * 3", MB_OK | MB_ICONINFORMATION);
    }
    else {
        AfxMessageBox(L"测试2失败: (1 + 2) * 3", MB_OK | MB_ICONERROR);
    }

    // 测试用例3：带前置一元操作符的正确表达式
    // 1 + ±2 * 3
    testCount++;
    calc.m_values = { 1.0, CString(L"+"), CString(L"±"), 2.0, CString(L"×"), 3.0 };
    if (calc.ValidateInfixSyntax() == true) {
        passedCount++;
        AfxMessageBox(L"测试3通过: 1 + ±2 * 3", MB_OK | MB_ICONINFORMATION);
    }
    else {
        AfxMessageBox(L"测试3失败: 1 + ±2 * 3", MB_OK | MB_ICONERROR);
    }

    // 测试用例4：带后置一元操作符的正确表达式
    // 1 + 2% * 3²
    testCount++;
    calc.m_values = { 1.0, CString(L"+"), 2.0, CString(L"%"), CString(L"×"), 3.0, CString(L"²") };
    if (calc.ValidateInfixSyntax() == true) {
        passedCount++;
        AfxMessageBox(L"测试4通过: 1 + 2% * 3²", MB_OK | MB_ICONINFORMATION);
    }
    else {
        AfxMessageBox(L"测试4失败: 1 + 2% * 3²", MB_OK | MB_ICONERROR);
    }

    // 测试用例5：复杂混合表达式
    // 1 + ±2% -3² * 4/
    testCount++;
    calc.m_values = {
        1.0, CString(L"+"), CString(L"±"), 2.0, CString(L"%"),
        CString(L"-"), 3.0, CString(L"²"), CString(L"×"), 4.0, CString(L"/")
    };
    if (calc.ValidateInfixSyntax() == true) {
        passedCount++;
        AfxMessageBox(L"测试5通过: 1 + ±2% -3² * 4/", MB_OK | MB_ICONINFORMATION);
    }
    else {
        AfxMessageBox(L"测试5失败: 1 + ±2% -3² * 4/", MB_OK | MB_ICONERROR);
    }

    // 测试用例6：错误 - 连续二元操作符
    // 1 + * 2
    testCount++;
    calc.m_values = { 1.0, CString(L"+"), CString(L"×"), 2.0 };
    if (calc.ValidateInfixSyntax() == false) {
        passedCount++;
        AfxMessageBox(L"测试6通过: 检测到错误 - 1 + * 2", MB_OK | MB_ICONINFORMATION);
    }
    else {
        AfxMessageBox(L"测试6失败: 未检测到错误 - 1 + * 2", MB_OK | MB_ICONERROR);
    }

    // 测试用例7：错误 - 表达式以二元操作符结束
    // 1 + 2 *
    testCount++;
    calc.m_values = { 1.0, CString(L"+"), 2.0, CString(L"×") };
    if (calc.ValidateInfixSyntax() == false) {
        passedCount++;
        AfxMessageBox(L"测试7通过: 检测到错误 - 1 + 2 *", MB_OK | MB_ICONINFORMATION);
    }
    else {
        AfxMessageBox(L"测试7失败: 未检测到错误 - 1 + 2 *", MB_OK | MB_ICONERROR);
    }

    // 测试用例8：错误 - 前置一元操作符在错误位置
    // 1 ± + 2
    testCount++;
    calc.m_values = { 1.0, CString(L"±"), CString(L"+"), 2.0 };
    if (calc.ValidateInfixSyntax() == false) {
        passedCount++;
        AfxMessageBox(L"测试8通过: 检测到错误 - 1 ± + 2", MB_OK | MB_ICONINFORMATION);
    }
    else {
        AfxMessageBox(L"测试8失败: 未检测到错误 - 1 ± + 2", MB_OK | MB_ICONERROR);
    }

    // 测试用例9：错误 - 后置一元操作符在错误位置
    // %1 + 2
    testCount++;
    calc.m_values = { CString(L"%"), 1.0, CString(L"+"), 2.0 };
    if (calc.ValidateInfixSyntax() == false) {
        passedCount++;
        AfxMessageBox(L"测试9通过: 检测到错误 - %1 + 2", MB_OK | MB_ICONINFORMATION);
    }
    else {
        AfxMessageBox(L"测试9失败: 未检测到错误 - %1 + 2", MB_OK | MB_ICONERROR);
    }

    // 测试用例10：错误 - 连续前置一元操作符
    // ±±2
    testCount++;
    calc.m_values = { CString(L"±"), CString(L"±"), 2.0 };
    if (calc.ValidateInfixSyntax() == false) {
        passedCount++;
        AfxMessageBox(L"测试10通过: 检测到错误 - ±±2", MB_OK | MB_ICONINFORMATION);
    }
    else {
        AfxMessageBox(L"测试10失败: 未检测到错误 - ±±2", MB_OK | MB_ICONERROR);
    }

    // 测试用例11：错误 - 连续后置一元操作符
    // 2%²
    testCount++;
    calc.m_values = { 2.0, CString(L"%"), CString(L"²") };
    if (calc.ValidateInfixSyntax() == false) {
        passedCount++;
        AfxMessageBox(L"测试11通过: 检测到错误 - 2%²", MB_OK | MB_ICONINFORMATION);
    }
    else {
        AfxMessageBox(L"测试11失败: 未检测到错误 - 2%²", MB_OK | MB_ICONERROR);
    }

    // 测试用例12：错误 - 括号不匹配
    // (1 + 2
    testCount++;
    calc.m_values = { CString(L"("), 1.0, CString(L"+"), 2.0 };
    if (calc.ValidateInfixSyntax() == false) {
        passedCount++;
        AfxMessageBox(L"测试12通过: 检测到错误 - (1 + 2", MB_OK | MB_ICONINFORMATION);
    }
    else {
        AfxMessageBox(L"测试12失败: 未检测到错误 - (1 + 2", MB_OK | MB_ICONERROR);
    }

    // 测试用例13：正确 - 只有数字
    // 123.45
    testCount++;
    calc.m_values = { 123.45 };
    if (calc.ValidateInfixSyntax() == true) {
        passedCount++;
        AfxMessageBox(L"测试13通过: 123.45", MB_OK | MB_ICONINFORMATION);
    }
    else {
        AfxMessageBox(L"测试13失败: 123.45", MB_OK | MB_ICONERROR);
    }

    // 测试用例14：正确 - 只有带一元操作符的数字
    // ±123.45%
    testCount++;
    calc.m_values = { CString(L"±"), 123.45, CString(L"%") };
    if (calc.ValidateInfixSyntax() == true) {
        passedCount++;
        AfxMessageBox(L"测试14通过: ±123.45%", MB_OK | MB_ICONINFORMATION);
    }
    else {
        AfxMessageBox(L"测试14失败: ±123.45%", MB_OK | MB_ICONERROR);
    }

    // 测试用例15：错误 - 只有操作符
    // +*
    testCount++;
    calc.m_values = { CString(L"+"), CString(L"×") };
    if (calc.ValidateInfixSyntax() == false) {
        passedCount++;
        AfxMessageBox(L"测试15通过: 检测到错误 - +*", MB_OK | MB_ICONINFORMATION);
    }
    else {
        AfxMessageBox(L"测试15失败: 未检测到错误 - +*", MB_OK | MB_ICONERROR);
    }

    // 显示最终结果
    CString resultMsg;
    resultMsg.Format(L"测试完成！\n总共测试: %d\n通过: %d\n失败: %d",
        testCount, passedCount, testCount - passedCount);
    AfxMessageBox(resultMsg, MB_OK | (passedCount == testCount ? MB_ICONINFORMATION : MB_ICONERROR));
}

void CTest::ResetCalculator()
{
    calc.ResetAll();
    calc.mixedVec.clear();
    calc.m_values.clear();
    calc.f_values.clear();
}

void CTest::PrintTestResult(const CString& testName, bool passed, const CString& details)
{
    CString message;
    message.Format(L"%s: %s", testName, passed ? L"通过" : L"失败");
    if (!details.IsEmpty()) {
        message += L" - " + details;
    }
    AfxMessageBox(message, MB_OK | (passed ? MB_ICONINFORMATION : MB_ICONERROR));
}

void CTest::TestAllFunctions()
{
    AfxMessageBox(L"开始全面测试Calculator类...", MB_OK | MB_ICONINFORMATION);

    TestSyntaxValidator();
    TestVariantToCString();
    TestNumberHandling();
    TestBuildInfix();
    TestInfixToPostfix();
    TestCalculatorStack();
    TestMemoryFunctions();

    AfxMessageBox(L"所有测试完成！", MB_OK | MB_ICONINFORMATION);
}


void CTest::TestVariantToCString()
{
    AfxMessageBox(L"开始VariantToCString测试...", MB_OK | MB_ICONINFORMATION);

    int testCount = 0;
    int passedCount = 0;

    // 测试整数
    testCount++;
    Calculator::MixedType intValue = 42.0;
    CString result = calc.VariantToCString(intValue);
    if (result == "42") passedCount++;

    // 测试小数
    testCount++;
    Calculator::MixedType doubleValue = 3.14159;
    result = calc.VariantToCString(doubleValue);
    if (result == "3.14159") passedCount++;

    // 测试字符串
    testCount++;
    Calculator::MixedType stringValue = CString(L"+");
    result = calc.VariantToCString(stringValue);
    if (result == "+") passedCount++;

    // 测试去除尾随零
    testCount++;
    Calculator::MixedType decimalValue = 2.500;
    result = calc.VariantToCString(decimalValue);
    if (result == "2.5") passedCount++;

    CString resultMsg;
    resultMsg.Format(L"VariantToCString测试完成！\n通过: %d/%d", passedCount, testCount);
    AfxMessageBox(resultMsg, MB_OK | (passedCount == testCount ? MB_ICONINFORMATION : MB_ICONERROR));
}

void CTest::TestNumberHandling()
{
    AfxMessageBox(L"开始数字处理测试...", MB_OK | MB_ICONINFORMATION);

    ResetCalculator();

    // 测试整数输入
    calc.HandleDigit(1);
    calc.HandleDigit(2);
    calc.HandleDigit(3);
    calc.CommitCurrentNumber();
    bool test1 = (calc.currentNumber == 123.0 && !calc.numberInProgress);

    ResetCalculator();

    // 测试小数输入
    calc.HandleDigit(1);
    calc.HandleDigit(2);
    calc.HandleDecimalPoint();
    calc.HandleDigit(3);
    calc.HandleDigit(4);
    calc.CommitCurrentNumber();
    bool test2 = (abs(calc.currentNumber - 12.34) < 1e-10 && !calc.numberInProgress);

    ResetCalculator();

    // 测试重复小数点错误
    calc.HandleDigit(1);
    calc.HandleDecimalPoint();
    calc.HandleDigit(2);
    bool test3 = !calc.HandleDecimalPoint(); // 应该返回false

    PrintTestResult(L"整数处理测试", test1, L"123 -> 123.0");
    PrintTestResult(L"小数处理测试", test2, L"12.34 -> 12.34");
    PrintTestResult(L"重复小数点测试", test3, L"检测到重复小数点错误");
}

void CTest::TestBuildInfix()
{
    AfxMessageBox(L"开始BuildInfix测试...", MB_OK | MB_ICONINFORMATION);

    ResetCalculator();

    // 测试简单表达式构建
    calc.mixedVec = { 1.0, CString(L"+"), 2.0, CString(L"×"), 3.0 };
    calc.BuildInfix();

    bool test1 = (calc.m_values.size() == 5);
    bool test2 = std::holds_alternative<double>(calc.m_values[0]) &&
        std::get<CString>(calc.m_values[1]) == L"+" &&
        std::holds_alternative<double>(calc.m_values[2]) &&
        std::get<CString>(calc.m_values[3]) == L"×" &&
        std::holds_alternative<double>(calc.m_values[4]);

    ResetCalculator();

    // 测试带一元操作符的表达式
    calc.mixedVec = { CString(L"±"), 2.0, CString(L"%"), CString(L"+"), 3.0 };
    calc.BuildInfix();

    bool test3 = (calc.m_values.size() == 5);
    bool test4 = std::get<CString>(calc.m_values[0]) == L"±" &&
        std::holds_alternative<double>(calc.m_values[1]) &&
        std::get<CString>(calc.m_values[2]) == L"%" &&
        std::get<CString>(calc.m_values[3]) == L"+" &&
        std::holds_alternative<double>(calc.m_values[4]);

    PrintTestResult(L"简单表达式构建", test1 && test2, L"1 + 2 × 3");
    PrintTestResult(L"一元操作符构建", test3 && test4, L"±2% + 3");
}

void CTest::TestInfixToPostfix()
{
    AfxMessageBox(L"开始InfixToPostfix测试...", MB_OK | MB_ICONINFORMATION);

    ResetCalculator();

    // 测试简单中缀转后缀
    calc.m_values = { 1.0, CString(L"+"), 2.0, CString(L"×"), 3.0 };
    calc.InfixToPostfix();

    bool test1 = (calc.f_values.size() == 5);
    bool test2 = std::holds_alternative<double>(calc.f_values[0]) &&
        std::holds_alternative<double>(calc.f_values[1]) &&
        std::holds_alternative<double>(calc.f_values[2]) &&
        std::get<CString>(calc.f_values[3]) == L"×" &&
        std::get<CString>(calc.f_values[4]) == L"+";

    ResetCalculator();

    // 测试带括号的表达式
    calc.m_values = { CString(L"("), 1.0, CString(L"+"), 2.0, CString(L")"), CString(L"×"), 3.0 };
    calc.InfixToPostfix();

    bool test3 = (calc.f_values.size() == 5);
    bool test4 = std::holds_alternative<double>(calc.f_values[0]) &&
        std::holds_alternative<double>(calc.f_values[1]) &&
        std::get<CString>(calc.f_values[2]) == L"+" &&
        std::holds_alternative<double>(calc.f_values[3]) &&
        std::get<CString>(calc.f_values[4]) == L"×";

    PrintTestResult(L"简单中缀转后缀", test1 && test2, L"1 2 3 × +");
    PrintTestResult(L"带括号中缀转后缀", test3 && test4, L"1 2 + 3 ×");
}

void CTest::TestCalculatorStack()
{
    AfxMessageBox(L"开始CalculatorStack测试...", MB_OK | MB_ICONINFORMATION);

    ResetCalculator();

    // 测试简单计算
    calc.f_values = { 1.0, 2.0, CString(L"+") };
    calc.CalculatorStack();
    bool test1 = (abs(calc.result - 3.0) < 1e-10);

    ResetCalculator();

    // 测试复杂计算
    calc.f_values = { 2.0, 3.0, CString(L"×"), 4.0, CString(L"+") }; // 2 * 3 + 4
    calc.CalculatorStack();
    bool test2 = (abs(calc.result - 10.0) < 1e-10);

    ResetCalculator();

    // 测试一元操作符
    calc.f_values = { 4.0, CString(L"√") }; // √4
    calc.CalculatorStack();
    bool test3 = (abs(calc.result - 2.0) < 1e-10);

    ResetCalculator();

    // 测试除零错误处理
    calc.f_values = { 1.0, 0.0, CString(L"÷") };
    calc.CalculatorStack();
    bool test4 = calc.hasCalculatorProblem; // 应该标记为有计算问题

    PrintTestResult(L"简单加法计算", test1, L"1 + 2 = 3");
    PrintTestResult(L"复杂表达式计算", test2, L"2 × 3 + 4 = 10");
    PrintTestResult(L"一元操作符计算", test3, L"√4 = 2");
    PrintTestResult(L"除零错误处理", test4, L"检测到除零错误");
}

void CTest::TestMemoryFunctions()
{
    AfxMessageBox(L"开始内存功能测试...", MB_OK | MB_ICONINFORMATION);

    ResetCalculator();

    // 测试记忆功能
    calc.result = 42.0;
    calc.m_values.push_back(calc.result);
    calc.hasMemory = true;

    // 模拟记忆调用
    calc.mixedVec = { CString(L"+"), 8.0 };
    calc.BuildInfix();

    bool test1 = (calc.m_values.size() == 3);
    bool test2 = std::holds_alternative<double>(calc.m_values[0]) &&
        std::get<CString>(calc.m_values[1]) == L"+" &&
        std::holds_alternative<double>(calc.m_values[2]);

    PrintTestResult(L"记忆功能测试", test1 && test2, L"记忆值42 + 8");
}

