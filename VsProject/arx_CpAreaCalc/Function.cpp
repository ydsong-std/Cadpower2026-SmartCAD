//////////////////////////////////////////////////////////////
//
// 'Cp90Calc' Project
//
//
//	2003/06/20		Modified	by iknow
//
//
//


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>



#include "stdafx.h"// Afx
#include "Function.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "Arx.h"     
//#include "ads.h"


#define MAX		1024	// 입력 스트링의 최대 문자수
#define TOKEN	20		// 함수의 최대 문자수

/*


#define M_PI 3.1415926535897932384626433832795

// 지원하는 수학 함수
char* Table[] = 
{
	// first element of table -> 키코드 -100
	"fabs",	"fac", "sqrt", "pow", "exp",
	"ln", "log",
	"dtor", "rtod", // deg <-> rad
	"sin", "cos", "tan",
	"sinh", "cosh", "tanh",
	"asin", "acos", "atan", "atan2",
	"step", "ramp", 
	"",		// end of table
};

// A ~ Z 까지의 26개의 변수
double CFunction::Variable[26] = 
{
   '\r', '\r', '\r', '\r', '\r', '\r', '\r', '\r', '\r', '\r', '\r', '\r', '\r',
   '\r', '\r', '\r', '\r', '\r', '\r', '\r', '\r', '\r', '\r', '\r', '\r', '\r',
};

*/

/////////////////////////////////////////////////////////////////////
//	Class Constructor & Destructor
/////////////////////////////////////////////////////////////////////
CFunction::CFunction()
{
	Init();
}

CFunction::~CFunction()
{
	m_fResult = NULL;
//	m_bMode = false;
	m_nTop = 0;
	if (m_nStack) delete[] m_nStack;
	if (m_fValue) delete[] m_fValue;
	if (m_strInfix) delete[] m_strInfix;
	if (m_strPostfix) delete[] m_strPostfix;
}

/////////////////////////////////////////////////////////////////////
//	Public Member Function
/////////////////////////////////////////////////////////////////////

// Main function of class
double CFunction::Run(TCHAR* string)
{
	Init();
	if (!Read(string))
	{
		AfxMessageBox(_T("괄호 갯수가 맞지 않습니다!     "));
		return NULL;
	}
	Postfix();
	Evaluate();
//	if (m_bMode)
		return m_fResult;
//	else
//		return '\r';
}

/////////////////////////////////////////////////////////////////////
//	Protected Member Function - Main parts
/////////////////////////////////////////////////////////////////////

// 초기화 한다.
void CFunction::Init()
{
 	m_fResult = NULL;
// 	m_bMode = false;
	m_nTop = 0;
	m_nStack = 0;
 	m_fValue = 0;
 	m_strInfix = 0;
 	m_strPostfix  = 0;

	loop = 1;

}

// 입력 스트링을 읽어들인다. 
bool CFunction::Read(TCHAR* string)
{
	// 괄호의 갯수가 일치하는지 조사한다.
	int k = 0;
	int nLeftb = 0, nRightb = 0;
	while (string[k])
	{
		switch (string[k])
		{
		case _T('('): nLeftb++; break;
		case _T(')'): nRightb++; break;
		}
		k++;
	}
	if (nLeftb != nRightb)
		return false;

	// 입력 스트링에 있는 공백은 무시한다.
	TCHAR* strTemp = new TCHAR[_tcslen(string)+1];
	int i = 0, j = 0;
	while (string[i])
	{
		while ((string[i] == _T(' ')) || (string[i] == _T(',')) || (string[i] == _T('\t')) || (string[i] == _T('\n')))
			i++;
		strTemp[j] = string[i];
		i++; j++;
	}
	strTemp[j++] = NULL;

/*
	// 치환모드인지 연산 모드인지 판별한다.
	if (isalpha(strTemp[0]) && (strTemp[1] == '=') && (strTemp[2] != '=') && (strTemp[2] != NULL))
		m_bMode = false; // 치환모드
	else
	{
		m_bMode = true; // 연산모드
		if (strTemp[strlen(strTemp)-1] == '=')
			strTemp[strlen(strTemp)-1] = '\0';
	}
*/
	m_strInfix = new TCHAR[_tcslen(strTemp)+1];
	_tcscpy(m_strInfix, strTemp);
	delete[] strTemp;

	return true;
}

