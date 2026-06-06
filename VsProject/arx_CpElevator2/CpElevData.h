#ifndef _CPELEVDATA_H_
#define _CPELEVDATA_H_

class CpElevData : public CObject
{
public:
	CString		m_strSpeed;	
	CString		m_strMan;
	CString		m_strKg;
	CString		m_strWidth;
	CString		m_strOffset;
	CString		m_strInSize;
	CString		m_strOutSize[4];	
};

class CpElevInfo{
public:
	int		m_nType;		// 0:일반형, 1:운구형
	int		m_nStartNum;
	int		m_nEndNum;

	CObList	m_elevList;
	
	~CpElevInfo();

	BOOL		ReadData(CString strFileName);
	void		ResetData();
	BOOL		ReadLine(CString& strLine,FILE* fp);
	void		StrTrim(CString & strTemp);
	void		GetStartEndNum(CString strLine);
	CpElevData* GetElevData(CString strLine);

};

#endif
