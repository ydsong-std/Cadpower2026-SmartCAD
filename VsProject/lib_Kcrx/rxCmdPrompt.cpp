//----------------------------------------------------------------
//
//  rxCmdPrompt.cpp
// 
//  Author		: Lim seok woo
//  Description : rxLib command prompt module
//
//----------------------------------------------------------------

//-- by iknow... 2006.5.8 --//
#include "stdafx.h"		
#include "ol_errno.h"
//#include "rxLib.h"

//================================================================
// Class : rxCmdPrompt
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPrompt::rxCmdPrompt
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::rxCmdPrompt(LPCTSTR message, LPCTSTR keyWordList)
:	m_msg(message), m_keyWordList(keyWordList)
{
	ASSERT(message != NULL);
}

//----------------------------------------------------------------
// Function : rxCmdPrompt::~rxCmdPrompt
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::~rxCmdPrompt()
{
}

//----------------------------------------------------------------
// Function : rxCmdPrompt::setKeyWords
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxCmdPrompt::setKeyWords(LPCTSTR keyWordList)
{
	ASSERT(keyWordList != NULL);
	m_keyWordList = keyWordList;
}

//----------------------------------------------------------------
// Function : rxCmdPrompt::setMessage
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxCmdPrompt::setMessage(LPCTSTR msg)
{
	ASSERT(msg != NULL);
	m_msg = msg;
}

//----------------------------------------------------------------
// Function : rxCmdPrompt::keyWordPicked
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
LPCTSTR
rxCmdPrompt::keyWordPicked()
{
	ASSERT(m_keyWordPicked.IsEmpty() == FALSE);
	return(m_keyWordPicked);
}

//----------------------------------------------------------------
// Function : rxCmdPrompt::isKeyWordPicked
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxCmdPrompt::isKeyWordPicked(LPCTSTR keyWordMatch)
{
	ASSERT(m_keyWordPicked.IsEmpty() == FALSE);
	ASSERT(keyWordMatch != NULL);

	if (m_keyWordPicked == keyWordMatch)
		return(TRUE);
	else
		return(FALSE);
}


//================================================================
// Class : rxCmdPromptKeyWord
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPromptKeyWord::rxCmdPromptKeyWord
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptKeyWord::rxCmdPromptKeyWord(LPCTSTR msg, LPCTSTR keyWordList)
:	rxCmdPrompt(msg, keyWordList)
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptKeyWord::~rxCmdPromptKeyWord
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptKeyWord::~rxCmdPromptKeyWord()
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptKeyWord::getKeyWord
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxCmdPromptKeyWord::getKeyWord()
{
	CString prompt;

	prompt.Format(_T("\n%s: "), m_msg);

	ads_initget(RSG_NONULL, m_keyWordList);
#ifdef _ACR23
			const size_t kBufSize = 512;			
			short result=ads_getkword(prompt, m_keyWordPicked.GetBuffer(kBufSize), kBufSize);			            
#else
			short result=ads_getkword(prompt, m_keyWordPicked.GetBuffer(512));			
#endif
			m_keyWordPicked.ReleaseBuffer();



	if (result == RTNORM)
		return(rxCmdPrompt::kOk);
	else
		return(rxCmdPrompt::kCancel);
}


//================================================================
// Class : rxCmdPromptKeyWordDef
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPromptKeyWordDef::rxCmdPromptKeyWordDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptKeyWordDef::rxCmdPromptKeyWordDef(LPCTSTR msg, LPCTSTR keyWordList, LPCTSTR def)
:	rxCmdPromptKeyWord(msg, keyWordList), 
	m_default(def)
{
	ASSERT(def != NULL);
}

//----------------------------------------------------------------
// Function : rxCmdPromptKeyWordDef::~rxCmdPromptKeyWordDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptKeyWordDef::~rxCmdPromptKeyWordDef()
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptKeyWordDef::getkeyWord
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxCmdPromptKeyWordDef::getKeyWord()
{
	CString prompt;

	prompt.Format(_T("\n%s<%s>: "), m_msg, m_default);

	ads_initget(0, m_keyWordList);
#ifdef _ACR23
			const size_t kBufSize = 512;			
			short result=ads_getkword(prompt, m_keyWordPicked.GetBuffer(kBufSize), kBufSize);			            
#else
			short result=ads_getkword(prompt, m_keyWordPicked.GetBuffer(512));			
#endif
			m_keyWordPicked.ReleaseBuffer();

	if (result == RTNORM) {
		return(rxCmdPrompt::kOk);
	}
	else if (result == RTNONE) {
		if (keyWordMatch() == TRUE)
			return(rxCmdPrompt::kOk);
		else
			return(rxCmdPrompt::kCancel);
	}
	else
		return(rxCmdPrompt::kCancel);
}