// 주어진 infix 형태의 수식을 postfix로 변환한다.
void CFunction::Postfix()
{
	m_nTop = 0;
	m_nStack = new int[MAX];
	m_strPostfix = new TCHAR[MAX];

	// 비교연산자를 내부 표현으로 변환
	int k = 0;
	while (m_strInfix[k])
	{
		if (m_strInfix[k] == _T('=') && m_strInfix[k+1] == _T('='))
		{
			m_strInfix[k++] = -90;
			m_strInfix[k++] = _T(' ');
		}
		else if (m_strInfix[k] == _T('!') && m_strInfix[k+1] == _T('='))
		{
			m_strInfix[k++] = -91;
			m_strInfix[k++] = _T(' ');
		}
		else if (m_strInfix[k] == _T('<'))
		{
			if (m_strInfix[k+1] == _T('='))
			{
				m_strInfix[k++] = -94;
				m_strInfix[k++] = _T(' ');
			}
			else
				m_strInfix[k++] = -92;
		}
		else if (m_strInfix[k] == _T('>'))
		{
			if (m_strInfix[k+1] == _T('='))
			{
				m_strInfix[k++] = -95;
				m_strInfix[k++] = _T(' ');
			}
			else
				m_strInfix[k++] = -93;
		}
		else k++;
	}

	// 연산 순서에 맞게 배치한다.
	int i = 0, j = 0, nCount = 0;
	while (m_strInfix[i])
	{
		// 괄호 처리
		if (m_strInfix[i] == _T('('))
			PushStack(m_strInfix[i++]);
		else if (m_strInfix[i] == _T(')'))
		{
			while (GetStack() != _T('(')) {
				if (loop == 0) break;
				m_strPostfix[j++] = PopStack();
			}				

			PopStack();
			i++;
		}
/*
		else if (m_strInfix[i] == '[')
			PushStack(m_strInfix[i++]);
		else if (m_strInfix[i] == ']')
		{
			while (GetStack() != '[')
				m_strPostfix[j++] = PopStack();
			PopStack();
			PushStack(-120);
			i++;
		}
*/
		// 연산자 처리
		else if (IsOperator(m_strInfix[i]))
		{
			// 부호 연산자 처리
			int flag = (nCount == 0) || m_strInfix[i-1] == _T('(') || m_strInfix[i-1] == _T('[') ||IsOperator(m_strInfix[i-1]);
			if (m_strInfix[i] == _T('-') && flag)
			{
				PushStack(_T('~'));
				i++;
			}
			else if (m_strInfix[i] == _T('+') && flag)
				i++;
			// 치환 연산자 처리
//			else if (m_strInfix[i] == '=' && m_strInfix[i+1] != '=' && m_bMode)
//				i++;
			else
			{
				while(!IsEmpty() && GetOrder(GetStack()) >= GetOrder(m_strInfix[i])) {
					if (loop == 0) break;
					m_strPostfix[j++] = PopStack();
				}
				PushStack(m_strInfix[i++]);
			}
		}
		// 숫자 처리
		else if (_istdigit(m_strInfix[i]) || (m_strInfix[i] == _T('.')))
		{
			while (_istdigit(m_strInfix[i]) || (m_strInfix[i] == _T('.')))
				m_strPostfix[j++] = m_strInfix[i++];
			m_strPostfix[j++] = _T(' ');
		}
		// 문자 처리
		else if (_istalpha(m_strInfix[i]))
		{
			if (_istalpha(m_strInfix[i+1]))
			{
				TCHAR* temp = new TCHAR [20];
				int k = 0;
				while (_istalpha(m_strInfix[i]))
					temp[k++] = m_strInfix[i++];
				temp[k] = _T('\0');

//				if (int code = IsFunction(temp))
//					PushStack(code);

//				else if (!_stricmp(temp, "pi"))
//					m_strPostfix[j++] = -99;
//				delete[] temp;
			}
			else
				m_strPostfix[j++] = m_strInfix[i++];
		}
		else
			i++;
		nCount++;
	}
	
	while (!IsEmpty())
		m_strPostfix[j++] = PopStack();
	m_strPostfix[j++] = _T('\0');
	return;
}

