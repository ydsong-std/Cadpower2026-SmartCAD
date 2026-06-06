#include "stdafx.h"
#include "AuthorizationCode.h"
#include "Encode.h"
#include "timelock.h"
#include "fileAttr.h"

//////////////////////////////////////////////////////////////////////////


CAuthorizationCode::CAuthorizationCode()
{
	Initialize();
}

void CAuthorizationCode::Initialize()
{
	m_strAuthoCode = _T("z6w8on!kw");
	m_FirstTime = m_LastTime = CTime::GetCurrentTime();
	MakeRandomNumber();
}

// MBCS 하위 프로젝트 응용을 위해..MBCS 로 고정...
//////////////////////////////////////////////////////////////////////////
void CAuthorizationCode::EncodeStringX(void* pData, long lDataSize, int nKey)
{
	LPSTR pszVal = (LPSTR)pData;
	long lLen = strlen(pszVal);
	for(int i=0;i<lLen-1;i++)
	{		
		pszVal[i] ^= nKey;
	}
	memcpy(pszVal+lDataSize-4, &lLen, 4);
}
void CAuthorizationCode::DecodeStringX(void* pData, long lDataSize, int nKey)
{
	LPSTR pszVal = (LPSTR)pData;
	long lLen = 0;
	memcpy(&lLen, pszVal+lDataSize-4, 4);
	for(int i=0;i<lLen-1;i++)
	{		
		pszVal[i] ^= nKey;
	}
}

int CAuthorizationCode::GetHiddenPassDay1(BOOL bGet)
{
	// 'Win.info'에 설치일 정보를 기록하여, 설치제거 후 재설치해도 실행이 안되도록 한다.
	TCHAR tmp[20] = {0}; 
	CTime current = CTime::GetCurrentTime();
	CString product = acpxProductName();


	::GetProfileString(_T("NCP Global"), product, _T("none"), tmp, 20); 
	CString temp = tmp; // 왜 이런 짓을 했냐구? temp.GetBuffer(20)로 받으니까 CString 함수들이 안먹드라구...
	if (bGet==TRUE)
	{
		if (temp==_T("none")) 
		{ 
			AfxMessageBox(_T("Lock Information Handling Error!!")); 
			return -1;
		}
		int baseyear = min(_ttoi(temp.Left(4)), current.GetYear()); 
		int year = _ttoi(temp.Left(4)); 
		int month = _ttoi(temp.Mid(5, 2)); 
		int day = _ttoi(temp.Right(2)); 

		long date1 = getPassDay(year, month, day, baseyear);
		long date2 = getPassDay(current.GetYear(), current.GetMonth(), current.GetDay(), baseyear);

		return date2-date1;
	}
	else	// 최초 설치일 입력.  설치시 입력할경우... 재설치시를 위해.. 없을경우만 입력. 
	{
		if (temp==_T("none")) 
		{  
			if (!::WriteProfileString(_T("NCP Global"), product, current.Format(_T("%Y.%m.%d")))) 
			{ 
				AfxMessageBox(_T("Lock Information Handling Error!!")); 
				//	temp.ReleaseBuffer();
				return -1;
			}
		}
		return 0;
	}
	return -1;
}


int CAuthorizationCode::GetHiddenPassDay2(BOOL bGet)
{
	CTime current = CTime::GetCurrentTime();
	CString product = acpxProductName();


	CString strDate(_T(""));
	UpdateDllInfo(true, product, strDate.GetBuffer(32));	// 정보를 읽어와서..
	strDate.ReleaseBuffer();
	if (bGet==TRUE)
	{

		if (strDate.IsEmpty())
		{
			AfxMessageBox(_T("Lock Information Handling Error!!")); 
			return -1;
		}
		int baseyear = min(_ttoi(strDate.Left(4)), current.GetYear()); 
		int year = _ttoi(strDate.Left(4)); 
		int month = _ttoi(strDate.Mid(5, 2)); 
		int day = _ttoi(strDate.Right(2)); 

		int date1 = getPassDay(year, month, day, baseyear);
		int date2 = getPassDay(current.GetYear(), current.GetMonth(), current.GetDay(), baseyear);

		return date2-date1;
	}
	else
	{
		if (!strDate.IsEmpty())		return 0;
		if ( !UpdateDllInfo(false, product, (current.Format(_T("%Y.%m.%d"))).GetBuffer(0) ) ) 
		{
			AfxMessageBox(_T("Lock Information Handling Error!!")); 
			return -1;
		}
		else
			return 0;
	}
	return -1;
}