//----------------------------------------------------------------
// Function : rxCmdPromptKeyWordDef::keyWordMatch
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxCmdPromptKeyWordDef::keyWordMatch()
{
	CString kword;
	int defLen = m_default.GetLength();
	int kwordLen = m_keyWordList.GetLength();
	int i = 0;
	while (1) {
		kword.Empty();
		while ((i < kwordLen) && (m_keyWordList[i] != _T(' ')))
			kword += m_keyWordList[i++];

		if (!_tcsncmp(kword, m_default, defLen)) {
			m_keyWordPicked = kword;
			return(TRUE);
		}
		if (i >= kwordLen) {
			ASSERT(0);
			return(FALSE);
		}
		else {
			while (m_keyWordList[i] == _T(' '))
				i++;
		}
	}
}


//================================================================
// Class : rxCmdPromptInt
//----------------------------------------------------------------
// 
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPromptInt::rxCmdPromptInt
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptInt::rxCmdPromptInt(LPCTSTR msg, LPCTSTR keyWordList, IntType type)
:	rxCmdPrompt(msg, keyWordList), 
	m_intType(type)
{
	m_value = 0;
	m_minVal = 0;
	m_maxVal = 0;
}

//----------------------------------------------------------------
// Function : rxCmdPromptInt::~rxCmdPromptInt
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptInt::~rxCmdPromptInt()
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptInt::getInt
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxCmdPromptInt::getInt()
{
	CString prompt;
	int initFlag;

	prompt.Format(_T("\n%s: "), m_msg);

	if (m_intType == kNoZero)
		initFlag = RSG_NONULL+RSG_NOZERO;
	else if (m_intType == kNoNeg)
		initFlag = RSG_NONULL+RSG_NONEG;
	else if (m_intType == kNoNegNoZero)
		initFlag = RSG_NONULL+RSG_NOZERO+RSG_NONEG;
	else if (m_intType == kOther)
		initFlag = RSG_OTHER;
	else
		initFlag = RSG_NONULL;

	while (1) {
		ads_initget(initFlag, m_keyWordList);
		short result = ads_getint(prompt, &m_value);

		if (result == RTNORM) {
			if (inRange())
				return(rxCmdPrompt::kOk);
		}
		else if (result == RTKWORD){
#ifdef _ACR23
			const size_t kBufSize = 512;			
			acedGetInput(m_keyWordPicked.GetBuffer(kBufSize), kBufSize);			            
#else
			ads_getinput(m_keyWordPicked.GetBuffer(512));			
#endif
			m_keyWordPicked.ReleaseBuffer();
			return(rxCmdPrompt::kKeyWord);
		}
		else
			return(rxCmdPrompt::kCancel);
	}
}

//----------------------------------------------------------------
// Function : rxCmdPromptInt::setRange
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxCmdPromptInt::setRange(int minVal, int maxVal)
{
	ASSERT(maxVal >= minVal);

	m_minVal = minVal;
	m_maxVal = maxVal;
}

//----------------------------------------------------------------
// Function : rxCmdPromptInt::inRange
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxCmdPromptInt::inRange()
{
	if (m_intType == rxCmdPromptInt::kRange){
		ASSERT(m_minVal != m_maxVal);
		if ((m_value >= m_minVal) && (m_value <= m_maxVal))
			return(TRUE);
		else {
			ads_printf(_T("\nValue must be in range %d to %d."), m_minVal, m_maxVal);
			return(FALSE);
		}
	}
	else
		return(TRUE);
}


//================================================================
// Class : rxCmdPromptIntDef
//----------------------------------------------------------------
// 
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPromptIntDef::rxCmdPromptIntDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptIntDef::rxCmdPromptIntDef(LPCTSTR msg, LPCTSTR keyWordList, IntType type, int def)
:	rxCmdPromptInt(msg, keyWordList, type), 
	m_default(def)
{
	m_value = 0;
	m_minVal = 0;
	m_maxVal = 0;
}

//----------------------------------------------------------------
// Function : rxCmdPromptIntDef::~rxCmdPromptIntDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptIntDef::~rxCmdPromptIntDef()
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptIntDef::getInt
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxCmdPromptIntDef::getInt()
{
	CString prompt;
	int initFlag;

	prompt.Format(_T("\n%s<%d>: "), m_msg, m_default);

	if (m_intType == kNoZero)
		initFlag = RSG_NOZERO;
	else if (m_intType == kNoNeg)
		initFlag = RSG_NONEG;
	else if (m_intType == kNoNegNoZero)
		initFlag = RSG_NOZERO+RSG_NONEG;
	else if (m_intType == kOther)
		initFlag = RSG_OTHER;
	else
		initFlag = 0;

	while (1) {
		ads_initget(initFlag, m_keyWordList);
		short result = ads_getint(prompt, &m_value);

		if (result == RTNORM) {
			if (inRange())
				return(rxCmdPrompt::kOk);
		}
		else if (result == RTKWORD) {
#ifdef _ACR23
			const size_t kBufSize = 512;			
			acedGetInput(m_keyWordPicked.GetBuffer(kBufSize), kBufSize);			            
#else
			ads_getinput(m_keyWordPicked.GetBuffer(512));			
#endif
			m_keyWordPicked.ReleaseBuffer();
			return(rxCmdPrompt::kKeyWord);
		}
		else if (result == RTNONE) {
			if (m_intType == rxCmdPromptInt::kRange) {
				ASSERT(m_minVal != m_maxVal);	
				ASSERT((m_default >= m_minVal) && (m_default <= m_maxVal));
			}
			m_value = m_default;
			return(rxCmdPrompt::kOk);
		}
		else
			return(rxCmdPrompt::kCancel);
	}
}


