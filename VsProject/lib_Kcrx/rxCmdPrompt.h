//----------------------------------------------------------------
//
//  rxCmdPrompt.h
// 
//  Author		: Lim seok woo
//  Description : rxLib command prompt module header file
//
//----------------------------------------------------------------

#ifndef __RX_CMDPROMPT_H_INCLUDED__
#define __RX_CMDPROMPT_H_INCLUDED__

#include "rxConst.h"

//================================================================
// Class : rxCmdPrompt
//----------------------------------------------------------------
//
//
//
//================================================================
class rxCmdPrompt {
public:
	enum Status {
		kCancel = 0,
		kNone,
		kKeyWord,
		kOk
	};

	void					setKeyWords(LPCTSTR keyWordList);
	void					setMessage(LPCTSTR message);
	LPCTSTR					keyWordPicked();
	BOOL					isKeyWordPicked(LPCTSTR matchKeyWord);

protected:
	rxCmdPrompt(LPCTSTR message, LPCTSTR keyWordList);
	virtual ~rxCmdPrompt();

	CString					m_msg;
	CString					m_keyWordList;
	CString					m_keyWordPicked;

private:
	//-- by iknow... 2006.5.8 --//
	rxCmdPrompt(const rxCmdPrompt& );
	rxCmdPrompt& operator=(const rxCmdPrompt& );
	//rxCmdPrompt(const& rxCmdPrompt);
	//rxCmdPrompt& operator=(const& rxCmdPrompt);
};


//================================================================
// Class : rxCmdPromptKeyWord
//----------------------------------------------------------------
//
//
//
//================================================================
class rxCmdPromptKeyWord : public rxCmdPrompt {
public:
	rxCmdPromptKeyWord(LPCTSTR msg, LPCTSTR keyWordList);
	virtual ~rxCmdPromptKeyWord();

	virtual	Status			getKeyWord();
	LPCTSTR					value()		
	{ return (rxCmdPrompt::keyWordPicked()); }

private:
	//-- by iknow... 2006.5.8 --//
	rxCmdPromptKeyWord(const rxCmdPromptKeyWord& );
	rxCmdPromptKeyWord& operator=(const rxCmdPromptKeyWord& );
	//rxCmdPromptKeyWord(const& rxCmdPromptKeyWord);
	//rxCmdPromptKeyWord& operator=(const& rxCmdPromptKeyWord);
};


//================================================================
// Class : rxCmdPromptKeyWordDef
//----------------------------------------------------------------
//
//
//
//================================================================
class rxCmdPromptKeyWordDef : public rxCmdPromptKeyWord {
public:
	rxCmdPromptKeyWordDef(LPCTSTR msg, LPCTSTR keyWordList, LPCTSTR def);
	virtual ~rxCmdPromptKeyWordDef();

	virtual	Status			getKeyWord();		

private:
	CString					m_default;

	BOOL					keyWordMatch();
	//-- by iknow... 2006.5.8 --//
	rxCmdPromptKeyWordDef(const rxCmdPromptKeyWordDef& );
	rxCmdPromptKeyWordDef& operator=(const rxCmdPromptKeyWordDef& );
	//rxCmdPromptKeyWordDef(const& rxCmdPromptKeyWordDef);
	//rxCmdPromptKeyWordDef& operator=(const& rxCmdPromptKeyWordDef);
};


//================================================================
// Class : rxCmdPromptInt
//----------------------------------------------------------------
//
//
// 
//================================================================
class rxCmdPromptInt : public rxCmdPrompt {
public:
	enum IntType {
		kAny = 0,
		kNoNeg,
		kNoZero,
		kNoNegNoZero,
		kOther,
		kRange
	};

	rxCmdPromptInt(LPCTSTR msg, LPCTSTR keyWordList, IntType type);
	virtual ~rxCmdPromptInt();

	virtual Status			getInt();
	int						value()		
	{ return(m_value); }

	virtual	void			setRange(int minVal, int maxVal);
	virtual	void			setType(IntType type)		
	{ m_intType = type; }


protected:
	BOOL					inRange();