//////////////////////////////////////////////////////////////////////////

BOOL CAuthorizationCode::IsNumber(LPCTSTR lpszStr)
{
	if (lpszStr==NULL)	return FALSE;	
	int nLen = _tcslen(lpszStr);
	if (nLen==0)	return FALSE;

	for (int i=0; i<nLen; i++) 
		if (lpszStr[i] < _T('0') || lpszStr[i] > _T('9'))	return FALSE;
	return TRUE;
}

CString CAuthorizationCode::GetOnlyNumber(CString str)
{
	if (str.IsEmpty()) return str;

	TCHAR *text=NULL; 
	text = str.GetBuffer(0);

	int cnt = 0;
	while (*text < _T('0') || *text > _T('9')) { 
		text++;
		cnt++;
		if(cnt >= str.GetLength()) return _T(""); 
	}

	int len = _tcslen(text); 

	for (int i=0; i<len; i++) {
		if (*(text+i) < _T('0') || *(text+i) > _T('9')) { //숫자가 아니면..   
			for (int j=i; j<len-1; j++)
				*(text+j) = *(text+j+1);
			len--;
			i--; // 잘 생각해봐.. 왜인지.
			*(text+len) = _T('\0'); 
		}
	}
	str =  text; // x64...

	return str;
}

//////////////////////////////////////////////////////////////////////////

BOOL CAuthorizationCode::IsAuthorize()
{
	if (m_strAppSerial.IsEmpty())	return FALSE;
	if (m_strAuthoCode.IsEmpty())	return FALSE;
	CString strAutho = CalcAuthorizationCode(acpxSerialNumber(), acpxAppCode1());
	if (m_strAuthoCode.CompareNoCase(strAutho) == 0)
		return TRUE;
	return FALSE;
}

BOOL CAuthorizationCode::SetSerialNumber(CString strVal)
{
	m_strAppSerial = GetOnlyNumber(strVal);
	if (m_strAppSerial.GetLength() != 7) return FALSE;
	return IsNumber(m_strAppSerial);
}

BOOL CAuthorizationCode::SetAutoCADSerialNumber(CString strVal)
{
	m_strAuxSerial = GetOnlyNumber(strVal);
	if (m_strAuxSerial.GetLength() != 11) return FALSE;
	return IsNumber(m_strAuxSerial);
}

BOOL CAuthorizationCode::SetApplicationCode(CString strVal)
{
	m_strAppCode1 = strVal;
	if (m_strAppCode1.GetLength() != 10) return FALSE;
	return SetDiskIDNumber(strVal.Mid(1, 7));
}

BOOL CAuthorizationCode::SetDiskIDNumber(CString strVal)
{
	if (strVal.GetLength() > 7) return FALSE;
	else if(strVal.GetLength() < 7) {
		CString temp = _T("0"); 
		for(int i = strVal.GetLength(); i<6; i++) temp += _T("0"); 
		m_strHddId.Format(_T("%s%s"), temp, strVal);  
	}
	else m_strHddId = strVal;
	return TRUE;
}

BOOL CAuthorizationCode::SetAuthorizationCode(CString strVal)
{
	if (strVal.GetLength() != 9)		return FALSE;
	m_strAuthoCode = strVal;
	return TRUE;
}


//////////////////////////////////////////////////////////////////////////


