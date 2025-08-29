#pragma once

#include <stack>
#include <vector>
#include <variant>

class Calculator
{
public:
	// 构造函数
	Calculator::Calculator();

	// 析构函数
	Calculator::~Calculator();

	// 测试类友元声明
	friend class CTest;

	// 输入混合值容器
	using MixedType = std::variant<CString, double>;
	std::vector<MixedType> mixedVec;

	// 记录字符串长度
	std::vector<int> displayLengths;

	// 记录中缀表达式
	std::vector<MixedType> m_values;

	// 记录后缀表达式
	std::vector<MixedType> f_values;

	// 计算使用栈
	std::stack<MixedType> calculator_stack;

	// 记录计算结果
	double result;

	// 显示字符串
	CString displayStr;

	// 主计算函数
	void Calculate();

	// 输入混合参数列表转中缀表达式
	void BuildInfix();

	// 中缀表达式转后缀表达式（逆波兰表达式）
	void InfixToPostfix();

	// 计算数值
	void CalculatorStack();

	// 数字按钮更新函数
	void UpdateDisplayWithDigit();

	//// 操作符更新操作
	//void UpdateDisplayWithSpecialOperation();

	// 数值转字符串
	CString VariantToCString(const Calculator::MixedType& item);

	//void AppendToDisplay(CString str);

	// 重置参数
	void ResetAll();

	// 重置中间状态
	void ResetIntermediateResults();

	// 判断小数点后有多少位数
	int GetDecimalPlaces(double value);

	// 记忆功能相关方法
	void MemoryClear() { m_values.clear(); }
	void MemoryRecall() { /* 从记忆恢复 */ }
	void MemoryAdd(double value) { /* 添加到记忆 */ }
	void MemorySubtract(double value) { /* 从记忆减去 */ }

	// 标记存在记忆
	bool hasMemory;

	// 标记计算错误
	bool hasCalculatorProblem;

	// 语法验证器
	bool ValidateInfixSyntax();

	// 辅助函数
	bool IsBinaryOperator(const CString& op);
	bool IsUnaryOperator(const CString& op);

private:
	// 用于 BuildInfix 的中间状态
	double currentNumber = 0.0;             // 当前正在解析的数字
	double decimalPlace = 1.0;              // 小数位权重
	bool numberInProgress = false;          // 是否正在构建一个数字
	bool decimalPointEncountered = false;   // 是否已遇到小数点 

private:
	// ==================== BuildInfix 拆分出的私有辅助函数 ====================

	// 处理数字字符（0-9），构建当前数字
	// 参数：
	//   digit: 当前数字字符对应的数值（0.0 ~ 9.0）
	void HandleDigit(double digit);

	// 处理小数点 "."
	// 返回值：true 表示处理成功，false 表示出现错误（如重复小数点）
	// 参数：
	bool HandleDecimalPoint();

	// 处理左括号 "("
	// 返回值：true 表示处理成功，false 表示语法错误
	// 参数：
	//   expectingNumber: 当前是否期待一个操作数（数字或"("）
	bool HandleLeftParen(bool expectingNumber);

	// 处理右括号 ")"
	// 返回值：true 表示处理成功，false 表示语法错误
	// 参数：
	bool HandleRightParen();

	// 处理一元操作符 "（%、±、/、²、√）"
	// 返回值：true 表示处理成功，false 表示语法错误
	bool HandleUnaryOperator(const CString& op, bool expectingNumber);


	// 保存当前正在构建的数字（如果存在）
	// 调用此函数将 currentNumber 推入 m_values 并重置状态
	// 参数：
	void CommitCurrentNumber();

	// 重置数字构建状态（清零 currentNumber 等变量）
	void ResetNumberState();

	// 处理加减操作符（+、-），区分一元和二元
	// 返回值：true 成功，false 出错
	// 参数：
	//   op: 操作符字符串（L"+" 或 L"-"）
	//   expectingNumber: 当前是否期待一个操作数
	bool HandlePlusMinus(const CString& op, bool expectingNumber);

	// 处理其他二元操作符（如 ×、÷，将来可扩展 %、^ 等）
	// 返回值：true 成功，false 出错
	// 参数：
	//   op: 操作符字符串
	//   expectingNumber: 当前是否期待一个操作数
	bool HandleBinaryOperator(const CString& op, bool expectingNumber);

};