void CFunction::Evaluate()
{
	m_nTop = 0;
	m_fValue = new double[MAX];
	int i = 0;
//	char variable;

	while (m_strPostfix[i])
	{
		// 숫자 처리 부분
		if (_istdigit(m_strPostfix[i]) || m_strPostfix[i] == _T('.'))
		{
			TCHAR *number = new TCHAR[TOKEN];
			int j = 0;
			while (_istdigit(m_strPostfix[i]) || m_strPostfix[i] == _T('.'))
				number[j++] = m_strPostfix[i++];
			number[j] = NULL;
			PushValue(_tstof(number));
		}
		// 연산자 처리 부분
/*
		else if (m_strPostfix[i] == '~') // 부호연산자
		{
			double rvar = PopValue();
			PushValue(-1*rvar);
			i++;
		}
*/
		else if (m_strPostfix[i] == _T('+'))
		{
			double rvar = PopValue();

			if (loop == 0) return;

			double lvar = PopValue();
			PushValue(lvar + rvar);

			i++;
		}
		else if (m_strPostfix[i] == _T('-'))
		{
			double rvar = PopValue();

			if (loop == 0) return;

			double lvar = PopValue();
			PushValue(lvar - rvar);

			i++;
		}
		else if ( m_strPostfix[i] == _T('*') || m_strPostfix[i] == _T('x') ||
											m_strPostfix[i] == _T('X') )  // 곱셈확장.
		{
			double rvar = PopValue();

			if (loop == 0) return;

			double lvar = PopValue();
//-- by iknow... 2005.12.9 --// 0.505*1.49=0.7524 로 나오는 오류 수정...
			double dTemp = lvar * rvar;
			dTemp *= (int)pow(10.0, 9);		//-- by iknow... 2006.5.9 --//
			for (int j=0;j<9;j++)
				dTemp /= (int)pow(10.0, 1);	//-- by iknow... 2006.5.9 --//
			PushValue(dTemp);
//			PushValue(lvar * rvar);
			i++;
		}
		else if (m_strPostfix[i] == _T('/'))
		{
			double rvar = PopValue();

			if (loop == 0) return;

			double lvar = PopValue();
//-- by iknow... 2005.12.9 --// 0.505*1.49=0.7524 로 나오는 오류 수정...
			double dTemp = lvar / rvar;
			dTemp *= (int)pow(10.0, 9);		//-- by iknow... 2006.5.9 --//
			for (int j=0;j<9;j++)
				dTemp /= (int)pow(10.0, 1);	//-- by iknow... 2006.5.9 --//
			PushValue(dTemp);
//			PushValue(lvar / rvar);
			i++;
		}
/*
		else if (m_strPostfix[i] == '%')
		{
			double rvar = PopValue();
			double lvar = PopValue();
			PushValue(fmod(lvar, rvar));
			i++;
		}
		else if (m_strPostfix[i] == '^')
		{
			double rvar = PopValue();
			double lvar = PopValue();
			PushValue(pow(lvar,rvar));
			i++;
		}
		else if (m_strPostfix[i] == '!') // 팩토리얼
		{
			double rvar = (int) PopValue();
			double result = 1;
			for (rvar; rvar > 0; rvar--)
				result *= rvar;
			PushValue(result);
			i++;
		}
		else if (m_strPostfix[i] == '=' && m_bMode == 0)
		{
			double rvar = PopValue();
			PushVar(variable, rvar);
			i++;
		}
		// 비교연산자
		else if (m_strPostfix[i] == -90)
		{
			double rvar = PopValue();
			double lvar = PopValue();
			PushValue(lvar == rvar);
			i++;
		}
		else if (m_strPostfix[i] == -91)
		{
			double rvar = PopValue();
			double lvar = PopValue();
			PushValue(lvar != rvar);
			i++;
		}
		else if (m_strPostfix[i] == -92)
		{
			double rvar = PopValue();
			double lvar = PopValue();
			PushValue(lvar < rvar);
			i++;
		}
		else if (m_strPostfix[i] == -93)
		{
			double rvar = PopValue();
			double lvar = PopValue();
			PushValue(lvar > rvar);
			i++;
		}
		else if (m_strPostfix[i] == -94)
		{
			double rvar = PopValue();
			double lvar = PopValue();
			PushValue(lvar <= rvar);
			i++;
		}
		else if (m_strPostfix[i] == -95)
		{
			double rvar = PopValue();
			double lvar = PopValue();
			PushValue(lvar >= rvar);
			i++;
		}
		// 함수 처리 부분
		else if (m_strPostfix[i] == -99)
		{
			PushValue(M_PI);
			i++;
		}
		else if (m_strPostfix[i] == -100)
		{
			double rvar = PopValue();
			PushValue(fabs(rvar));
			i++;
		}
		else if (m_strPostfix[i] == -101)
		{
			double rvar = (int) PopValue();
			double result = 1;
			for (rvar; rvar > 0; rvar--)
				result *= rvar;
			PushValue(result);
			i++;
		}
		else if (m_strPostfix[i] == -102)
		{
			double rvar = PopValue();
			PushValue(sqrt(rvar));
			i++;
		}
		else if (m_strPostfix[i] == -103)
		{
			double rvar = PopValue();
			double lvar = PopValue();
			PushValue(pow(lvar,rvar));
			i++;
		}
		else if (m_strPostfix[i] == -104)
		{
			double rvar = PopValue();
			PushValue(exp(rvar));
			i++;
		}
		else if (m_strPostfix[i] == -105)
		{
			double rvar = PopValue();
			PushValue(log(rvar));
			i++;
		}
		else if (m_strPostfix[i] == -106)
		{
			double rvar = PopValue();
			PushValue(log10(rvar));
			i++;
		}
		else if (m_strPostfix[i] == -107)
		{
			double rvar = PopValue();
			PushValue(M_PI/180*rvar);
			i++;
		}
		else if (m_strPostfix[i] == -108)
		{
			double rvar = PopValue();
			PushValue(180/M_PI*rvar);
			i++;
		}
		else if (m_strPostfix[i] == -109)
		{
			double rvar = PopValue();
			PushValue(sin(rvar));
			i++;
		}
		else if (m_strPostfix[i] == -110)
		{
			double rvar = PopValue();
			PushValue(cos(rvar));
			i++;
		}
		else if (m_strPostfix[i] == -111)
		{
			double rvar = PopValue();
			PushValue(tan(rvar));
			i++;
		}
		else if (m_strPostfix[i] == -112)
		{
			double rvar = PopValue();
			PushValue(sinh(rvar));
			i++;
		}
		else if (m_strPostfix[i] == -113)
		{
			double rvar = PopValue();
			PushValue(cosh(rvar));
			i++;
		}
		else if (m_strPostfix[i] == -114)
		{
			double rvar = PopValue();
			PushValue(tanh(rvar));
			i++;
		}
		else if (m_strPostfix[i] == -115)
		{
			double rvar = PopValue();
			PushValue(asin(rvar));
			i++;
		}
		else if (m_strPostfix[i] == -116)
		{
			double rvar = PopValue();
			PushValue(acos(rvar));
			i++;
		}
		else if (m_strPostfix[i] == -117)
		{
			double rvar = PopValue();
			PushValue(atan(rvar));
			i++;
		}
		else if (m_strPostfix[i] == -118)
		{
			double rvar = PopValue();
			double lvar = PopValue();
			PushValue(atan2(lvar,rvar));
			i++;
		}
		else if (m_strPostfix[i] == -119)
		{
			double rvar = PopValue();
			PushValue((rvar > 0) ? 1 : 0);
			i++;
		}
		else if (m_strPostfix[i] == -120)
		{
			double rvar = PopValue();
			PushValue((rvar > 0) ? rvar : 0);
			i++;
		}
*/
/*
		// 변수 처리부분. 메모리에서 변수값을 읽어들인다.
		else if (isalpha(m_strPostfix[i]))
		{
			if (i == 0)
				variable = m_strPostfix[i];
			else if (PopVar(m_strPostfix[i]) == '\r')
			{
//aswk				ads_printf("  Error : %c is not defined...\n", m_strPostfix[i]);
				exit(1);
			}
			else
				PushValue(PopVar(m_strPostfix[i]));	
			i++;
		}

*/
		else
			i++;
	}

//	if (m_bMode)

	m_fResult = PopValue();
	return;
}

