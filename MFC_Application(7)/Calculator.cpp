#include "pch.h"
#include "Calculator.h"

// 构造函数
Calculator::Calculator() :
	result(0.0)
	, currentNumber(0.0)
	, decimalPlace(1.0)
	, numberInProgress(false)
	, decimalPointEncountered(false)
	, hasMemory(false)
	, hasCalculatorProblem(false)
{
}

// 析构函数
Calculator::~Calculator() {}

// 将 MixedType 联合类型转换为 CString 字符串
CString Calculator::VariantToCString(const Calculator::MixedType& item)
{
	// 如果是 CString 类型，直接返回
	if (std::holds_alternative<CString>(item))
	{
		return std::get<CString>(item);
	}
	// 如果是 double 类型，格式化为字符串
	else if (std::holds_alternative<double>(item))
	{
		double val = std::get<double>(item);
		CString str;

		// 判断是否为整数（无小数部分）
		if (val == static_cast<int>(val))
		{
			str.Format(_T("%d"), static_cast<int>(val)); // 整数格式输出
		}
		else
		{
			str.Format(_T("%.10f"), val);     // 先以高精度输出浮点数
			str.TrimRight(_T('0'));           // 去除末尾多余的 0
			str.TrimRight(_T('.'));           // 去除末尾多余的点
		}
		return str;
	}

	// 默认返回空字符串（异常情况）
	return _T("");
}

// 主计算流程：从输入 mixedVec 构建表达式并求值
void Calculator::Calculate()
{
	// 重置中间状态，避免残留数据影响
	ResetIntermediateResults();

	// 第一步：将输入的 mixedVec 转换为中缀表达式（带优先级结构）
	BuildInfix();

	// 第二步：将中缀表达式转换为后缀表达式（逆波兰表示法）
	InfixToPostfix();

	// 第三步：使用栈计算后缀表达式的值
	CalculatorStack();

	// 记忆功能 先清空残留值确保记忆里只有最后的结果
	m_values.clear();
	m_values.push_back(result);
}

// 重置所有中间结果容器和栈，确保计算环境干净
void Calculator::ResetIntermediateResults()
{
	// 不清空中缀表达式存储，可能存在记忆，等待按下清空按钮再清空
	//m_values.clear();     
	f_values.clear();     // 清空后缀表达式存储

	// 不清空 mixedVec，它是用户输入源

	// 清空计算器栈中所有残留元素
	while (!calculator_stack.empty())
	{
		calculator_stack.pop();
	}
}

// ==================== BuildInfix 分解函数开始 ====================

// 处理数字字符（0-9），构建当前数字
void Calculator::HandleDigit(double digit)
{
	if (decimalPointEncountered)
	{
		// 小数部分：权重递减
		decimalPlace *= 0.1;
		currentNumber += digit * decimalPlace;
	}
	else
	{
		// 整数部分：正常累加
		currentNumber = currentNumber * 10 + digit;
	}
	numberInProgress = true; // 标记数字正在构建
}

// 处理小数点 "."
bool Calculator::HandleDecimalPoint()
{
	if (decimalPointEncountered)
	{
		// 错误：重复小数点
		AfxMessageBox(L"错误：多个小数点", MB_OK | MB_ICONERROR);
		ResetNumberState();
		return false;
	}
	decimalPointEncountered = true;
	decimalPlace = 1.0; // 重置小数精度
	return true;
}

// 处理左括号 "("
bool Calculator::HandleLeftParen(bool expectingNumber)
{
	if (!expectingNumber)
	{
		AfxMessageBox(L"错误：左括号前应有操作符", MB_OK | MB_ICONERROR);
		ResetAll();
		return false;
	}
	m_values.push_back(L"(");
	return true;
}

// 处理右括号 ")"
bool Calculator::HandleRightParen()
{
	if (!numberInProgress && m_values.empty())
	{
		AfxMessageBox(L"错误：右括号前缺少操作数", MB_OK | MB_ICONERROR); \
			ResetAll();
		return false;
	}

	// 保存当前数字（如果有）
	if (numberInProgress)
	{
		m_values.push_back(currentNumber);
		ResetNumberState(); // 重置数字状态
	}

	m_values.push_back(L")");
	return true;
}


