#pragma once


struct CPX
{
	enum AcMgr
	{
		eUnknown =	0x1,
		eACAD =		0x2,
		eACLT =		0x4,
		eAOEM =		0x8,
		eAll =		eUnknown | eACAD | eACLT | eAOEM,
	};

	// 버티컬 제품군 구분에 따른 버전 구분...
	// 건설 관련 지원 제품만 구분.. 나머지는 무시..(MDT, EL)
	enum AcPrd
	{
		pUnknown =	0x1,
		pCAD =		0x2,
		pADT =		0x4,
		pMAP =		0x8,
		pLDT =		0x10,
		pMEP =		0x20,	//-- by iknow... 2007.4.5 --//  (Autodesk Building System, Autodesk MEP...)
		pAll =		pUnknown | pCAD | pADT | pMAP | pLDT | pMEP,
	};

	// 제품 출시에 따른 버전 구분...
	enum AcVer
	{
		vUnknown =  0x1,	
		v2011 =		0x2000,	
		v2012 =		0x4000,
		v2013 =		0x8000,
		v2014 =		0x10000,
		v2015 =		0x20000,
		v2016 =		0x40000,
		v2017 =		0x80000,
		v2018 =		0x100000,
		v2019 =		0x200000,
		v2020 =		0x400000,
		v2021 =		0x800000,
		v2022 =		0x1000000,
		v2026 =		0x2000000,
		vAll =		vUnknown | v2011 | v2012 | v2013 | v2014 | v2015 | v2016 | v2017 | v2018 | v2019 | v2020 | v2021 | v2022 | v2026,	// 2007.1 x64 Migration
	};

	// 바이너리 호환성에 따른 릴리즈..
	enum AcRel
	{
		rUnknown =	0x1,
		r14 =		0x2,
		r15 =		0x4,
		r16 =		0x8,
		r17 =		0x10,
		r18 =		0x20,
		r19 =		0x40,
		r20 =		0x80,
		r21 = 0x100,
		r22 = 0x200,
		r26 = 0x400,
		rAll =		rUnknown | r14 | r15 | r16 | r17 | r18 | r19 | r20 | r21 | r22 | r26,
	};


};


class CpAcInfo
{
public:
		CpAcInfo();
		~CpAcInfo();

		CpAcInfo(LPCTSTR lpszKey);	// SOFTWARE\Autodesk\AutoCAD LT\R11\ACLT-4001:409 
		void Init();
		void Copy(const CpAcInfo& val);
		CpAcInfo& operator=(const CpAcInfo& val);

		void SetKey(LPCTSTR lpszKey);
		void FillAcInfo();
		bool GetExeVersion(LPCTSTR lpszFileName, LPTSTR lpszResult);
			
		CString	Key() const				{ return m_szKey; }
		CPX::AcMgr AcMgroup() const		{ return m_acMgr; }					// eACAD, eACLT, eAOEM,
		CPX::AcPrd AcProduct() const	{ return m_acPrd; }					// pCAD, pADT, pMAP, pLDT,
		CPX::AcVer AcVersion() const	{ return m_acVer; }					// v2004, v2005, v2006, 
		CPX::AcRel AcRelease() const	{ return m_acRel; }					// r15, r16, r17
																			// (ACLT-4001:409)..16.0
		CString ReleaseStr() const	{ return CString(m_szRelease); }		// R11, R16.0.....
		CString MgroupStr() const	{ return CString(m_szMgroup); }			// ACLT		
		CString ProductId() const	{ return CString(m_szProductId); }		// 4001
		CString LocaleId() const	{ return CString(m_szLocaleId); }		// 409
		
		CString ProductName() const		{ return CString(m_szProductName); }	// AutoCAD LT 2006
		CString ProductCode() const		{ return CString(m_szProductCode); }	// {5783F2D7-0134-0409-0000-0060B0CE6BBA}
		CString SerialNumber() const	{ return CString(m_szSerialNumber); }	// 000-00000000
		CString Location()	const		{ return CString(m_szLocation); }		// C:\Program Files\AutoCAD LT 2006

private:

	CPX::AcMgr m_acMgr;
	CPX::AcPrd m_acPrd;	
	CPX::AcVer m_acVer;
	CPX::AcRel m_acRel;

	TCHAR m_szRelease[32];
	TCHAR m_szMgroup[32];
	TCHAR m_szProductId[32];
	TCHAR m_szLocaleId[32];

	TCHAR m_szKey[_MAX_PATH];
	TCHAR m_szProductName[_MAX_PATH];
	TCHAR m_szProductCode[_MAX_PATH];
	TCHAR m_szSerialNumber[_MAX_PATH];
	TCHAR m_szLocation[_MAX_PATH];
};