//================================================================
// Class : rxCmdPromptDouble
//----------------------------------------------------------------
//
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPromptDouble::init
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxCmdPromptDouble::init()
{
	m_value = 0.0;
	m_minVal = 0.0;
	m_maxVal = 0.0;
	m_unit = rxDefs::kCurrentLU;
	m_precision = rxDefs::kCurrentPrecLU;
}

//----------------------------------------------------------------
// Function : rxCmdPromptDouble::rxCmdPromptDouble
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptDouble::rxCmdPromptDouble(LPCTSTR msg, LPCTSTR keyWordList, DoubleType type)
:	rxCmdPrompt(msg, keyWordList), 
	m_doubleType(type)
{
	init();
}

//----------------------------------------------------------------
// Function : rxCmdPromptDouble::~rxCmdPromptDouble
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptDouble::~rxCmdPromptDouble()
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptDouble::getDouble
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxCmdPromptDouble::getDouble()
{
	CString prompt;
	int initFlag;

	prompt.Format(_T("\n%s: "), m_msg);

	if (m_doubleType == kNoZero)
		initFlag = RSG_NONULL+RSG_NOZERO;
	else if (m_doubleType == kNoNeg)
		initFlag = RSG_NONULL+RSG_NONEG;
	else if (m_doubleType == kNoNegNoZero)
		initFlag = RSG_NONULL+RSG_NOZERO+RSG_NONEG;
	else
		initFlag = RSG_NONULL;

	short result;
	while (1) {
		ads_initget(initFlag, m_keyWordList);
		result = ads_getreal(prompt, &m_value);

		if (result == RTNORM) {
			if(inRange())
				return(rxCmdPrompt::kOk);
		}
		else if (result == RTKWORD) {
#ifdef _ACR23
			const size_t kBufSize = 512;			
			acedGetInput(m_keyWordPicked.GetBuffer(kBufSize), kBufSize);			            
#else
			ads_getinput(m_keyWordPicked.GetBuffer(512));			
#endif
			m_keyWordPicked.ReleaseBuffer();
		
			return(rxCmdPrompt::kKeyWord);
		}
		else
			return(rxCmdPrompt::kCancel);
	}
}

//----------------------------------------------------------------
// Function : rxCmdPromptDouble::setRange
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxCmdPromptDouble::setRange(double minVal, double maxVal)
{
	ASSERT(maxVal >= minVal);

	m_minVal = minVal;
	m_maxVal = maxVal;
}

//----------------------------------------------------------------
// Function : rxCmdPromptDouble::inRange
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxCmdPromptDouble::inRange()
{
	if (m_doubleType == rxCmdPromptDouble::kRange) {
		ASSERT(m_minVal != m_maxVal);
		if ((m_value >= m_minVal)&&(m_value <= m_maxVal))
			return(TRUE);
		else {
			TCHAR str1[512], str2[512];
			ads_rtos(m_minVal, m_unit, m_precision, str1);
			ads_rtos(m_maxVal, m_unit, m_precision, str2);
			ads_printf(_T("\nValue must be in range %s to %s."), str1, str2);
			return(FALSE);
		}
	}
	else
		return(TRUE);
}


//================================================================
// Class : rxCmdPromptDoubleDef
//----------------------------------------------------------------
// 
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPromptDoubleDef::rxCmdPromptDoubleDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptDoubleDef::rxCmdPromptDoubleDef(LPCTSTR msg, LPCTSTR keyWordList, DoubleType type, double def)
:	rxCmdPromptDouble(msg, keyWordList, type)
{
	m_default = def;
}