CString CAuthorizationCode::Encode(CString data)
{
	int length = data.GetLength();
	for (int i=0; i<length; i++) {
		data.SetAt(i, data[i] + _T('Z') + 3); 
	}
	return data;
}

CString CAuthorizationCode::Decode(CString data)
{
	int length = data.GetLength();
	for (int i=0; i<length; i++) {
		data.SetAt(i, data[i] - _T('Z') - 3); 
	}
	return data;
}

//////////////////////////////////////////////////////////////////////////

void CAuthorizationCode::SaveInfo()
{
	CString strCpInfo = acpxDataLocation(2) + _T("\\") + LOCK_FILE_NAME;
	CFileStatus iStatus;
	CFile::GetStatus(strCpInfo, iStatus);
	m_mtime = iStatus.m_mtime;
	m_ctime = iStatus.m_ctime;

	CTime curTime = CTime::GetCurrentTime();
	if (m_FirstTime > curTime)		m_FirstTime = curTime;
	if (m_LastTime < curTime)		m_LastTime = curTime;

	CString strCpData = acpxDataLocation(2) + _T("\\") + DATA_FILE_NAME;
	CFileStatus rStatus;
	CFile::GetStatus(strCpData, rStatus);	// 파일상태 유지를 위해 저장...
	fileProcess(strCpData);
	TRY {    
		TCHAR SAVEDATA[2048] = {0};			//
		memset(SAVEDATA, _T('\0'), 2048);	//
		int size = sizeof(TCHAR)*9*2 + sizeof(CTime)*2 + sizeof(TCHAR)*12*4 + sizeof(CTime)*2 + sizeof(TCHAR)*7;
		int csize;
		CString code;
		code = Encode(m_strAuthoCode);
		csize = sizeof(TCHAR)*9; 
		memcpy(SAVEDATA, code.GetBuffer(0), csize);
		csize += sizeof(TCHAR) * 9; 
		memcpy(&SAVEDATA[csize], (void *)&(m_FirstTime), sizeof(CTime));
		csize += sizeof(CTime);
		memcpy(&SAVEDATA[csize], (void *)&(m_LastTime), sizeof(CTime));
		csize += sizeof(CTime);
		code = Encode(random1);
		memcpy(&SAVEDATA[csize], code.GetBuffer(0), sizeof(TCHAR)*12); 
		csize += sizeof(TCHAR)*12; 
		code = Encode(random2);
		memcpy(&SAVEDATA[csize], code.GetBuffer(0), sizeof(TCHAR)*12); 
		csize += sizeof(TCHAR)*12; 
		code = Encode(random3);
		memcpy(&SAVEDATA[csize], code.GetBuffer(0), sizeof(TCHAR)*12); 
		csize += sizeof(TCHAR)*12; 
		code = Encode(random4);
		memcpy(&SAVEDATA[csize], code.GetBuffer(0), sizeof(TCHAR)*12); 
		csize += sizeof(TCHAR)*12; 
		memcpy(&SAVEDATA[csize], (void *)&(m_ctime), sizeof(CTime));
		csize += sizeof(CTime);
		memcpy(&SAVEDATA[csize], (void *)&(m_mtime), sizeof(CTime));
		csize += sizeof(CTime);

		//-- by iknow... 2007.4.27 --// 시리얼 추가...
		
		code = Encode(m_strAppSerial);
		memcpy(&SAVEDATA[csize], code.GetBuffer(0), sizeof(TCHAR)*12); 
		csize += sizeof(TCHAR)*7;
		CFile savefile(strCpData, CFile::modeReadWrite);
		//-- by iknow... 2005.6.28 --//	CpData.dll 의 바이너리 확인후 사용할것.
		savefile.Seek(0x310, CFile::begin);
		savefile.Write(SAVEDATA, size * 4);

		savefile.Close();
	} CATCH( CFileException, e) 
	{    
		AfxGetMainWnd()->MessageBox(_T("치명적 오류 발생."), acpxProductName(), MB_ICONSTOP); 		//-- by iknow... 2007.3.13 --//
	} END_CATCH
	CFile::SetStatus(strCpData, rStatus);
}

