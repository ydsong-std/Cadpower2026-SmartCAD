#pragma once



class CAuthorizationCode
{
public:

	CAuthorizationCode();
	~CAuthorizationCode() {};
	void Initialize();

	// 인코딩, 디코딩 등 기타함수. 설치시 날짜 기입 호출..
// static function list...
	static bool UpdateDllInfo(bool bGet, LPCTSTR pszProduct, LPTSTR pszDate); 
	static void EncodeStringX(void* pData, long lDataSize, int chKey);
	static void DecodeStringX(void* pData, long lDataSize, int chKey);

	static CString CalcApplicationCode(LPCTSTR lpszHddId);
	static CString CalcAuthorizationCode(LPCTSTR lpszSerial, LPCTSTR lpszApp);

	static int GetHiddenPassDay1(BOOL bGet = TRUE);	// ini 에 기록...
	static int GetHiddenPassDay2(BOOL bGet = TRUE);	// dll 에 기록...

	static BOOL IsNumber(LPCTSTR lpszStr);
	static CString GetOnlyNumber(CString str);

// 멤버..
	void SaveInfo();	// 매 실행시 마다 몇일째 인지 레지스트리 기록 위해...
	BOOL LoadInfo();

	long GetPassDay();	// 레지스트리 기록값...
	int IsExistInfo();

	BOOL IsAuthorize();

	BOOL SetSerialNumber(CString strVal);
	BOOL SetAutoCADSerialNumber(CString strVal);
	BOOL SetApplicationCode(CString strVal);
	BOOL SetDiskIDNumber(CString strVal);
	BOOL SetAuthorizationCode(CString strVal);

	CString GetSerialNumber()			{ return m_strAppSerial; }	
	CString GetAutoCADSerialNumber()	{ return m_strAuxSerial; }	
	CString GetApplicationCode()		{ return m_strAppCode1; }	
	CString GetDiskIDNumber()			{ return m_strHddId; }
	CString GetAuthorizationCode()		{ return m_strAuthoCode; }


private:
	void MakeRandomNumber();

	CString Encode(CString data);
	CString Decode(CString data);

	CString random1, random2, random3, random4;

	CString m_strAppSerial;	// Main Application Serial... cadpower....
	CString m_strAuxSerial;	// autocad serial number..   
	CString m_strAppCode1;  // application code
	CString m_strHddId;		
	CString m_strAuthoCode; 

	CTime m_FirstTime;		// 최초 실행일 
	CTime m_LastTime;		// 최종 실행일
	CTime m_mtime;		// 파일 수정일...
	CTime m_ctime;		// 파일 t생성일..
};