//----------------------------------------------------------------
// Function : rxCmdPromptDoubleDef::~rxCmdPromptDoubleDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptDoubleDef::~rxCmdPromptDoubleDef()
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptDoubleDef::getDouble
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxCmdPromptDoubleDef::getDouble()
{
	CString prompt;
	TCHAR defStr[512];
	int initFlag;

	ads_rtos(m_default, m_unit, m_precision, defStr);
	prompt.Format(_T("\n%s<%s>: "), m_msg, defStr);

	if (m_doubleType == kNoZero)
		initFlag = RSG_NOZERO;
	else if (m_doubleType == kNoNeg)
		initFlag = RSG_NONEG;
	else if (m_doubleType == kNoNegNoZero)
		initFlag = RSG_NOZERO+RSG_NONEG;
	else
		initFlag = 0;

	short result;
	while (1) {
		ads_initget(initFlag, m_keyWordList);
   		result = ads_getreal(prompt, &m_value);

		if (result == RTNORM){
			if (inRange())
				return(rxCmdPrompt::kOk);
		}
		else if (result == RTKWORD) {
#ifdef _ACR23
			const size_t kBufSize = 512;			
			acedGetInput(m_keyWordPicked.GetBuffer(kBufSize), kBufSize);			            
#else
			ads_getinput(m_keyWordPicked.GetBuffer(512));			
#endif
			m_keyWordPicked.ReleaseBuffer();
			return(rxCmdPrompt::kKeyWord);
		}
		else if (result == RTNONE) {
			if (m_doubleType == rxCmdPromptDouble::kRange) {
				ASSERT(m_minVal != m_maxVal);	
				ASSERT((m_default >= m_minVal) && (m_default <= m_maxVal));
			}
			m_value = m_default;
			return(rxCmdPrompt::kOk);
		}
		else
			return(rxCmdPrompt::kCancel);
	}
}


//================================================================
// Class : rxCmdPromptPoint
//----------------------------------------------------------------
// 
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPromptPoint::init
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxCmdPromptPoint::init()
{
	m_value = AcGePoint3d::kOrigin;
	m_useDashedLine = FALSE;
	m_noLimCheck = FALSE;
	m_allowNone = FALSE;
	m_flag = 0;
}

//----------------------------------------------------------------
// Function : rxCmdPromptPoint::rxCmdPromptPoint
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptPoint::rxCmdPromptPoint(LPCTSTR msg, LPCTSTR keyWordList)
:	rxCmdPrompt(msg, keyWordList), 
	m_basePt(AcGePoint3d::kOrigin), 
	m_useBasePt(FALSE),
	m_flag(0)
{
	init();
}

//----------------------------------------------------------------
// Function : rxCmdPromptPoint::rxCmdPromptPoint
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptPoint::rxCmdPromptPoint(LPCTSTR msg, LPCTSTR keyWordList, 
									   const AcGePoint3d& basePt, int flag)
:	rxCmdPrompt(msg, keyWordList), 
	m_basePt(basePt), 
	m_useBasePt(TRUE),
	m_flag(flag)
{
	init();
}

//----------------------------------------------------------------
// Function : rxCmdPromptPoint::~rxCmdPromptPoint
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptPoint::~rxCmdPromptPoint()
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptPoint::getPoint
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxCmdPromptPoint::getPoint()
{
	CString prompt;
	short result;
	ads_point adsPt;
	int initFlag = 0;

	if (m_allowNone == FALSE)
		initFlag += RSG_NONULL;
	if (m_noLimCheck == TRUE)
		initFlag += RSG_NOLIM;
	if (m_useDashedLine == TRUE)
		initFlag += RSG_DASH;

	initFlag += m_flag;

	prompt.Format(_T("\n%s: "), m_msg);

	ads_initget(initFlag, m_keyWordList);
	if (m_useBasePt)
		result = ads_getpoint(asDblArray(m_basePt), prompt, adsPt);
	else
		result = ads_getpoint(NULL, prompt, adsPt);

	if (result == RTNORM){
		m_value = asPnt3d(adsPt);
		return(rxCmdPrompt::kOk);
	}
	else if (result == RTNONE){
		ASSERT(m_allowNone == TRUE);
		return(rxCmdPrompt::kNone);
	}
	else if (result == RTKWORD){
#ifdef _ACR23
			const size_t kBufSize = 512;			
			acedGetInput(m_keyWordPicked.GetBuffer(kBufSize), kBufSize);			            
#else
			ads_getinput(m_keyWordPicked.GetBuffer(512));			
#endif
			m_keyWordPicked.ReleaseBuffer();
			return(rxCmdPrompt::kKeyWord);
	}
	else
		return(rxCmdPrompt::kCancel);
}


//================================================================
// Class : rxCmdPromptCorner
//----------------------------------------------------------------
// 
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPromptCorner::rxCmdPromptCorner
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptCorner::rxCmdPromptCorner(LPCTSTR msg, LPCTSTR keyWordList, const AcGePoint3d& basePt)
:	rxCmdPrompt(msg, keyWordList), 
	m_basePt(basePt), 
	m_value(AcGePoint3d::kOrigin)
{
	m_useDashedLine = FALSE;
	m_noLimCheck = FALSE;
}