BOOL CAuthorizationCode::LoadInfo()
{
	CString strCpData = acpxDataLocation(2) + _T("\\") + DATA_FILE_NAME;
	TRY {    
		TCHAR SAVEDATA[2048] = {0}, tmp[1024] = {0};  //
		int size = sizeof(TCHAR)*9*2 + sizeof(CTime)*2 + sizeof(TCHAR)*12*4 + sizeof(CTime)*2 + sizeof(TCHAR)*7;
		int csize;
		memset(SAVEDATA, _T('\0'), 2048);		//

		CFile loadfile(strCpData, CFile::modeRead);

		//-- by iknow... 2005.6.28 --//	CpData.dll 의 바이너리 확인후 사용할것.
		loadfile.Seek(0x310, CFile::begin);
		loadfile.Read(SAVEDATA, size * 4);
		loadfile.Close();

		csize = sizeof(TCHAR)*9; 
		memset(tmp, _T('\0'), 1024);  
		memcpy(tmp, SAVEDATA, csize);
		m_strAuthoCode = Decode(tmp);
		csize += sizeof(TCHAR) * 9;
		memset(tmp, _T('\0'), 1024);  
		memcpy((void *)&m_FirstTime, &SAVEDATA[csize], sizeof(CTime));
		csize += sizeof(CTime);
		memcpy((void *)&m_LastTime, &SAVEDATA[csize], sizeof(CTime));
		csize += sizeof(CTime);
		memset(tmp, _T('\0'), 1024);  
		memcpy(tmp, &SAVEDATA[csize], sizeof(TCHAR)*12);  
		random1 = Decode(tmp);
		csize += sizeof(TCHAR)*12;  
		memset(tmp, _T('\0'), 1024);  
		memcpy(tmp, &SAVEDATA[csize], sizeof(TCHAR)*12); 
		random2 = Decode(tmp); 
		csize += sizeof(TCHAR)*12; 
		memset(tmp, _T('\0'), 1024); 
		memcpy(tmp, &SAVEDATA[csize], sizeof(TCHAR)*12); 
		random3 = Decode(tmp);
		csize += sizeof(TCHAR)*12; 
		memset(tmp, _T('\0'), 1024); 
		memcpy(tmp, &SAVEDATA[csize], sizeof(TCHAR)*12); 
		random4 = Decode(tmp);
		csize += sizeof(TCHAR)*12; 
		memcpy((void *)&m_ctime, &SAVEDATA[csize], sizeof(CTime));
		csize += sizeof(CTime);
		memcpy((void *)&m_mtime, &SAVEDATA[csize], sizeof(CTime));
		csize += sizeof(CTime);
		//-- by iknow... 2007.4.27 --// 시리얼 추가...
		memset(tmp, _T('\0'), 1024); 
		memcpy(tmp, &SAVEDATA[csize], sizeof(TCHAR)*7); 
		m_strAppSerial = Decode(tmp);
		csize += sizeof(TCHAR)*7; 
	} 
	CATCH( CFileException, e)
	{    
		AfxGetMainWnd()->MessageBox(_T("치명적 오류 발생."), acpxProductName(), MB_ICONSTOP); 		//-- by iknow... 2007.3.13 --//
		return FALSE;
	}
	END_CATCH

		return TRUE;
}


