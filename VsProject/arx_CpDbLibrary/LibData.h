#ifndef _LIBDATA_H_
#define _LIBDATA_H_


//typedef enum _PRODUCT_CODE
//{
//	PCODE_FRIDGE, 	// ≥√¿Â∞Ì
//	PCODE_WASHER, 	// ºº≈π±‚
//	PCODE_AIRCON 	// ø°æÓƒ‹
//} PRODUCT_CODE;

//#define	STRING_FRIDGE	_T("≥√¿Â∞Ì")
//#define	STRING_WASHER	_T("ºº≈π±‚")
//#define	STRING_AIRCON	_T("ø°æÓƒ‹")



class LibData : public CObject
{
public:
	LibData& operator=(const LibData& copyFrom);

	CString m_strCode;
	CString	m_strMaker;
	CString	m_strCapa;
	CString	m_strSize;
	CString	m_strModel;
	CString	m_strType;
	CString m_strFile;
};

class LibInfo{
public:
	int		m_nType;
	int		m_nStartNum;
	int		m_nEndNum;

	CObList	m_LibList;
	
	~LibInfo();

	BOOL		ReadData(CString strFileName);
	BOOL		WriteData(CString strFileName);

	BOOL		ReadLine(CString& strLine,FILE* fp);
	BOOL		WriteLine(const CString& strLine, FILE* fp);

	void		ResetData();
	void		StrTrim(CString & strTemp);
	void		GetStartEndNum(CString strLine);
	LibData*	GetLibData(CString strLine);

};

#endif