//----------------------------------------------------------------
// Function : rxCmdPromptCorner::~rxCmdPromptCorner
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptCorner::~rxCmdPromptCorner()
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptCorner::getCorner
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxCmdPromptCorner::getCorner()
{
	CString prompt;
	short result;
	ads_point adsPt;
	int initFlag = RSG_NONULL;

	if (m_noLimCheck == TRUE)
		initFlag += RSG_NOLIM;
	if (m_useDashedLine == TRUE)
		initFlag += RSG_DASH;

	prompt.Format(_T("\n%s: "), m_msg);

	ads_initget(initFlag, m_keyWordList);
	result = ads_getcorner(asDblArray(m_basePt), prompt, adsPt);

	if (result == RTNORM) {
		m_value = asPnt3d(adsPt);
		return(rxCmdPrompt::kOk);
	}
	else if (result == RTKWORD) {
#ifdef _ACR23
			const size_t kBufSize = 512;			
			acedGetInput(m_keyWordPicked.GetBuffer(kBufSize), kBufSize);			            
#else
			ads_getinput(m_keyWordPicked.GetBuffer(512));			
#endif
			m_keyWordPicked.ReleaseBuffer();
			return(rxCmdPrompt::kKeyWord);
	}
	else
		return(rxCmdPrompt::kCancel);
}


//================================================================
// Class : rxCmdPromptDist
//----------------------------------------------------------------
// 
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPromptDist::init
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxCmdPromptDist::init()
{
	m_value = 0.0;
	m_minVal = 0.0;
	m_maxVal = 0.0;
	m_useDashedLine = FALSE;
	m_2dOnly = FALSE;
	m_unit = rxDefs::kCurrentLU;
	m_precision = rxDefs::kCurrentPrecLU;
}

//----------------------------------------------------------------
// Function : rxCmdPromptDist::rxCmdPromptDist
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptDist::rxCmdPromptDist(LPCTSTR msg, LPCTSTR keyWordList, DistType type)
:	rxCmdPrompt(msg, keyWordList), 
	m_distType(type), 
	m_basePt(AcGePoint3d::kOrigin), 
	m_useBasePt(FALSE)
{
	init();
}

//----------------------------------------------------------------
// Function : rxCmdPromptDist::rxCmdPromptDist
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptDist::rxCmdPromptDist(LPCTSTR msg, LPCTSTR keyWordList, DistType type, const AcGePoint3d& basePt)
:	rxCmdPrompt(msg, keyWordList),
	m_distType(type),
	m_basePt(basePt),
	m_useBasePt(TRUE)
{
	init();
}

//----------------------------------------------------------------
// Function : rxCmdPromptDist::~rxCmdPromptDist
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptDist::~rxCmdPromptDist()
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptDist::getDist
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxCmdPromptDist::getDist()
{
	CString prompt;
	int initFlag;

	prompt.Format(_T("\n%s: "), m_msg);

	if (m_distType == kNoZero)
		initFlag = RSG_NONULL+RSG_NOZERO;
	else if (m_distType == kNoNeg)
		initFlag = RSG_NONULL+RSG_NONEG;
	else if (m_distType == kNoNegNoZero)
		initFlag = RSG_NONULL+RSG_NOZERO+RSG_NONEG;
	else
		initFlag = RSG_NONULL;

	short result;
	while (1) {
		ads_initget(initFlag, m_keyWordList);
		if (m_useBasePt)
			result = ads_getdist(asDblArray(m_basePt), prompt, &m_value);
		else
			result = ads_getdist(NULL, prompt, &m_value);

		if (result == RTNORM) {
			if(inRange())
				return(rxCmdPrompt::kOk);
		}
		else if (result == RTKWORD) {
#ifdef _ACR23
			const size_t kBufSize = 512;			
			acedGetInput(m_keyWordPicked.GetBuffer(kBufSize), kBufSize);			            
#else
			ads_getinput(m_keyWordPicked.GetBuffer(512));			
#endif
			m_keyWordPicked.ReleaseBuffer();
			return(rxCmdPrompt::kKeyWord);
		}
		else
			return(rxCmdPrompt::kCancel);
	}
}

//----------------------------------------------------------------
// Function : rxCmdPromptDist::setRange
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxCmdPromptDist::setRange(double minVal, double maxVal)
{
	ASSERT(maxVal >= minVal);

	m_minVal = minVal;
	m_maxVal = maxVal;
}

//----------------------------------------------------------------
// Function : rxCmdPromptDist::inRange
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxCmdPromptDist::inRange()
{
	if (m_distType == rxCmdPromptDist::kRange) {
		ASSERT(m_minVal != m_maxVal);	
		if ((m_value >= m_minVal)&&(m_value <= m_maxVal))
			return(TRUE);
		else {
			TCHAR str1[512], str2[512];
			ads_rtos(m_minVal, m_unit, m_precision, str1);
			ads_rtos(m_maxVal, m_unit, m_precision, str2);
			ads_printf(_T("\nValue must be in range %s to %s."), str1, str2);
			return(FALSE);
		}
	}
	else
		return(TRUE);
}


//================================================================
// Class : rxCmdPromptDistDef
//----------------------------------------------------------------
// 
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPromptDistDef::rxCmdPromptDistDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptDistDef::rxCmdPromptDistDef(LPCTSTR msg, LPCTSTR keyWordList, DistType type, double def)
:	rxCmdPromptDist(msg, keyWordList, type)
{
	m_default = def;
}