//
//	Return Value
//
//		-3 : File Create/Modify Time is modified by someone.
//		-2 : "CpData.dll" file error.
//		-1 : "CpData.dll" file does not exist.
//		 0 : Registration information does not exist. ("CpData.dll" is clean.)
//		 1 : Registration information is valid.
//
int CAuthorizationCode::IsExistInfo()
{
	
	CString strCpData = acpxDataLocation(2) + _T("\\") + DATA_FILE_NAME;
	CFileFind ff;
	if (ff.FindFile(strCpData) == 0)	{
		return -1;
	}
	
	if (!LoadInfo()){
		return -2;
	}
	if (m_strAuthoCode.IsEmpty()){
		return 0;
	}

	if (!IsNumber(random1) || !IsNumber(random2) || !IsNumber(random3) || !IsNumber(random4)){
		return -2;
	}

	CFileStatus rStatus;
	CString strCpInfo = acpxDataLocation(2) + _T("\\") + LOCK_FILE_NAME;



	// 날짜 비교...
	CFile::GetStatus(strCpInfo, rStatus);
	if (memcmp((void *)&(rStatus.m_ctime), (void*)&m_ctime, sizeof(CTime)) != 0 ||
		memcmp((void *)&(rStatus.m_mtime), (void*)&m_mtime, sizeof(CTime)) != 0)
	{
		return -3;
	}

	return 1;
}

void CAuthorizationCode::MakeRandomNumber()
{
	srand( (unsigned)time( NULL ) );
	int data;
	random1 = random2 = random3 = random4 = _T("012345678901");
	for (int i=0; i<12; i++) {
		data = rand() % 10;
		random1.SetAt(i, data+_T('0')); 
	}
	for (int i=0; i<12; i++) {
		data = rand() % 10;
		random2.SetAt(i, data+_T('0')); 
	}
	for (int i=0; i<12; i++) {
		data = rand() % 10;
		random3.SetAt(i, data+_T('0')); 
	}
	for (int i=0; i<12; i++) {
		data = rand() % 10;
		random4.SetAt(i, data+_T('0')); 
	}
}


//////////////////////////////////////////////////////////////////////////

CString CAuthorizationCode::CalcApplicationCode(LPCTSTR lpszHddId)
{
//-- by iknow... 2007.4.30 --//  맥어드레스 병용을 위해 수정..
	CString strTmp(lpszHddId);
	strTmp.Replace(_T("-"), _T(""));
	strTmp.MakeReverse();
	while (strTmp.GetLength() < 9)
		strTmp += _T("0");
	strTmp = strTmp.Left(9) + AUTHO_POL_STR;
	return strTmp;
	//CString strTmp(lpszHddId);
	//strTmp = GetOnlyNumber(strTmp);
	//TCHAR szBuffer[16] = {0}; 
	//_stprintf(szBuffer, _T("%d%s"), SCRAMBLE_KEY_PCODE, strTmp); 
	//int sum = 0;
	//if (strTmp.IsEmpty()) 
	//	szBuffer[8] = _T('0'); 
	//else 
	//{
	//	for(int i=0; i<strTmp.GetLength(); i++) sum += strTmp[i] - _T('0'); 
	//	szBuffer[8] = sum % 10 + _T('0'); 
	//}
	//szBuffer[9] = AUTHO_POL_STR;	
	//szBuffer[10] = _T('\0'); 
	//return CString(szBuffer);
//
}

CString CAuthorizationCode::CalcAuthorizationCode(LPCTSTR lpszSerial, LPCTSTR lpszApp)
{
	TCHAR pszRet[10] = {0};
	GetAuthoCode(lpszSerial, lpszApp, pszRet);
	return CString(pszRet);
}

long CAuthorizationCode::GetPassDay()
{
	CTime curTime = CTime::GetCurrentTime();
	if (m_FirstTime > curTime)		m_FirstTime = curTime;
	if (m_LastTime < curTime)		m_LastTime = curTime;

	CTimeSpan span = m_LastTime - m_FirstTime;
	return span.GetDays();
}

//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////