	IntType					m_intType;
	int						m_value;
	int						m_minVal;
	int						m_maxVal;

private:
	//-- by iknow... 2006.5.8 --//
	rxCmdPromptInt(const rxCmdPromptInt& );
	rxCmdPromptInt& operator=(const rxCmdPromptInt& );
	//rxCmdPromptInt(const& rxCmdPromptInt);
	//rxCmdPromptInt& operator=(const& rxCmdPromptInt);
};


//================================================================
// Class : rxCmdPromptIntDef
//----------------------------------------------------------------
// 
//
//
//================================================================
class rxCmdPromptIntDef : public rxCmdPromptInt {
public:
	rxCmdPromptIntDef(LPCTSTR msg, LPCTSTR keyWordList, IntType type, int def);
	virtual ~rxCmdPromptIntDef();

	virtual Status			getInt();

private:
	int						m_default;

	//-- by iknow... 2006.5.8 --//
	rxCmdPromptIntDef(const rxCmdPromptIntDef& );
	rxCmdPromptIntDef& operator=(const rxCmdPromptIntDef& );
	//rxCmdPromptIntDef(const& rxCmdPromptIntDef);
	//rxCmdPromptIntDef& operator=(const& rxCmdPromptIntDef);
};


//================================================================
// Class : rxCmdPromptDouble
//----------------------------------------------------------------
// 
//
//
//================================================================
class rxCmdPromptDouble : public rxCmdPrompt {
public:
	enum DoubleType {
		kAny	= 0,
		kNoNeg,
		kNoZero,
		kNoNegNoZero,
		kRange
	};

	rxCmdPromptDouble(LPCTSTR msg, LPCTSTR keyWordList, DoubleType type);
	virtual ~rxCmdPromptDouble();

	virtual Status			getDouble();
	double					value()		
	{ return(m_value); }

	void					setDoubleType(DoubleType newType)	
	{ m_doubleType = newType; }
	void					setRange(double minVal, double maxVal);

	void					setUnit(rxDefs::LinearUnit unit)	
	{ m_unit = unit; }
	void					setPrecision(int precision)	
	{ m_precision = precision; }		

protected:
	BOOL					inRange();

	double					m_value;
	double					m_minVal;
	double					m_maxVal;
	DoubleType				m_doubleType;
	rxDefs::LinearUnit		m_unit;
	int						m_precision;

private:
	void					init();

	//-- by iknow... 2006.5.8 --//
	rxCmdPromptDouble(const rxCmdPromptDouble& );
	rxCmdPromptDouble& operator=(const rxCmdPromptDouble& );
	//rxCmdPromptDouble(const& rxCmdPromptDouble);
	//rxCmdPromptDouble& operator=(const& rxCmdPromptDouble);
};


//================================================================
// Class : rxCmdPromptDoubleDef
//----------------------------------------------------------------
// 
//
//
//================================================================
class rxCmdPromptDoubleDef : public rxCmdPromptDouble {
public:
	rxCmdPromptDoubleDef(LPCTSTR msg, LPCTSTR keyWordList, DoubleType type, double def);
	virtual ~rxCmdPromptDoubleDef();

	virtual Status			getDouble();

private:
	double		m_default;

	//-- by iknow... 2006.5.8 --//
	rxCmdPromptDoubleDef(const rxCmdPromptDoubleDef& );
	rxCmdPromptDoubleDef& operator=(const rxCmdPromptDoubleDef& );
	//rxCmdPromptDoubleDef(const& rxCmdPromptDoubleDef);
	//rxCmdPromptDoubleDef& operator=(const& rxCmdPromptDoubleDef);
};


//================================================================
// Class : rxCmdPromptPoint
//----------------------------------------------------------------
// 
//
//
//================================================================
class rxCmdPromptPoint : public rxCmdPrompt {
public:
	rxCmdPromptPoint(LPCTSTR msg, LPCTSTR keyWordList);
	rxCmdPromptPoint(LPCTSTR msg, LPCTSTR keyWordList, 
		const AcGePoint3d& basePt, int flag);
	virtual ~rxCmdPromptPoint();