// 处理一元操作符（%、±、/、²、√）
bool Calculator::HandleUnaryOperator(const CString& op, bool expectingNumber)
{
	// 如果是前置一元操作符 (±)
	if (op == L"±")
	{
		// ±只能在数字前面
		if (!expectingNumber)
		{
			AfxMessageBox(L"错误：±只能在数字前面", MB_OK | MB_ICONERROR);
			return false;
		}

		// 将操作符存入表达式
		m_values.push_back(op);
		// ±后仍然期待数字
		return true;
	}
	// 如果是后置一元操作符 (%, /, ², √)
	else
	{
		// 这些操作符只能在数字后面
		if (expectingNumber)
		{
			AfxMessageBox(L"错误：" + op + L"只能在数字后面", MB_OK | MB_ICONERROR);
			return false;
		}

		// 保存当前数字（如果有）
		CommitCurrentNumber();

		// 将操作符存入表达式
		m_values.push_back(op);

		// 这些操作符后不期待数字
		expectingNumber = false;
		return true;
	}
}

// 保存当前正在构建的数字（如果存在）
void Calculator::CommitCurrentNumber()
{
	if (numberInProgress)
	{
		m_values.push_back(currentNumber);
		ResetNumberState();
	}
}

// 重置数字构建状态
void Calculator::ResetNumberState()
{
	currentNumber = 0.0;
	decimalPlace = 1.0;
	numberInProgress = false;
	decimalPointEncountered = false;
}

// 处理加减操作符（+、-），区分一元和二元
bool Calculator::HandlePlusMinus(const CString& op, bool expectingNumber)
{
	CommitCurrentNumber();

	if (expectingNumber)
	{
		// 一元操作符
		if (op == L"-")
		{
			m_values.push_back(0.0);    // 转换为 0 - ...
			m_values.push_back(L"-");
		}
		// 一元 "+" 忽略
	}
	else
	{
		// 二元操作符
		m_values.push_back(op);
	}
	return true;
}

// 处理其他二元操作符（×、÷ 等）
bool Calculator::HandleBinaryOperator(const CString& op, bool expectingNumber)
{
	if (expectingNumber)
	{
		AfxMessageBox(L"错误：操作符 '" + op + L"' 位置无效", MB_OK | MB_ICONERROR);
		ResetAll();
		return false;
	}

	CommitCurrentNumber();
	m_values.push_back(op);
	return true;
}

// 判断小数点后有多少位数
int Calculator::GetDecimalPlaces(double value) {
	if (value == 0.0) return 0;

	// 格式化为字符串，最多保留6位小数，去除尾随0
	CString str;
	str.Format(_T("%.9f"), value); // 固定9位小数

	// 去除尾随的0
	int len = str.GetLength();
	int i = len - 1;
	while (i > 0 && str[i] == '0') {
		--i;
	}

	// 检查是否还有小数点
	if (i >= 0 && str[i] == '.') {
		return 0; // 去除所有小数后变成整数
	}

	// 找小数点位置
	int dotPos = str.Find('.');
	if (dotPos == -1) {
		return 0;
	}

	// 返回小数点后非零部分的位数（实际是最后非零位的位置）
	return i - dotPos;
}

// ==================== BuildInfix 主函数 ====================