//----------------------------------------------------------------
// Function : rxCmdPromptDistDef::rxCmdPromptDistDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptDistDef::rxCmdPromptDistDef(LPCTSTR msg, LPCTSTR keyWordList, DistType type,
										   const AcGePoint3d& basePt, double def)
:	rxCmdPromptDist(msg, keyWordList, type, basePt)
{
	m_default = def;
}

//----------------------------------------------------------------
// Function : rxCmdPromptDistDef::~rxCmdPromptDistDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptDistDef::~rxCmdPromptDistDef()
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptDistDef::getDist
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxCmdPromptDistDef::getDist()
{
	CString prompt;
	TCHAR defStr[512];
	int initFlag;

	ads_rtos(m_default, m_unit, m_precision, defStr);
	prompt.Format(_T("\n%s<%s>: "), m_msg, defStr);

	if (m_distType == kNoZero)
		initFlag = RSG_NOZERO;
	else if (m_distType == kNoNeg)
		initFlag = RSG_NONEG;
	else if (m_distType == kNoNegNoZero)
		initFlag = RSG_NOZERO+RSG_NONEG;
	else
		initFlag = 0;

	short result;
	while (1) {
		ads_initget(initFlag, m_keyWordList);
		if (m_useBasePt)
			result = ads_getdist(asDblArray(m_basePt), prompt, &m_value);
		else
			result = ads_getdist(NULL, prompt, &m_value);

		if (result == RTNORM){
			if (inRange())
				return(rxCmdPrompt::kOk);
		}
		else if (result == RTKWORD) {
#ifdef _ACR23
			const size_t kBufSize = 512;			
			acedGetInput(m_keyWordPicked.GetBuffer(kBufSize), kBufSize);			            
#else
			ads_getinput(m_keyWordPicked.GetBuffer(512));			
#endif
			m_keyWordPicked.ReleaseBuffer();

			return(rxCmdPrompt::kKeyWord);
		}
		else if (result == RTNONE) {
			if (m_distType == rxCmdPromptDist::kRange) {
				ASSERT(m_minVal != m_maxVal);
				ASSERT((m_default >= m_minVal) && (m_default <= m_maxVal));
			}
			m_value = m_default;
			return(rxCmdPrompt::kOk);
		}
		else
			return(rxCmdPrompt::kCancel);
	}
}


//================================================================
// Class : rxCmdPromptAngle
//----------------------------------------------------------------
// 
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPromptAngle::init
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxCmdPromptAngle::init()
{
	m_value = 0.0;
	m_minVal = 0.0;
	m_maxVal = 0.0;
	m_useDashedLine = FALSE;
	m_unit = rxDefs::kCurrentAU;
	m_precision = rxDefs::kCurrentPrecAU;
}

//----------------------------------------------------------------
// Function : rxCmdPromptAngle::rxCmdPromptAngle
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptAngle::rxCmdPromptAngle(LPCTSTR msg, LPCTSTR keyWordList, AngleType type)
:	rxCmdPrompt(msg, keyWordList),
	m_angType(type),
	m_basePt(AcGePoint3d::kOrigin),
	m_useBasePt(FALSE)
{
	init();
}

//----------------------------------------------------------------
// Function : rxCmdPromptAngle::rxCmdPromptAngle
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptAngle::rxCmdPromptAngle(LPCTSTR msg, LPCTSTR keyWordList, AngleType type, const AcGePoint3d& basePt)
:	rxCmdPrompt(msg, keyWordList),
	m_angType(type),
	m_basePt(basePt),
	m_useBasePt(TRUE)
{
	init();
}

//----------------------------------------------------------------
// Function : rxCmdPromptAngle::~rxCmdPromptAngle
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptAngle::~rxCmdPromptAngle()
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptAngle::getAngle
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxCmdPromptAngle::getAngle()
{
	CString prompt;
	int initFlag;

	prompt.Format(_T("\n%s: "), m_msg);

	if (m_angType == kNoZero)
		initFlag = RSG_NONULL+RSG_NOZERO;
	else
		initFlag = RSG_NONULL;

	short result;
	while (1) {
		ads_initget(initFlag, m_keyWordList);
		if (m_useBasePt)
			result = ads_getorient(asDblArray(m_basePt), prompt, &m_value);
		else
			result = ads_getorient(NULL, prompt, &m_value);

		if (result == RTNORM) {
			if (inRange())
				return(rxCmdPrompt::kOk);
		}
		else if (result == RTKWORD) {
#ifdef _ACR23
			const size_t kBufSize = 512;			
			acedGetInput(m_keyWordPicked.GetBuffer(kBufSize), kBufSize);			            
#else
			ads_getinput(m_keyWordPicked.GetBuffer(512));			
#endif
			m_keyWordPicked.ReleaseBuffer();
			return(rxCmdPrompt::kKeyWord);
		}
		else
			return(rxCmdPrompt::kCancel);
	}
}

