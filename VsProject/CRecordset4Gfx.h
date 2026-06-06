#pragma once


#include "afxdb.h"

#define CDaoRecordset CRecordset4Gfx
#define CDaoFieldInfo CODBCFieldInfo
#define CDaoException CDBException
#define m_nType m_nSQLType

typedef enum DataTypeEnum
{	dbBoolean	= 1,
	dbByte	= 2,
	dbInteger	= 3,
	dbLong	= 4,
	dbCurrency	= 5,
	dbSingle	= 6,
	dbDouble	= 7,
	dbDate	= 8,
	dbBinary	= 9,
	dbText	= 10,
	dbLongBinary	= 11,
	dbMemo	= 12,
	dbGUID	= 15,
	dbBigInt	= 16,
	dbVarBinary	= 17,
	dbChar	= 18,
	dbNumeric	= 19,
	dbDecimal	= 20,
	dbFloat	= 21,
	dbTime	= 22,
	dbTimeStamp	= 23
}	DataTypeEnum;

class CRecordset4Gfx : public CRecordset
{
public:
	CRecordset4Gfx(void) {};
	~CRecordset4Gfx(void) {};

	inline void	GetFieldInfo(int nIndex, CODBCFieldInfo& fieldinfo) 
	{ 
		CRecordset::GetODBCFieldInfo(nIndex,fieldinfo); 
	}

	inline short GetFieldCount() 
	{ 
		return CRecordset::GetODBCFieldCount(); 
	}

	inline COleVariant TransValue(CDBVariant& dbVar)
	{
		COleVariant oleVar;
		switch(dbVar.m_dwType)
		{
		//case DBVT_BOOL	:	oleVar = dbVar.m_boolVal;	break;
		case DBVT_UCHAR :	oleVar = dbVar.m_chVal;		break;
		case DBVT_SHORT :	oleVar = dbVar.m_iVal;		break;
		case DBVT_LONG  :	oleVar = dbVar.m_lVal;		break;
		case DBVT_SINGLE :	oleVar = dbVar.m_fltVal;	break;
		case DBVT_DOUBLE :	oleVar = dbVar.m_dblVal;	break;
		//case DBVT_DATE :	oleVar = dbVar.m_pdate;		break;
		//case DBVT_STRING :	oleVar = dbVar.m_pstring;	break;
		//case DBVT_BINARY :	oleVar = dbVar.m_pbinary;	break;
		}
		return oleVar;
	}

	inline void		GetFieldValue(int nIndex, COleVariant& varValue)
	{
		CDBVariant dbVar;
		CRecordset::GetFieldValue(nIndex, dbVar); 
		varValue = TransValue(dbVar);
	}

	// 2007.4.18 hana  SetFieldValue함수가 현재 호출되지 않아 작성 안하였음.
	inline void		SetFieldValue(int nIndex, LPCTSTR lpszValue) {};

	inline BOOL		FindFirst(LPCTSTR lpszFilter)	{ return false;	}	// ???
};