// 将 mixedVec 中的输入序列构建成中缀表达式（m_values）
void Calculator::BuildInfix()
{

	ResetNumberState(); // 重置成员变量状态
	bool expectingNumber = true;   // 当前是否期待一个数字或 '('

	// 如果 mixedVec 为空但有记忆值，使用记忆中的最后一个值作为起始
	if (hasMemory && !m_values.empty()) {

		// 获取记忆值为当前值便于追加
		currentNumber = std::get<double>(m_values.front());

		// 删除当前的记忆值避免残留
		m_values.clear();

		double intPart;
		double fracPart = modf(currentNumber, &intPart);
		if (std::abs(fracPart) > 1e-10) {
			decimalPointEncountered = true;
			//AfxMessageBox(L"追加小数");
		}
		else {
			decimalPointEncountered = false;
			//AfxMessageBox(L"追加整数");
		}

		int decimalDigits = GetDecimalPlaces(currentNumber);
		decimalPlace = 1.0;
		for (int i = 0; i < decimalDigits; ++i) {
			decimalPlace *= 0.1;
		}

		numberInProgress = true;
		expectingNumber = false;

		// 清除记忆标记
		hasMemory = false;
	}
	// 遍历输入混合向量 mixedVec
	for (const auto& token : mixedVec)
	{
		// 情况1：当前 token 是数字（double）
		if (std::holds_alternative<double>(token))
		{
			double digit = std::get<double>(token);
			HandleDigit(digit);
			expectingNumber = false; // 数字后期待操作符
		}
		// 情况2：当前 token 是字符串（操作符或括号等）
		else if (std::holds_alternative<CString>(token))
		{
			CString strToken = std::get<CString>(token);

			if (strToken == L".")
			{
				if (!HandleDecimalPoint())
					return;
			}
			else if (strToken == L"/" || strToken == L"²" || strToken == L"√" || strToken == L"±" || strToken == L"%")
			{
				if (!HandleUnaryOperator(strToken, expectingNumber)) {
					return;
				}

				// 一元操作符后期待操作符或结束
				// 更新 expectingNumber 状态
				if (strToken == L"±")
				{
					// ±后仍然期待数字
					expectingNumber = true;
				}
				else
				{
					// 后置一元操作符后期待操作符
					expectingNumber = false;
				}
			}
			else if (strToken == L"(")
			{
				if (!HandleLeftParen(expectingNumber))
					return;
				expectingNumber = true;
			}
			else if (strToken == L")")
			{
				if (!HandleRightParen())
					return;
				expectingNumber = false;
			}
			else if (strToken == L"+" || strToken == L"-")
			{
				if (!HandlePlusMinus(strToken, expectingNumber))
					return;
				expectingNumber = true;
			}
			else
			{
				// 其他操作符（×, ÷, 将来可扩展 %, ² 等）
				if (!HandleBinaryOperator(strToken, expectingNumber))
					return;
				expectingNumber = true;
			}
		}
		else
		{
			AfxMessageBox(L"C2:ERROR");
			ResetAll();
			return;
		}
	}

	// 处理最后一个未保存的数字
	if (numberInProgress)
	{
		m_values.push_back(currentNumber);
		ResetNumberState();
	}
	// 表达式不完整（最后是操作符或括号）
	else if (expectingNumber)
	{
		AfxMessageBox(L"错误：表达式不完整", MB_OK | MB_ICONERROR);
		ResetAll();
		return;
	}

	// 添加语法验证
	if (!ValidateInfixSyntax()) {
		AfxMessageBox(L"错误：表达式语法不正确", MB_OK | MB_ICONERROR);
		ResetAll();
		return;
	}
}

// 将中缀表达式 (m_values) 转换为后缀表达式 (f_values)，使用栈实现
void Calculator::InfixToPostfix()
{
	double m_dval = 0;          // 临时存储 double 值
	CString m_cval = L"";       // 临时存储 CString 值

	// 定义操作符优先级函数
	auto getPrecedence = [](const CString& op) -> int
		{
			if (op == L"(") return 0;
			if (op == L"+" || op == L"-") return 1;          // 加减
			if (op == L"×" || op == L"÷") return 2;          // 乘除
			if (op == L"±" || op == L"%") return 3;          // 取负、百分号
			if (op == L"²" || op == L"√" || op == L"/") return 4;  // 幂、开方、倒数
			return 0;
		};

	// 遍历中缀表达式每个元素
	for (auto& m_value : m_values)
	{
		// 情况1：当前元素是数字
		if (std::holds_alternative<double>(m_value))
		{
			m_dval = std::get<double>(m_value);
			f_values.push_back(m_dval);   // 直接加入后缀表达式
		}
		// 情况2：当前元素是字符串（操作符或括号）
		else if (std::holds_alternative<CString>(m_value))
		{
			m_cval = std::get<CString>(m_value);

			// 子情况 A：左括号，直接入栈
			if (m_cval == L"(")
			{
				calculator_stack.push(m_cval);
			}
			// 子情况 B：右括号，弹出直到匹配左括号
			else if (m_cval == L")")
			{
				bool foundLeftParen = false;
				while (!calculator_stack.empty())
				{
					auto top = calculator_stack.top();
					if (std::holds_alternative<CString>(top) && std::get<CString>(top) == L"(")
					{
						calculator_stack.pop(); // 弹出左括号
						foundLeftParen = true;
						break;
					}
					else
					{
						f_values.push_back(std::get<CString>(top));
						calculator_stack.pop();
					}
				}

				if (!foundLeftParen)
				{
					AfxMessageBox(L"缺少左括号！");
					ResetAll();
					return;
				}
			}
			// 子情况 C：普通操作符（+ - × ÷）
			else
			{
				// 弹出所有优先级 >= 当前操作符的栈顶操作符
				while (!calculator_stack.empty() &&
					std::holds_alternative<CString>(calculator_stack.top()) &&
					std::get<CString>(calculator_stack.top()) != L"(" &&
					getPrecedence(std::get<CString>(calculator_stack.top())) >= getPrecedence(m_cval))
				{
					f_values.push_back(std::get<CString>(calculator_stack.top()));
					calculator_stack.pop();
				}

				// 当前操作符入栈
				calculator_stack.push(m_cval);
			}
		}
		else
		{
			AfxMessageBox(L"未知错误！");
			ResetAll();
			return;
		}
	}

	// 最后将栈中剩余操作符全部弹出
	while (!calculator_stack.empty())
	{
		if (std::holds_alternative<CString>(calculator_stack.top()))
		{
			f_values.push_back(std::get<CString>(calculator_stack.top()));
			calculator_stack.pop();
		}
		else
		{
			break; // 非法栈内容
		}
	}
}