	virtual Status			getPoint();	
	const AcGePoint3d&		value()	const			
	{ return(m_value); }
	const AcGePoint3d&		basePt() const			
	{ return(m_basePt); }	
	void					setBasePt(const AcGePoint3d& basePt)	
	{ m_basePt = basePt; m_useBasePt = TRUE; }	
	void					setUseBasePt(BOOL useIt)		
	{ m_useBasePt = useIt; }
	void					setUseDashedLine(BOOL useIt)	
	{ m_useDashedLine = useIt; }
	void					setNoLimitsCheck(BOOL noCheck)	
	{ m_noLimCheck = noCheck; }
	void					setAllowNone(BOOL allowIt)		
	{ m_allowNone = allowIt; }
	void					setFlag(int flag)
	{ m_flag = flag; }

protected:
	AcGePoint3d				m_value;
	AcGePoint3d				m_basePt;
	BOOL					m_useBasePt;
	BOOL					m_useDashedLine;
	BOOL					m_noLimCheck;
	BOOL					m_allowNone;
	int						m_flag;

private:
	void					init();

	//-- by iknow... 2006.5.8 --//
	rxCmdPromptPoint(const rxCmdPromptPoint& );
	rxCmdPromptPoint&	operator=(const rxCmdPromptPoint& );
	//rxCmdPromptPoint(const& rxCmdPromptPoint);
	//rxCmdPromptPoint&	operator=(const& rxCmdPromptPoint);
};


//================================================================
// Class : rxCmdPromptCorner
//----------------------------------------------------------------
// 
//
//
//================================================================
class rxCmdPromptCorner : public rxCmdPrompt {
public:
	rxCmdPromptCorner(LPCTSTR msg, LPCTSTR keyWordList, const AcGePoint3d& basePt);
	virtual ~rxCmdPromptCorner();

	virtual Status			getCorner();
	const AcGePoint3d&		value()						
	{ return(m_value); }

	void					setBasePt(const AcGePoint3d& basePt)	
	{ m_basePt = basePt; }
	void					setUseDashedLine(BOOL useIt)
	{ m_useDashedLine = useIt; }
	void					setNoLimitsCheck(BOOL noCheck)			
	{ m_noLimCheck = noCheck; }


protected:
	AcGePoint3d				m_value;
	AcGePoint3d				m_basePt;
	BOOL					m_useDashedLine;
	BOOL					m_noLimCheck;

private:
	//-- by iknow... 2006.5.8 --//
	rxCmdPromptCorner(const rxCmdPromptCorner& );
	rxCmdPromptCorner& operator=(const rxCmdPromptCorner& );
	//rxCmdPromptCorner(const& rxCmdPromptCorner);
	//rxCmdPromptCorner& operator=(const& rxCmdPromptCorner);
};


//================================================================
// Class : rxCmdPromptDist
//----------------------------------------------------------------
// 
//
//
//================================================================
class rxCmdPromptDist : public rxCmdPrompt {
public:
	enum DistType {
		kAny	= 0,
		kNoNeg,
		kNoZero,
		kNoNegNoZero,
		kRange
	};

	rxCmdPromptDist(LPCTSTR msg, LPCTSTR keyWordList, DistType type);
	rxCmdPromptDist(LPCTSTR msg, LPCTSTR keyWordList, DistType type, const AcGePoint3d& basePt);
	virtual ~rxCmdPromptDist();

	virtual Status			getDist();	
	double					value()		
	{ return(m_value); }

	void					setDistType(DistType newType)			
	{ m_distType = newType; }
	void					setRange(double minVal, double maxVal);
	void					setBasePt(const AcGePoint3d& basePt)
	{ m_basePt = basePt; m_useBasePt = TRUE; }
	void					setUseBasePt(BOOL useIt)
	{ m_useBasePt = useIt; }
	void					setUseDashedLine(BOOL useIt)	
	{ m_useDashedLine = useIt; }
	void					set2dOnly(BOOL only2d)
 	{ m_2dOnly = only2d; }
	void					setUnit(rxDefs::LinearUnit unit)	
	{ m_unit = unit; }
	void					setPrecision(int precision)		
	{ m_precision = precision; }		

protected:
	BOOL					inRange();