//-- by iknow... 2007.4.20 --// 하위 MBCS 프로젝트와의 호환을 위해.. MBCS 로 
bool CAuthorizationCode::UpdateDllInfo(bool bGet, LPCTSTR pszProduct, LPTSTR pszDate)  
{	
	TCHAR szHeader[] = _T("//bycospec//");
	TCHAR szDataFilePath[_MAX_PATH] = {0};

	// 시스템 설치 날짜 구하기....
	::GetWindowsDirectory(szDataFilePath, _MAX_PATH);	
	CFileStatus stSys;				
	CFile::GetStatus(szDataFilePath, stSys);
	
	// 파일상태 유지를 위해 저장시에 사용....
	_tcscat(szDataFilePath, _T("\\acpxasys.dll"));
	CFileStatus stDll;
	CFile::GetStatus(szDataFilePath, stDll);	
	

	

	stDll.m_ctime = stSys.m_ctime;
	stDll.m_mtime = stSys.m_mtime;
	stDll.m_attribute = CFile::archive;

	char szBuf[3482] = {0};		// 표시 나지않을 적당한 크기로...
	FILE *pf = NULL;
	if (bGet)	// load...
	{
		
		pf = _tfopen(szDataFilePath, _T("rb"));  
		if(pf != NULL)
		{
			// MBCS 로 읽어 디코딩.....
			fread(szBuf, sizeof(szBuf), 1, pf);
			DecodeStringX(szBuf, sizeof(szBuf), 110);
			CString buf = CA2T(szBuf);

			buf.TrimRight();
			int nPos1 = buf.Find(pszProduct);
			if (nPos1!=-1)
			{
				for (;;)	// 기타 오류로 인해, 추가로 덧써질 경우..
				{
					int nOld = nPos1;
					nPos1 = buf.Find(pszProduct, nPos1+1);					
					if (nPos1==-1)
					{
						nPos1 = nOld;
						break;
					}					
				}
				int nPos2 = buf.Find(_T('='), nPos1); 
				if (nPos2!=-1)
				{
					_tcscpy(pszDate, buf.Mid(nPos2+1, 10));		//cadpower 2006=2005.06.26
					fclose(pf);
					//-- by iknow... 2007.4.23 --// 로드시에는 파일속성 변경하지 않음..
					//CFile::SetStatus(szDataFilePath, stDll);
					return true;
				}
			}
			//-- by iknow... 2007.4.23 --// 로드시에는 파일속성 변경하지 않음..
			//CFile::SetStatus(szDataFilePath, stDll);
			fclose(pf);
		}
	}
	else	// save...
	{
		CFileFind ff;
		if ( ff.FindFile(szDataFilePath) )	// 추가...
		{
			pf = _tfopen(szDataFilePath, _T("r+b")); 
			if(pf != NULL)
			{
				// MBCS 로 읽어 디코딩.....
				fread(szBuf, sizeof(szBuf), 1, pf);
				DecodeStringX(szBuf, sizeof(szBuf), 110);
				CString buf = CA2T(szBuf);

				buf.TrimRight();
				buf = buf +  _T(";") + pszProduct + _T("=") + pszDate;

				// MBCS 로 변환후 인코딩 하여 쓰기...
				strcpy(szBuf, CT2A(buf));
				EncodeStringX(szBuf, sizeof(szBuf), 110);
				fseek(pf, 0, SEEK_SET);
				fwrite(szBuf, sizeof(szBuf)+1, 1, pf);
				fclose(pf);
				CFile::SetStatus(szDataFilePath, stDll);
				return true;
			}
		}
		else	// 생성...
		{
			pf = _tfopen(szDataFilePath, _T("wb")); 
			if(pf != NULL)
			{
				// MBCS 로 변환후 인코딩 하여 쓰기...
				CString buf;
				buf.Format(_T("%s%s=%s"), szHeader, pszProduct, pszDate);
				strcpy(szBuf, CT2A(buf));
				EncodeStringX(szBuf, sizeof(szBuf), 110);

				fwrite(szBuf, sizeof(szBuf)+1, 1, pf);
				fclose(pf);
				CFile::SetStatus(szDataFilePath, stDll);
				return true;
			}
		}
	}
	return false;
}

//////////////////////////////////////////////////////////////////////////