// 计算后缀表达式 (f_values)，结果存入 result
void Calculator::CalculatorStack()
{
	// 四舍五入到小数点后6位，防止浮点误差
	auto roundToDecimal = [](double value) -> double
		{
			return round(value * 1e6) / 1e6;
		};

	double m_dval = 0;          // 临时 double 值
	CString m_cval = L"";       // 临时 CString 值

	// 遍历后缀表达式
	for (auto& f_value : f_values)
	{
		// 情况1：操作数（数字）
		if (std::holds_alternative<double>(f_value))
		{
			m_dval = std::get<double>(f_value);
			calculator_stack.push(m_dval); // 入栈
		}
		// 情况2：操作符
		else if (std::holds_alternative<CString>(f_value))
		{
			m_cval = std::get<CString>(f_value);

			// 处理一元操作符
			if (m_cval == L"/" || m_cval == L"²" || m_cval == L"√" || m_cval == L"%" || m_cval == L"±")
			{
				if (calculator_stack.empty()) return;
				double operand = std::get<double>(calculator_stack.top());
				calculator_stack.pop();

				// 执行对应的一元运算
				if (m_cval == L"/")
				{
					if (abs(operand) < 1e-10)
					{
						AfxMessageBox(L"错误：除零", MB_OK | MB_ICONERROR);
						ResetAll();
						return;
					}
					this->result = 1.0 / operand;
				}
				else if (m_cval == L"²")
				{
					this->result = operand * operand;
				}
				else if (m_cval == L"√")
				{
					if (operand < 0)
					{
						AfxMessageBox(L"错误：负数不能开平方", MB_OK | MB_ICONERROR);
						ResetAll();
						return;
					}
					this->result = sqrt(operand);
				}
				else if (m_cval == L"%")
				{
					this->result = operand / 100.0;
				}
				else if (m_cval == L"±")
				{
					this->result = -operand;
				}
			}
			// 处理二元操作符
			else {
				// 弹出右操作数（后进先出）
				if (calculator_stack.empty()) return;
				double right = std::get<double>(calculator_stack.top());
				calculator_stack.pop();

				// 弹出左操作数
				if (calculator_stack.empty()) return;
				double left = std::get<double>(calculator_stack.top());
				calculator_stack.pop();

				// 执行对应运算
				if (m_cval == L"+")
				{
					this->result = left + right;
				}
				else if (m_cval == L"-")
				{
					this->result = left - right; // 注意顺序：左 - 右
				}
				else if (m_cval == L"×")
				{
					this->result = left * right;
				}
				else if (m_cval == L"÷")
				{
					if (abs(right) < 1e-10)
					{
						AfxMessageBox(L"错误：除零", MB_OK | MB_ICONERROR);
						ResetAll();
						return;
					}
					this->result = left / right;
				}
				else
				{
					AfxMessageBox(L"未知操作符");
					ResetAll();
					return;
				}
			}

			// 四舍五入后压入栈
			this->result = roundToDecimal(this->result);
			calculator_stack.push(this->result);
		}
	}

	// 最终栈顶即为结果
	if (!calculator_stack.empty() && std::holds_alternative<double>(calculator_stack.top()))
	{
		this->result = std::get<double>(calculator_stack.top());
		calculator_stack.pop();
	}
	else
	{
		// AfxMessageBox(L"计算结果异常");
		ResetAll();
		this->result = 0.0;
	}
}

// 当出现计算错误时，重置所有成员变量，用于清空计算器状态
void Calculator::ResetAll()
{
	mixedVec.clear();
	m_values.clear();
	f_values.clear();
	displayStr.Empty();

	// 重置记忆标记
	hasMemory = false;

	// 标记计算错误
	hasCalculatorProblem = true;

	result = 0.0;

	// 清空栈中所有元素
	while (!calculator_stack.empty())
	{
		calculator_stack.pop();
	}
}