	double					m_value;
	double					m_minVal;
	double					m_maxVal;
	DistType				m_distType;
	AcGePoint3d				m_basePt;
	BOOL					m_useBasePt;
	BOOL					m_useDashedLine;
	BOOL					m_2dOnly;
	rxDefs::LinearUnit		m_unit;
	int						m_precision;

private:
	void					init();

	//-- by iknow... 2006.5.8 --//
	rxCmdPromptDist(const rxCmdPromptDist& );
	rxCmdPromptDist& operator=(const rxCmdPromptDist& );
	//rxCmdPromptDist(const& rxCmdPromptDist);
	//rxCmdPromptDist& operator=(const& rxCmdPromptDist);
};


//================================================================
// Class : rxCmdPromptDistDef
//----------------------------------------------------------------
// 
//
//
//================================================================
class rxCmdPromptDistDef : public rxCmdPromptDist {
public:
	rxCmdPromptDistDef(LPCTSTR msg, LPCTSTR keyWordList, DistType type, double def);
	rxCmdPromptDistDef(LPCTSTR msg, LPCTSTR keyWordList, DistType type, 
		const AcGePoint3d& basePt, double def);
	virtual ~rxCmdPromptDistDef();

	virtual Status			getDist();	

private:
	double					m_default;

	//-- by iknow... 2006.5.8 --//
	rxCmdPromptDistDef(const rxCmdPromptDistDef& );
	rxCmdPromptDistDef& operator=(const rxCmdPromptDistDef& );
	//rxCmdPromptDistDef(const& rxCmdPromptDistDef);
	//rxCmdPromptDistDef& operator=(const& rxCmdPromptDistDef);
};


//================================================================
// Class : rxCmdPromptAngle
//----------------------------------------------------------------
// 
//
//
//================================================================
class rxCmdPromptAngle : public rxCmdPrompt {
public:
	enum AngleType {
		kAny	= 0,
		kNoZero,
		kRange
	};

	rxCmdPromptAngle(LPCTSTR msg, LPCTSTR keyWordList, AngleType type);
	rxCmdPromptAngle(LPCTSTR msg, LPCTSTR keyWordList, AngleType type, const AcGePoint3d& basePt);
	virtual ~rxCmdPromptAngle();

	virtual Status			getAngle();	
	double					value()
	{ return(m_value); }

	void					setAngleType(AngleType newType)			
	{ m_angType = newType; }
	void					setRange(double minVal, double maxVal);
	void					setBasePt(const AcGePoint3d& basePt)	
	{ m_basePt = basePt; m_useBasePt = TRUE; }
	void					setUseBasePt(BOOL useIt)				
	{ m_useBasePt = useIt; }
	void					setUseDashedLine(BOOL useIt)			
	{ m_useDashedLine = useIt; }
	void					setUnit(rxDefs::AngularUnit unit)			
	{ m_unit = unit; }
	void					setPrecision(int precision)				
	{ m_precision = precision; }		

protected:
	BOOL					inRange();

	double					m_value;
	double					m_minVal;
	double					m_maxVal;
	AngleType				m_angType;
	AcGePoint3d				m_basePt;
	BOOL					m_useBasePt;
	BOOL					m_useDashedLine;
	rxDefs::AngularUnit		m_unit;
	int						m_precision;

private:
	void					init();

	//-- by iknow... 2006.5.8 --//
	rxCmdPromptAngle(const rxCmdPromptAngle& );
	rxCmdPromptAngle& operator=(const rxCmdPromptAngle& );
	//rxCmdPromptAngle(const& rxCmdPromptAngle);
	//rxCmdPromptAngle& operator=(const& rxCmdPromptAngle);
};


