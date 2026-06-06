//////////////////////////////////////////////////////////////
//
// 'Cp90Calc' Project
//
//
//	2003/06/20		Modified	by iknow
//
//
//


#ifndef _FUNCTION_CLASS_
#define _FUNCTION_CLASS_

//typedef enum BOOL {FALSE, TRUE};

class CFunction
{
// Protected Member Variables
protected: 
//	static double Variable[26];
//	bool m_bMode; // 0 이면 치환, 1이면 연산

	bool loop;

	double m_fResult;
	int m_nTop;
	int* m_nStack;
	double* m_fValue;
	TCHAR* m_strInfix;
	TCHAR* m_strPostfix;
// Protected Member Functions
protected: // Sub Parts
	bool IsEmpty();
	int PushStack(int);
	int PopStack();
	int GetStack();
	double PushValue(double);
	double PopValue();
//	void PushVar(char, double);
//	double PopVar(char);
//	int IsFunction(const char*);
	int IsOperator(int);
	int GetOrder(int);
protected: // Main Parts
	void Init(); // Initialize
	bool Read(TCHAR* string); // Read input string, Detect which mode
	void Postfix(); // Write infix form equation to postfix form
	void Evaluate(); // Evaluate postfix equation
// Public Member Functions
public:
	CFunction();
	~CFunction();
	double Run(TCHAR* string);
};

#endif