// 更新显示字符串：清空现有文本并根据输入值渲染当前显示文字
void Calculator::UpdateDisplayWithDigit()
{
	// 将 mixedVec 最后一个元素转为字符串并追加到显示串
	displayStr += VariantToCString(mixedVec.back());
}

// 辅助函数
bool Calculator::IsBinaryOperator(const CString& op)
{
	return op == L"+" || op == L"-" || op == L"×" || op == L"÷";
}

bool Calculator::IsUnaryOperator(const CString& op)
{
	return op == L"±" || op == L"²" || op == L"√" || op == L"/" || op == L"%";
}

// 语法验证器
bool Calculator::ValidateInfixSyntax()
{
	int parenCount = 0; // 括号计数器
	bool expectingOperand = true; // 当前是否期待操作数
	bool lastWasPrefixUnary = false; // 上一个是否是前置一元操作符
	bool lastWasPostfixUnary = false; // 上一个是否是后置一元操作符

	for (size_t i = 0; i < m_values.size(); ++i)
	{
		const auto& item = m_values[i];

		// 情况1：数字
		if (std::holds_alternative<double>(item))
		{
			if (!expectingOperand)
			{
				AfxMessageBox(L"错误：此处不应出现数字", MB_OK | MB_ICONERROR);
				return false;
			}

			expectingOperand = false;
			lastWasPrefixUnary = false;
			lastWasPostfixUnary = false;
		}
		// 情况2：操作符或括号
		else if (std::holds_alternative<CString>(item))
		{
			CString op = std::get<CString>(item);

			if (op == L"(")
			{
				if (!expectingOperand)
				{
					AfxMessageBox(L"错误：左括号前应有操作符", MB_OK | MB_ICONERROR);
					return false;
				}
				parenCount++;
				expectingOperand = true;
				lastWasPrefixUnary = false;
				lastWasPostfixUnary = false;
			}
			else if (op == L")")
			{
				if (expectingOperand || parenCount <= 0 || lastWasPrefixUnary)
				{
					AfxMessageBox(L"错误：括号不匹配或右括号位置错误", MB_OK | MB_ICONERROR);
					return false;
				}
				parenCount--;
				expectingOperand = false;
				lastWasPrefixUnary = false;
				lastWasPostfixUnary = false;
			}
			else if (op == L"±")
			{
				// ±只能在操作数前面
				if (!expectingOperand)
				{
					AfxMessageBox(L"错误：±只能在操作数前面", MB_OK | MB_ICONERROR);
					return false;
				}
				if (lastWasPrefixUnary)
				{
					AfxMessageBox(L"错误：连续的前置一元操作符", MB_OK | MB_ICONERROR);
					return false;
				}
				lastWasPrefixUnary = true;
				expectingOperand = true; // ±后期待操作数
				lastWasPostfixUnary = false;
			}
			else if (op == L"%" || op == L"/" || op == L"²" || op == L"√")
			{
				// 这些一元操作符只能在操作数后面
				if (expectingOperand || lastWasPrefixUnary || lastWasPostfixUnary)
				{
					AfxMessageBox(L"错误：" + op + L"只能在操作数后面", MB_OK | MB_ICONERROR);
					return false;
				}
				lastWasPostfixUnary = true;
				expectingOperand = false; // 后置一元操作符后期待操作符
				lastWasPrefixUnary = false;
			}
			else if (IsBinaryOperator(op))
			{
				// 二元操作符
				if (expectingOperand || lastWasPrefixUnary)
				{
					AfxMessageBox(L"错误：操作符 '" + op + L"' 前缺少操作数", MB_OK | MB_ICONERROR);
					return false;
				}

				// 检查后面是否还有操作数
				if (i == m_values.size() - 1)
				{
					AfxMessageBox(L"错误：操作符 '" + op + L"' 后缺少操作数", MB_OK | MB_ICONERROR);
					return false;
				}

				expectingOperand = true;
				lastWasPrefixUnary = false;
				lastWasPostfixUnary = false;
			}
			else
			{
				AfxMessageBox(L"错误：未知操作符 '" + op + L"'", MB_OK | MB_ICONERROR);
				return false;
			}
		}
	}

	// 检查括号是否匹配
	if (parenCount != 0)
	{
		AfxMessageBox(L"错误：括号不匹配", MB_OK | MB_ICONERROR);
		return false;
	}

	// 检查表达式是否以完整的操作数结束
	if (expectingOperand || lastWasPrefixUnary)
	{
		//AfxMessageBox(L"错误：表达式不完整，缺少操作数", MB_OK | MB_ICONERROR);
		return false;
	}

	return true;
}