//================================================================
// Class : rxCmdPromptAngleDef
//----------------------------------------------------------------
// 
//
//
//================================================================
class rxCmdPromptAngleDef : public rxCmdPromptAngle {
public:
	rxCmdPromptAngleDef(LPCTSTR msg, LPCTSTR keyWordList, AngleType type, double def);
	rxCmdPromptAngleDef(LPCTSTR msg, LPCTSTR keyWordList, AngleType type,
		const AcGePoint3d& basePt, double def);
	virtual ~rxCmdPromptAngleDef();

	virtual Status			getAngle();

private:
	double					m_default;

	//-- by iknow... 2006.5.8 --//
	rxCmdPromptAngleDef(const rxCmdPromptAngleDef& );
	rxCmdPromptAngleDef& operator=(const rxCmdPromptAngleDef& );
	//rxCmdPromptAngleDef(const& rxCmdPromptAngleDef);
	//rxCmdPromptAngleDef& operator=(const& rxCmdPromptAngleDef);
};


//================================================================
// Class : rxCmdPromptString
//----------------------------------------------------------------
// 
//
//
//================================================================
class rxCmdPromptString {
public:
	rxCmdPromptString(LPCTSTR msg, BOOL allowSpaces = TRUE);
	virtual ~rxCmdPromptString();

	virtual rxCmdPrompt::Status	getString();	
	LPCTSTR					value()		
	{ return(m_value); }

protected:
	CString					m_msg;
	CString					m_value;
	BOOL					m_allowSpaces;

private:
	//-- by iknow... 2006.5.8 --//
	rxCmdPromptString(const rxCmdPromptString& );
	rxCmdPromptString& operator=(const rxCmdPromptString& );
	//rxCmdPromptString(const& rxCmdPromptString);
	//rxCmdPromptString& operator=(const& rxCmdPromptString);
};


//================================================================
// Class : rxCmdPromptStringDef
//----------------------------------------------------------------
// 
//
//
//================================================================
class rxCmdPromptStringDef : public rxCmdPromptString {
public:
	rxCmdPromptStringDef(LPCTSTR msg, LPCTSTR def, BOOL allowSpaces = TRUE);
	virtual ~rxCmdPromptStringDef();

	virtual rxCmdPrompt::Status	getString();	

private:
	CString					m_default;

	//-- by iknow... 2006.5.8 --//
	rxCmdPromptStringDef(const rxCmdPromptStringDef& );
	rxCmdPromptStringDef& operator=(const rxCmdPromptStringDef& );
	//rxCmdPromptStringDef(const& rxCmdPromptStringDef);
	//rxCmdPromptStringDef& operator=(const& rxCmdPromptStringDef);
};


//================================================================
// Class : rxCmdPromptEntity
//----------------------------------------------------------------
// 
//
//
//================================================================
class rxCmdPromptEntity : public rxCmdPrompt {
public:
	rxCmdPromptEntity(LPCTSTR msg, LPCTSTR keyWordList, AcRxClass* allowedClass = NULL);
	virtual ~rxCmdPromptEntity();

	virtual Status				getEntity();
	const AcDbObjectId&			objectId()	const			
	{ return(m_objId); }
	const AcGePoint3d&			pickPt() const				
	{ return(m_pickPt); }

	AcDbEntity*					open(AcDb::OpenMode mode);

	void						setAllowNone(BOOL allowIt)	
	{ m_allowNone = allowIt; }
	void						addAllowedClass(AcRxClass* allowedClass);

protected:
	AcDbObjectId				m_objId;
	AcDbVoidPtrArray			m_allowedClasses;
	BOOL						m_allowNone;
	AcGePoint3d					m_pickPt;

	BOOL						correctClass(const AcDbObjectId& objId);

private:
	//-- by iknow... 2006.5.8 --//
	rxCmdPromptEntity(const rxCmdPromptEntity& );
	rxCmdPromptEntity& operator=(const rxCmdPromptEntity& );
	//rxCmdPromptEntity(const& rxCmdPromptEntity);
	//rxCmdPromptEntity& operator=(const& rxCmdPromptEntity);
};

#endif // __RX_CMDPROMPT_H_INCLUDED__