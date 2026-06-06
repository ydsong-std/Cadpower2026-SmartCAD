//////////////////////////////////////////////
// Calculation.c

#include "stdafx.H"
#include "calc.h"
#include <malloc.h>
#include <stdlib.h>
#include <math.h>

/////////////////////////////////////////////////////////////////////
CCalc::CCalc()
{
	m_pEval = NULL;
    m_pOpArr = NULL;
    m_pStack1 = NULL;
    m_pStack2 = NULL;
}
//////////////////////////////////////////////////////////////////////
CCalc::~CCalc()
{
	if (m_pEval)	free(m_pEval);
    if (m_pOpArr)	free(m_pOpArr);
    if (m_pStack1)	free(m_pStack1);
    if (m_pStack2)	free(m_pStack2);

}
//////////////////////////////////////////////////////////////////////
double CCalc::Calculate(CString string)
{

	if (string.IsEmpty()) return(0);

    m_nMaxCalcStr = string.GetLength() + 2;

    m_pEval = (TCHAR *)calloc(m_nMaxCalcStr, sizeof(TCHAR));
    if (m_pEval == NULL) return(0);

    m_pOpArr = (tOPARRAY *)calloc(m_nMaxCalcStr, sizeof(tOPARRAY));
    if (m_pOpArr == NULL) return(0);

    m_pStack1 = (TCHAR *)calloc(m_nMaxCalcStr, sizeof(TCHAR));
    if (m_pStack1 == NULL) return(0);

    m_pStack2 = (double *)calloc(m_nMaxCalcStr, sizeof(double));
    if (m_pStack2 == NULL) return(0);

//-- by iknow... 2006.5.11 --//
	memset(m_pEval, _T('\0'), m_nMaxCalcStr * sizeof(TCHAR));
	memset(m_pStack1, _T('\0'), m_nMaxCalcStr * sizeof(TCHAR));
    //memset(m_pEval, _T('\0'), m_nMaxCalcStr);
    //memset(m_pStack1, _T('\0'), m_nMaxCalcStr);
//    
	for(int i = 0; i < m_nMaxCalcStr; i++) m_pStack2[i] = 0;
    _tcscpy(m_pEval, string);

    if(m_pEval[_tcslen(m_pEval) - 1] != _T('$')) _tcscat(m_pEval, _T("$"));

    if(_tcscmp(m_pEval, _T("$"))) {
		postfix();
        if (!m_bError) evaluate();
        else return(0);
	}

    double value = m_pStack2[m_nStackP2];
    return(value);

}
//////////////////////////////////////////////////////////////////////
void CCalc::calc_error_msg(const int code)
{
    switch(code) 
	{
	case 1: 
		AfxMessageBox(_T("\nInvalid character in expression."));
		break;
	case 2: 
		AfxMessageBox(_T("\nPostfix stack full - too complex expression."));
		break;
	case 3: 
		AfxMessageBox(_T("\nPostfix stack empty - unmatched '(' or ')'."));
        break;
	case 4:
		AfxMessageBox(_T("\nEvaluate stack full - too complex expression."));
		break;
	case 5:
		AfxMessageBox(_T("\nEvaluate stack empty - missing operand."));
		break;
	case 6: 
		AfxMessageBox(_T("\nNegative value in power."));
		break;
	case 7:
		AfxMessageBox(_T("\nDivide by zero."));
		break;
	case 8:
		AfxMessageBox(_T("\nMissing operator."));
		break;
    }
    m_bError = TRUE;
}
//////////////////////////////////////////////////////////////////////
void CCalc::push1(const TCHAR arg)
{
    if(m_nStackP1 > m_nMaxCalcStr - 2) calc_error_msg(2);
    m_nStackP1 = m_nStackP1 + 1;
    m_pStack1[m_nStackP1] = arg;
}
//////////////////////////////////////////////////////////////////////
TCHAR CCalc::pop1()
{
    TCHAR return_pop1;

    if(m_nStackP1 < 0) calc_error_msg(3);
    
	return_pop1 = m_pStack1[m_nStackP1];
    m_nStackP1 = m_nStackP1 - 1;

    return return_pop1;
}
//////////////////////////////////////////////////////////////////////
void CCalc::get_next_token(int& i, TCHAR& x, double& n)
{
    int j, k;
    TCHAR *t = new TCHAR[m_nMaxCalcStr];

    for(j=0; j < m_nMaxCalcStr; j++) t[j] = _T(' ');

    while ((m_pEval[i]==_T(' ')) || (m_pEval[i]==_T('\t'))) i = i+1;

    j = i;
    switch(m_pEval[j]) 
	{
	case _T('0'):
	case _T('1'):
    case _T('2'):
    case _T('3'):
    case _T('4'):
    case _T('5'):
    case _T('6'):
    case _T('7'):
    case _T('8'):
    case _T('9'):
		if ((m_LastToken == _T('#')) || (m_LastToken == _T(')'))) calc_error_msg(8);
        while ((m_pEval[j]>=_T('0')) && (m_pEval[j]<=_T('9'))) j = j + 1;
		if (m_pEval[j] == _T('.')) j = j + 1;
		while ((m_pEval[j] >= _T('0')) && (m_pEval[j] <= _T('9'))) j = j + 1;
		for (k = 0; k <= j-i-1; k++) t[k] = m_pEval[i+k];
		n = _tstof(t);
		i = j;
		x = _T('#');
		break;
	case _T('X'):
	case _T('x'):
	case _T('*'):
	case _T('/'):
	case _T('^'):
	case _T('('):
	case _T(')'):
	case _T('$'):
		x = m_pEval[i];
		i = i + 1;
		break; //Operators
	case _T('-'):
		if ((m_LastToken == _T('#')) || (m_LastToken == _T(')'))) 
			 x = _T('-'); //binary minus
        else x = _T('_'); //unary minus
        i = i + 1;
        break;
    case _T('+'):
		if ((m_LastToken == _T('#')) || (m_LastToken == _T(')'))) 
			 x = _T('+'); //binary plus
		else x = _T('@'); //unary plus
		i = i + 1;
		break;
	default:
		calc_error_msg(1);
    }

    m_LastToken = x;
	delete []t;

}
//////////////////////////////////////////////////////////////////////
int CCalc::inStackPrio(const TCHAR arg)
{
    int rtval;

    switch (arg) 
	{
	case _T('@'):
	case _T('_'):
	case _T('^'):
		rtval = 5;
		break;
	case _T('X'):
	case _T('x'):
	case _T('*'):
	case _T('/'):
		rtval = 4;
		break;
	case _T('+'):
	case _T('-'):
		rtval = 2;
		break;
	case _T('('):
		rtval = 0;
		break;
	case _T('$'):
		rtval = -1;
	}
	return(rtval);
}
//////////////////////////////////////////////////////////////////////
int CCalc::inComingPrio(const TCHAR arg)
{
	int ret;

    switch (arg) 
	{
	case _T('@'):
	case _T('_'):
	case _T('^'):
		ret = 6;
		break;
	case _T('X'):
	case _T('x'):
	case _T('*'):
	case _T('/'):
		ret = 3;
		break;
	case _T('+'):
	case _T('-'):
		ret = 1;
		break;
	case _T('('):
		ret = 6;
		break;
	}
	return(ret);
}
//////////////////////////////////////////////////////////////////////
void CCalc::put_number(const double arg)
{
	m_pOpArr[m_nOpPointer].op = _T('#');
    m_pOpArr[m_nOpPointer].num = arg;
    m_nOpPointer = m_nOpPointer + 1;
}
//////////////////////////////////////////////////////////////////////
void CCalc::put_operator (const TCHAR arg)
{
    m_pOpArr[m_nOpPointer].op = arg;
    m_nOpPointer = m_nOpPointer + 1;
}
//////////////////////////////////////////////////////////////////////
void CCalc::postfix()
{
    int i;
    TCHAR x, y, ch;
    double num_convert;

    m_pStack1[0] = _T('$');
    m_nStackP1 = 0;
    m_nOpPointer = 0;
    i = 0;
    m_bError = FALSE;
    m_LastToken = _T(' ');
    get_next_token(i, x, num_convert);

    while (x != _T('$')) 
	{
        if(m_bError) return;
        switch(x) 
		{
		case _T('#'):
            put_number(num_convert);
            break;
        case _T(')'):
            while ((!m_bError) && (m_pStack1[m_nStackP1] != _T('('))) 
			{
                ch = pop1();
                put_operator(ch);
            }
            if(!m_bError) y = pop1();
            break;
        case _T('+'):
        case _T('-'):
		case _T('X'):
		case _T('x'):
        case _T('*'):
        case _T('/'):
        case _T('^'):
        case _T('@'):
        case _T('_'):
        case _T('('):
            if (inStackPrio(m_pStack1[m_nStackP1]) <= inComingPrio(x)) 
			{
                push1(x);
            }
            else 
			{
                while(inStackPrio(m_pStack1[m_nStackP1]) >= inComingPrio(x)) 
				{
                    ch = pop1();
                    put_operator(ch);
                }
                push1(x);
            }
            break;
        }
        get_next_token(i, x, num_convert);
    }

    while (m_nStackP1 > 0) 
	{
        y = pop1();
        if (y == _T('(')) calc_error_msg(3);
        else put_operator(y);
	}

	put_operator(_T('$'));
    m_nOpPointer = m_nOpPointer - 1;

}
//////////////////////////////////////////////////////////////////////
void CCalc::push2(const double arg)
{
    if(m_nStackP2 > m_nMaxCalcStr - 2) calc_error_msg(4);
    m_nStackP2 = m_nStackP2 + 1;
    m_pStack2[m_nStackP2] = arg;
}
//////////////////////////////////////////////////////////////////////
double CCalc::pop2()
{
    double return_pop2;

    if(m_nStackP2 < 0) calc_error_msg(5);
    return_pop2 = m_pStack2[m_nStackP2];
    m_nStackP2 = m_nStackP2 - 1;
    return return_pop2;
}
//////////////////////////////////////////////////////////////////////
void CCalc::evaluate()
{
    int i;
    double t1, t2;

    m_nStackP2 = 0;
    i = -1;
    while (i < m_nOpPointer) 
	{
        i = i + 1;
		switch (m_pOpArr[i].op) 
		{
		case _T('#'):
			push2(m_pOpArr[i].num);
			break;
		case _T('+'):
			t1 = pop2();
			t2 = pop2();
			if (m_bError) return;
			push2(t1+t2);
			break;
		case _T('X'):
		case _T('x'):
		case _T('*'):
			t1 = pop2();
			t2 = pop2();
			if (m_bError) return;
			push2(t1*t2);
			break;
		case _T('-'):
			t1 = pop2();
			t2 = pop2();
			if (m_bError) return;
			push2(t2-t1);
			break;
		case _T('/'):
			t1 = pop2();
			t2 = pop2();
			if (t1 == 0.0) calc_error_msg(7);
			if (m_bError) return;
			push2(t2/t1);
			break;
		case _T('^'):
			t1 = pop2();
			t2 = pop2();
			if (m_bError) return;
			push2(pow(t2,t1));
			break;
		case _T('_'):
			t1 = pop2();
			if (m_bError) return;
			push2(-t1); //unary minus
			break;
        }
    }
}
//////////////////////////////////////////////////////////////////////