//----------------------------------------------------------------
// Function : rxCmdPromptAngle::setRange
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxCmdPromptAngle::setRange(double minVal, double maxVal)
{
	ASSERT(maxVal >= minVal);

	m_minVal = minVal;
	m_maxVal = maxVal;
}

//----------------------------------------------------------------
// Function : rxCmdPromptAngle::inRange
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxCmdPromptAngle::inRange()
{
	if (m_angType == rxCmdPromptAngle::kRange) {
		ASSERT(m_minVal != m_maxVal);	
		if ((m_value >= m_minVal)&&(m_value <= m_maxVal))
			return(TRUE);
		else {
			TCHAR str1[512], str2[512];
			ads_angtos(m_minVal, m_unit, m_precision, str1);
			ads_angtos(m_maxVal, m_unit, m_precision, str2);
			ads_printf(_T("\nValue must be in range %s to %s."), str1, str2);
			return(FALSE);
		}
	}
	else
		return(TRUE);
}


//================================================================
// Class : rxCmdPromptAngleDef
//----------------------------------------------------------------
// 
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPromptAngleDef::rxCmdPromptAngleDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptAngleDef::rxCmdPromptAngleDef(LPCTSTR msg, LPCTSTR keyWordList, AngleType type, double def)
:	rxCmdPromptAngle(msg, keyWordList, type)
{
	m_default = def;
}

//----------------------------------------------------------------
// Function : rxCmdPromptAngleDef::rxCmdPromptAngleDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptAngleDef::rxCmdPromptAngleDef(LPCTSTR msg, LPCTSTR keyWordList, AngleType type,
											 const AcGePoint3d& basePt, double def)
:	rxCmdPromptAngle(msg, keyWordList, type, basePt)
{
	m_default = def;
}

//----------------------------------------------------------------
// Function : rxCmdPromptAngleDef::~rxCmdPromptAngleDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptAngleDef::~rxCmdPromptAngleDef()
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptAngleDef::getAngle
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxCmdPromptAngleDef::getAngle()
{
	CString prompt;
	TCHAR defStr[512];
	int initFlag;

	ads_angtos(m_default, m_unit, m_precision, defStr);
	prompt.Format(_T("\n%s<%s>: "), m_msg, defStr);

	if (m_angType == kNoZero)
		initFlag = RSG_NOZERO;
	else
		initFlag = 0;

	short result;
	while (1) {
		ads_initget(initFlag, m_keyWordList);
		if (m_useBasePt)
			result = ads_getorient(asDblArray(m_basePt), prompt, &m_value);
		else
			result = ads_getorient(NULL, prompt, &m_value);

		if (result == RTNORM) {
			if (inRange())
				return(rxCmdPrompt::kOk);
		}
		else if (result == RTKWORD) {
#ifdef _ACR23
			const size_t kBufSize = 512;			
			acedGetInput(m_keyWordPicked.GetBuffer(kBufSize), kBufSize);			            
#else
			ads_getinput(m_keyWordPicked.GetBuffer(512));			
#endif
			m_keyWordPicked.ReleaseBuffer();
			return(rxCmdPrompt::kKeyWord);
		}
		else if (result == RTNONE) {
			if (m_angType == rxCmdPromptAngle::kRange) {
				ASSERT(m_minVal != m_maxVal);	
				ASSERT((m_default >= m_minVal) && (m_default <= m_maxVal));
			}
			m_value = m_default;
			return(rxCmdPrompt::kOk);
		}
		else
			return(rxCmdPrompt::kCancel);
	}
}


//================================================================
// Class : rxCmdPromptString
//----------------------------------------------------------------
// 
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPromptString::rxCmdPromptString
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptString::rxCmdPromptString(LPCTSTR msg, BOOL allowSpaces)
:	m_msg(msg)
{
	ASSERT(msg != NULL);

	m_allowSpaces = allowSpaces;
}

//----------------------------------------------------------------
// Function : rxCmdPromptString::~rxCmdPromptString
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptString::~rxCmdPromptString()
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptString::getString
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxCmdPromptString::getString()
{
	CString prompt;
	TCHAR val[512];
	short result;

	prompt.Format(_T("\n%s: "), m_msg);

	if (m_allowSpaces == TRUE)
		result = ads_getstring(1, prompt, val);
	else
		result = ads_getstring(0, prompt, val);

	if (result == RTNORM) {
		m_value = val;
		return(rxCmdPrompt::kOk);
	}
	else
		return(rxCmdPrompt::kCancel);
}


//================================================================
// Class : rxCmdPromptStringDef
//----------------------------------------------------------------
// 
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPromptStringDef::rxCmdPromptStringDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptStringDef::rxCmdPromptStringDef(LPCTSTR msg, LPCTSTR def, BOOL allowSpaces)
:	rxCmdPromptString(msg, allowSpaces),
	m_default(def)
{
	ASSERT(def != NULL);
}

