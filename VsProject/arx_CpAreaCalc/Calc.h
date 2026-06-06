#ifndef __CALC_H__
#define __CALC_H__

typedef struct
{
  TCHAR   op;
  double num;
} tOPARRAY;

/////////////////////////////////////////////////////////

class CCalc
{

public:
	CCalc();
	~CCalc();
	
	double Calculate(CString string);

private:

	tOPARRAY*	m_pOpArr;
	int			m_nOpPointer;
	TCHAR*		m_pEval;
	int			m_bError;               //Boolean variable
	TCHAR		m_LastToken;
	TCHAR*		m_pStack1;              //stack for operators
	double*		m_pStack2;              //stack for operands
	int			m_nStackP1;
	int			m_nStackP2;             //top of stack pointer
	int			m_nMaxCalcStr;


private:
	
	void   calc_error_msg(const int code);
	void   push1(const TCHAR arg);
	void   get_next_token(int& i, TCHAR& x, double& n);
	void   put_number(const double arg);
	void   put_operator(const TCHAR arg);
	void   postfix();
	void   push2(const double arg);
	void   evaluate();
	TCHAR   pop1();
	double pop2();
	int    inStackPrio(const TCHAR arg);
	int    inComingPrio(const TCHAR arg);


};

#endif  //__CALC_H__