/////////////////////////////////////////////////////////////////////
//	Protected Member Function - Sub Parts
/////////////////////////////////////////////////////////////////////

// 스택의 모든 항이 비어있는지를 확인한다.
bool CFunction::IsEmpty(void)
{
	if (m_nTop < 1)
		return true;
	else
		return false;
}

// 스택의 가장 마지막 항에 주어진 문자를 입력한다.
int CFunction::PushStack(int ch)
{
	if (m_nTop >= MAX)
	{
		AfxMessageBox(_T("수식이 바르지 않습니다!     "));
		loop = 0;
		return 1;
	}
	m_nStack[m_nTop++] = ch;
	return ch;
}

// 현재 스택에 저장되어 있는 가장 마지막 문자를 읽어들인다.
int CFunction::PopStack(void)
{
	if (m_nTop < 1)
	{
		AfxMessageBox(_T("수식이 바르지 않습니다!     "));
		loop = 0;
		return 1;
	}
	return m_nStack[--m_nTop];
}

int CFunction::GetStack(void)
{
	return (m_nTop < 1) ? -1: m_nStack[m_nTop-1];
}

// 스택의 가장 마지막 항에 주어진 값을 입력한다.
double CFunction::PushValue(double value)
{
	if (m_nTop >= MAX)
	{
		AfxMessageBox(_T("수식이 바르지 않습니다!     "));
		loop = 0;
		return 1;
	}
	m_fValue[m_nTop++] = value;
	return m_fValue[m_nTop];
}