//----------------------------------------------------------------
// Function : rxCmdPromptStringDef::~rxCmdPromptStringDef
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptStringDef::~rxCmdPromptStringDef()
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptStringDef::getString
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxCmdPromptStringDef::getString()
{
	CString prompt;
	TCHAR val[512];
	short result;

	prompt.Format(_T("\n%s<%s>: "), m_msg, m_default);

	if (m_allowSpaces == TRUE)
		result = ads_getstring(1, prompt, val);
	else
		result = ads_getstring(0, prompt, val);

	if (result == RTNORM) {
		if (val[0] == _T('\0'))
			m_value = m_default;
		else
			m_value = val;
		return(rxCmdPrompt::kOk);
	}
	else
		return(rxCmdPrompt::kCancel);
}


//================================================================
// Class : rxCmdPromptEntity
//----------------------------------------------------------------
// 
//
//
//================================================================

//----------------------------------------------------------------
// Function : rxCmdPromptEntity::rxCmdPromptEntity
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptEntity::rxCmdPromptEntity(LPCTSTR msg, LPCTSTR keyWordList, AcRxClass* allowedClass)
:	rxCmdPrompt(msg, keyWordList),
	m_allowNone(FALSE),
	m_objId(AcDbObjectId::kNull)
{
	if (allowedClass != NULL)
		addAllowedClass(allowedClass);
}

//----------------------------------------------------------------
// Function : rxCmdPromptEntity::~rxCmdPromptEntity
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPromptEntity::~rxCmdPromptEntity()
{
}

//----------------------------------------------------------------
// Function : rxCmdPromptEntity::getEntity
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
rxCmdPrompt::Status
rxCmdPromptEntity::getEntity()
{
	CString prompt;
	short result;
	int errNum;
	ads_point adsPt;
	ads_name ent;
	AcDbObjectId tmpId;

	prompt.Format(_T("\n%s: "), m_msg);

	while (1) {
		ads_initget(0, m_keyWordList);
		result = ads_entsel(prompt, ent, adsPt);

		if (result == RTNORM) {
			rxUtils::enameToObjId(ent, tmpId);
			if (correctClass(tmpId)) {
				m_pickPt = asPnt3d(adsPt);
				m_objId = tmpId;
				return(rxCmdPrompt::kOk);
			}
		}
		else if (result == RTERROR) {
			getSysVar(rxAcadVar::adserr, errNum);
			if ((errNum == OL_ENTSELNULL) && m_allowNone)
				return(rxCmdPrompt::kNone);
			else
				ads_printf(_T("\nNothing selected."));
		}
		else if (result == RTKWORD) {
#ifdef _ACR23
			const size_t kBufSize = 512;			
			acedGetInput(m_keyWordPicked.GetBuffer(kBufSize), kBufSize);			            
#else
			ads_getinput(m_keyWordPicked.GetBuffer(512));			
#endif
			m_keyWordPicked.ReleaseBuffer();
			return(rxCmdPrompt::kKeyWord);
		}
		else 
			return(rxCmdPrompt::kCancel);
	}
}

//----------------------------------------------------------------
// Function : rxCmdPromptEntity::addAllowedClass
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
void
rxCmdPromptEntity::addAllowedClass(AcRxClass* allowedClass)
{
	m_allowedClasses.append(static_cast<void*>(allowedClass));
}

//----------------------------------------------------------------
// Function : rxCmdPromptEntity::correctClass
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
BOOL
rxCmdPromptEntity::correctClass(const AcDbObjectId& objId)
{
	if (m_allowedClasses.isEmpty())
		return(TRUE);

	AcRxClass* rxClass;
	int len = m_allowedClasses.length();
	BOOL isOk = FALSE;

	int i;	//-- by iknow... 2006.5.8 --//	for scope change..
	for (i=0; i<len; i++) {
		AcDbEntity* ent = rxUtils::openAcDbEntity(objId, AcDb::kForRead);
		if (ent) {
			rxClass = static_cast<AcRxClass*>(m_allowedClasses[i]);
			if (ent->isKindOf(rxClass))
				isOk = TRUE;
			ent->close();
		}
	}

	if (isOk)
		return(TRUE);

	CString str, types;
	for (i=0; i<len;i++) {
		if (i > 0)
			types += _T(", ");

		rxClass = static_cast<AcRxClass*>(m_allowedClasses[i]);
		types += rxClass->dxfName();
	}
	str.Format(_T("Selected entity must be of type: \n%s"), types);
	rxUtils::alertBox(str);

	return(FALSE);
}

//----------------------------------------------------------------
// Function : rxCmdPromptEntity::open
//----------------------------------------------------------------
// 
//----------------------------------------------------------------
AcDbEntity*
rxCmdPromptEntity::open(AcDb::OpenMode mode)
{
	ASSERT(m_objId != AcDbObjectId::kNull);
	return(rxUtils::openAcDbEntity(m_objId, mode));
}