// 현재 버퍼에 저장되어 있는 가장 마지막 값을 읽어들인다.
double CFunction::PopValue(void)
{
	if (m_nTop < 1)
	{
		AfxMessageBox(_T("수식이 바르지 않습니다!     "));
		loop = 0;
		return 1;
	}
	return m_fValue[--m_nTop];
}

/*
// 변수값을 치환
void CFunction::PushVar(char ch, double value)
{
	if(!isalpha(ch))
	{
//aswk		ads_printf("  Error : It is not a variable...!\n");
		exit(1);
	}
	int var = toupper(ch) - 'A';
//	Variable[var] = value;
	return;
}
*/


/*
// 메모리에서 변수값을 일어들임
double CFunction::PopVar(char ch)
{
	if(!isalpha(ch))
	{
//aswk		ads_printf("  Error : This is not a variable...!\n");
		exit(1);
	}
	return Variable[toupper(ch) - 'A'];
}
*/

/*
// string을 받아들이고 만약 함수라면 키코드를 반환한다.
int CFunction::IsFunction(const char* str)
{
	for (int k = 0; *Table[k]; k++)
		if (!_stricmp(Table[k], str))
			return -100 - k;
	return 0;
}

*/
// 주어진 문자가 연산자인지 아닌지 판별한다.
int CFunction::IsOperator(int ch)
{
	if (_tcschr(_T("+-*xX/"), ch))	// 곱셈확장.
		return ch;
	else
		return 0;
}

// 연산자의 우선순위를 반환한다. 반환되는 숫자가 클수록 순위가 낮다.
int CFunction::GetOrder(int ch)
{
//	if (ch == '=')
//		return 0;
	if (ch == _T('('))
		return 1;
//	else if (ch == ',')
//		return 2;
//	else if (ch >= -95 && ch <= -90) // 비교연산자 
//		return 3;
	else if (ch == _T('+') || ch == _T('-')) // 이항연산자
		return 4;
	else if (ch == _T('*') || ch == _T('x') || ch == _T('X') ||ch == _T('/'))
		return 5;
//	else if (ch == '~') // 부호연산자
//		return 6;
//	else if (ch == '^' || ch == '!') // 단항연산자
//		return 7;
	else
		return 8;
}
