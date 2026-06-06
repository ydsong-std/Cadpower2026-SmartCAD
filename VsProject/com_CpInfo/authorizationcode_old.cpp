/////////////////////////////////////////////////////////////////////////////
//
//	AuthorizationCode.cpp - implementation of class 'CAuthorizationCode'
//		- made by lado - 2003/06/16
//
/////////////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "AuthorizationCode.h"
#include "stdlib.h"
//#include "getAppPath.h"
#include "timelock.h"
#include "fileAttr.h"
#include "Resource.h"
//#include "AuthorizeFunc.h"



//////////////////////////////////////////////////////////////////////////


CAuthorizationCode::CAuthorizationCode()
{
	m_headerAll = _T("z6w8on!kw");
	MakeRandomNumber();

//	m_cn = _T("ladoiscap"); // customer number는 사용하지 않음.
}

BOOL CAuthorizationCode::SetAutoCADSerialNumber(CString SN)
{
	m_sn = GetOnlyNumber(SN);

	if (m_sn.GetLength() != 11) return FALSE;

	return IsNumber(m_sn);
}

BOOL CAuthorizationCode::SetDiskIDNumber(CString DN)
{
	// DiskID (7) -> Hexadecimal
	if (DN.GetLength() > 7) return FALSE;
	else if(DN.GetLength() < 7) {
		CString temp = _T("0"); 
		for(int i = DN.GetLength(); i<6; i++) temp += _T("0"); 
		m_dn.Format(_T("%s%s"), temp, DN);  
	}
	else m_dn = DN;

	return TRUE;
}

CString CAuthorizationCode::GetApplicationCode()
{
	// Application Code 1 (10자리; 영문자 숫자 혼합)
	// -> 제품 식별 code (1자리; 숫자) + DiskID (7자리; 영문자 숫자 혼합)
	//    + DiskID check code (1자리; 숫자) + 신규 식별 코드 (1자리)
	// * made by lado *
	CString DN = m_dn;
	CString temp = GetOnlyNumber(DN);
	TCHAR cTmp[16]; 
	_stprintf(cTmp, _T("%d%s"), SCRAMBLE_KEY_PCODE, DN); 
	int sum = 0;
	if (temp.IsEmpty()) cTmp[8] = _T('0'); 
	else {
		for(int i=0; i<temp.GetLength(); i++) sum += temp[i] - _T('0'); 
		cTmp[8] = sum % 10 + _T('0'); 
	}

//	cTmp[9] = 'p'; // 신규 식별 코드 'p' 버전
//	cTmp[9] = 'a'; // 신규 식별 코드 'a' 버전		
//	cTmp[9] = 'b'; // 신규 식별 코드 'b' 버전 // 캐드파워 2005 제품군

	cTmp[9] = AUTHO_POL_STR;	
	cTmp[10] = _T('\0'); 
	DN.Format(_T("%s"), cTmp); 

//	m_ac = Filtering(DN, "ladoiscap");
	m_ac = DN; // 그대로 넣기로 결정되었기에...

	return m_ac;
}

BOOL CAuthorizationCode::SetCadpowerSerialNumber(CString CSN)
{
	m_csn = GetOnlyNumber(CSN);

	if (m_csn.GetLength() != 7) return FALSE;

	return IsNumber(m_csn);
}

BOOL CAuthorizationCode::SetApplicationCode(CString AC)
{
	m_ac = AC;

	//if (m_ac.GetLength() != 9) return FALSE;
	if (m_ac.GetLength() != 10) return FALSE;

	//return SetDiskIDNumber(AC.Left(7));
	return SetDiskIDNumber(AC.Mid(1, 7));

//	return IsNumber(m_ac);
}

CString CAuthorizationCode::GetAuthorizationCode()
{
/*	////m_cn을 모두 m_csn으로 바꿈 
	CString AC, tmp;
	int data;

	if (m_ac.IsEmpty()) return AC;
	tmp = m_ac;
	
	// 0
	data = (m_ac[0] - '0') + (m_csn[1] - '0');
	data = data % 10;
	tmp.SetAt(0, data + '0');

	// 1
	data = (m_ac[1] - '0') + (m_csn[2] - '0');
	data = data % 10;
	tmp.SetAt(1, data + '0');

	// 2
	data = (m_ac[2] - '0') + (m_csn[4] - '0');
	data = data % 10;
	tmp.SetAt(2, data + '0');

	// 3
	data = (m_ac[3] - '0') + (m_csn[0] - '0');
	data = data % 10;
	tmp.SetAt(3, data + '0');

	// 4
	data = (m_ac[4] - '0') + (m_csn[3] - '0');
	data = data % 10;
	tmp.SetAt(4, data + '0');

	// 5
	data = (m_ac[5] - '0') + (m_csn[5] - '0');
	data = data % 10;
	tmp.SetAt(5, data + '0');

	// 6
//	data = (m_ac[6] - '0') + (m_csn[2] - '0'); // 신규 식별 코드 'p' 버전
	data = (m_ac[6] - '0') + CP_VERSION_NUMBER; // 신규 식별 코드 'a' 버전
	data = data % 10;
	tmp.SetAt(6, data + '0');

	// 7
	data = (m_ac[7] - '0') + (m_csn[6] - '0');
	data = data % 10;
	tmp.SetAt(7, data + '0');

	// 8
//	data = (m_ac[8] - '0') + (m_csn[4] - '0'); // 신규 식별 코드 'n' 버전
//	data = COSPEC_PRODUCT_CODE*COSPEC_PRODUCT_CODE + (m_csn[4] - '0'); // 신규 식별 코드 'p' 버전
	data = COSPEC_PRODUCT_CODE*COSPEC_PRODUCT_CODE + (m_csn[3] - _T('0')); // 신규 식별 코드 'a' 버전   
	data = data % 10;
	tmp.SetAt(8, data + _T('0'));  

	int length = tmp.GetLength();
	AC = tmp;

	for (int i=0; i<length; i++) {
		switch (i) {
		case 3 : case 4 :
			AC.SetAt(i, GetSumChar(i, tmp, 26));
			break;
		default:
			AC.SetAt(i, GetSumChar(i, tmp, 10));
			break;
		}
	}
*/
	TCHAR pszRet[10];
	GetAuthoCode(m_csn, m_ac, pszRet);
	CString AC = pszRet;

	return AC;
}

BOOL CAuthorizationCode::IsNumber(CString str)
{
	if (str.IsEmpty()) return FALSE;

	int length = str.GetLength();
	
	for (int i=0; i<length; i++) 
		if (str[i] < _T('0') || str[i] > _T('9')) return FALSE;   

	return TRUE;
}

TCHAR CAuthorizationCode::GetSumChar(int exclude, CString str, int div) 
{
	int length = str.GetLength();
	TCHAR data=0; 

	for (int i=0; i<length; i++) {
		if (i == exclude) continue;
		data += (str[i] - _T('0'));  
	}

	data = abs(data) % div;
	switch (div) {
	case 10 : data += _T('0'); break; 
	case 26 : data += _T('A'); break; 
	}
	return data;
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
	str.Format(_T("%s"), text); 

	return str;
}

CString CAuthorizationCode::Filtering(CString str, CString filter)
{
	int length;
	if (str.GetLength() > filter.GetLength()) 
		length = filter.GetLength(); 
	else length = str.GetLength();

	int data;
	CString tmp = str;
	for (int i=0; i<length; i++) {
		data = (str[i] - _T('0')) + (filter[i] - _T('0')); 
		data = data % 10;
		tmp.SetAt(i, data+_T('0')); 
	}
	return tmp;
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

void CAuthorizationCode::SaveInfo()
{
	CString filename;
	filename = m_strCPPath + LOCK_FILE_NAME;	// cpinfo
	CFileStatus iStatus;
	CFile::GetStatus(filename, iStatus);
	m_mtime = iStatus.m_mtime;
	m_ctime = iStatus.m_ctime;

	CTime curTime = CTime::GetCurrentTime();
	if (m_FirstTime > curTime)		m_FirstTime = curTime;
	if (m_LastTime < curTime)		m_LastTime = curTime;

	filename = m_strCPPath + DATA_FILE_NAME;	// cpdata
	
	CFileStatus rStatus;
	CFile::GetStatus(filename, rStatus);	// 파일상태 유지를 위해 저장...

	fileProcess(filename); //if file is readonly, change file attribute for writing.

	TRY {    
		/*
		zewoang(9) for R14
		zewoang(9) for R15
		zewoang(9) for R16
		CTime(sizeof) for time lock
		RANDOM1(12)
		RANDOM2(12)
		RANDOM3(12)
		RANDOM4(12)
		CTime for Created time of CInfo.DLL
		CTime for Modified time of CInfo.DLL
		*/
		TCHAR SAVEDATA[2048]; 
		memset(SAVEDATA, _T('\0'), 2048); 
		int size = 9*2 + sizeof(CTime)*2 + 12*4 + sizeof(CTime)*2;
		int csize;
		CString code;

		code = Encode(m_headerAll);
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

		CFile savefile(filename, CFile::modeReadWrite);

//-- by iknow... 2005.6.28 --//	바이너리 확인후 사용할것.
		savefile.Seek(0x310, CFile::begin);
		//savefile.Seek(0x2F0, CFile::begin);
		//savefile.Seek(0x2C0, CFile::begin);
//
		savefile.Write(SAVEDATA, size);

		savefile.Close();
	} CATCH( CFileException, e) {    
		AfxGetMainWnd()->MessageBox(_T("치명적 오류 발생."), acpxProductName(), MB_ICONSTOP); 		//-- by iknow... 2007.3.13 --//
	} END_CATCH

	CFile::SetStatus(filename, rStatus);
	
}

BOOL CAuthorizationCode::LoadInfo()
{
	CString filename;
//	filename = getAppPath("CPINFO.DLL") + "cpdata.dll";
	filename = m_strCPPath + DATA_FILE_NAME;
	TRY {    
		TCHAR SAVEDATA[2048], tmp[1024]; 
		int size = 9*2 + sizeof(CTime)*2 + 12*4 + sizeof(CTime)*2;
		int csize;
		memset(SAVEDATA, _T('\0'), 2048); 

		CFile loadfile(filename, CFile::modeRead);

//-- by iknow... 2005.6.28 --//	바이너리 확인후 사용할것.
		loadfile.Seek(0x310, CFile::begin);
		//loadfile.Seek(0x2F0, CFile::begin);
		//loadfile.Seek(0x2C0, CFile::begin);
//
		loadfile.Read(SAVEDATA, size);
		loadfile.Close();
		
		csize = sizeof(TCHAR)*9; 
		memset(tmp, _T('\0'), 1024);  
		memcpy(tmp, SAVEDATA, csize);
		m_headerAll = Decode(tmp);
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
	} 
	CATCH( CFileException, e)
	{    
		AfxGetMainWnd()->MessageBox(_T("치명적 오류 발생."), acpxProductName(), MB_ICONSTOP); 		//-- by iknow... 2007.3.13 --//
		return FALSE;
	}
	END_CATCH

	return TRUE;
}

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

void CAuthorizationCode::SetAuthorize()
{
	GetApplicationCode();
	m_headerAll = GetAuthorizationCode().Right(9);
}

long CAuthorizationCode::GetPassDay()
{
	CTime curTime = CTime::GetCurrentTime();
	if (m_FirstTime > curTime)		m_FirstTime = curTime;
	if (m_LastTime < curTime)		m_LastTime = curTime;

	CTimeSpan span = m_LastTime - m_FirstTime;
	return span.GetDays();
}

// 재설치 사용 방지 장치..   Win.ini -> cpxasysz.dll 로 이전...
// 
// 0. 설치 정보를 저장하는 공간으로만 사용. 정보의 무결성이 필요치 않은 수준...
// 1. 저장방법 바이너리 한줄로 여러 프로그램을 나열....    ;로 구분...          ;
// 2. 저장소. Windows \"acpxsysz.dll" 일반 바이너리 데이터 파일..
// 3. 속성.아카이브.  날짜는 윈도우 설치일자... (윈도우즈 폴더) 구하여.. 파일 정보 추출..
// 4. 없으면. 생성..... 있으면. 사용..
// 5. //bycospec//cadpower 2006=2005.06.26;cadpower LT 2006=2005.06.26
// 6. 파일 처리 전후. 날짜를 고정 시키기 처리..


//-- by iknow... 2005.8.8 --//
//void CAuthorizationCode::EncodeString(LPTSTR pszVal, TCHAR chKey)
////void CAuthorizationCode::EncodeString(LPTSTR pszVal, int nLen, TCHAR chKey)
//{
//	int nLen = _tcslen(pszVal);		// 엔코딩 되었을경우???
//	for(int i=0;i<nLen-1;i++)
//	{		
//		pszVal[i] ^= chKey;
//	}
//}

// MBCS 로 고정...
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
//////////////////////////////////////////////////////////////////////////

bool CAuthorizationCode::UpdateDllInfo(bool bGet, LPCTSTR pszProduct, LPTSTR pszDate)  
{	
	TCHAR szBuf[3482] = {0};		// 표시 나지않을 적당한 크기로...
	TCHAR szPath[_MAX_PATH] = {0};
	TCHAR szBy[] = _T("//bycospec//");

	::GetWindowsDirectory(szPath, _MAX_PATH);	// 시스템 설치 날짜 구하기....
	CFileStatus stSys;				
	CFile::GetStatus(szPath, stSys);

//-- by iknow... 2005.8.8 --//	EncodeString. 버전으로 출시되었던 CP2006 과의 간섭을 예방...
	_tcscat(szPath, _T("\\acpxasys.dll"));
	//_tcscat(szPath, _T("\\cpxasysz.dll"));
//

	CFileStatus stDll;
	CFile::GetStatus(szPath, stDll);	// 파일상태 유지를 위해 저장...
	stDll.m_ctime = stSys.m_ctime;
	stDll.m_mtime = stSys.m_mtime;
	stDll.m_attribute = CFile::archive;

	FILE *pf = NULL;
	if (bGet)	// load...
	{
		pf = _tfopen(szPath, _T("rb"));  
		if(pf != NULL)
		{
			fread(szBuf, sizeof(szBuf), 1, pf);
//-- by iknow... 2005.8.8 --//
			DecodeStringX(szBuf, sizeof(szBuf),110);
//			EncodeString(szBuf, 110);	

			CString buf(szBuf);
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
//				int nPos1 = buf.Find(pszProduct);
				int nPos2 = buf.Find(_T('='), nPos1); 
				if (nPos2!=-1)
				{
					_tcscpy(pszDate, buf.Mid(nPos2+1, 10));		//cadpower 2006=2005.06.26
					fclose(pf);
					CFile::SetStatus(szPath, stDll);
					return true;
				}
			}
			CFile::SetStatus(szPath, stDll);
			fclose(pf);
		}
	}
	else	// save...
	{
		CFileFind ff;
		if ( ff.FindFile(szPath) )	// 추가...
		{
			pf = _tfopen(szPath, _T("r+b")); 
			if(pf != NULL)
			{
				fread(szBuf, sizeof(szBuf), 1, pf);

//-- by iknow... 2005.8.8 --//
				DecodeStringX(szBuf, sizeof(szBuf), 110);
//				EncodeString(szBuf, 110);

				CString buf(szBuf);
				buf.TrimRight();
				buf = buf +  _T(";") + pszProduct + _T("=") + pszDate;
				_tcscpy(szBuf, buf);

//-- by iknow... 2005.8.8 --//
				EncodeStringX(szBuf, sizeof(szBuf), 110);
//				EncodeString(szBuf, 110);

				fseek(pf, 0, SEEK_SET);
				fwrite(szBuf, sizeof(szBuf)+1, 1, pf);
				fclose(pf);
				CFile::SetStatus(szPath, stDll);
				return true;
			}
		}
		else	// 생성...
		{
			pf = _tfopen(szPath, _T("wb")); 
			if(pf != NULL)
			{
				_stprintf(szBuf, _T("%s%s=%s"), szBy, pszProduct, pszDate);

//-- by iknow... 2005.8.8 --//
				EncodeStringX(szBuf, sizeof(szBuf), 110);
//				EncodeString(szBuf, 110);

				fwrite(szBuf, sizeof(szBuf)+1, 1, pf);
				fclose(pf);
				CFile::SetStatus(szPath, stDll);
				return true;
			}
		}
	}
	return false;
}

long CAuthorizationCode::GetOtherPassDay()
{
	CTime current = CTime::GetCurrentTime();

	//-- by iknow... 2007.3.12 --// 문자열 처리 제외..
	CString product = acpxProductName();
	//CString product = acpxRegProductName();

	CString strDate(_T(""));
	UpdateDllInfo(true, product, strDate.GetBuffer(32));	// 정보를 읽어와서..
	strDate.ReleaseBuffer();
	if (strDate.IsEmpty())
	{
//-- by iknow... 2005.8.20 --//  날짜가 파일 생성일로 기록 되어 사용기간 문제 발생.   oops......		
		if ( !UpdateDllInfo(false, product, (m_FirstTime.Format(_T("%Y.%m.%d"))).GetBuffer(0) ) ) 
//		if ( !UpdateDllInfo(false, product, (m_ctime.Format("%Y.%m.%d")).GetBuffer(0) ) )

		{
			AfxMessageBox(_T("Lock Information Handling Error!!")); 
			return -1;
		}
		else
			return 0;
	}
	else // 있으면 분석..
	{
		int baseyear = min(_ttoi(strDate.Left(4)), current.GetYear()); 
		int year = _ttoi(strDate.Left(4)); 
		int month = _ttoi(strDate.Mid(5, 2)); 
		int day = _ttoi(strDate.Right(2)); 

		long date1 = getPassDay(year, month, day, baseyear);
		long date2 = getPassDay(current.GetYear(), current.GetMonth(), current.GetDay(), baseyear);

		return date2-date1;
	}
	return -1;
}

long CAuthorizationCode::GetINIPassDay()
{
	// 'Win.ini'에 설치일 정보를 기록하여, 설치제거 후 재설치해도 실행이 안되도록 한다.
	TCHAR tmp[20] = {0}; 
	CTime current = CTime::GetCurrentTime();

	//-- by iknow... 2007.3.12 --// 문자열 처리 제외..
	CString product = acpxProductName();
	//CString product = acpxRegProductName();

	::GetProfileString(_T("COSPEC"), product, _T("none"), tmp, 20); 
	CString temp = tmp; // 왜 이런 짓을 했냐구? temp.GetBuffer(20)로 받으니까 CString 함수들이 안먹드라구...
	if (temp==_T("none")) {  
		if (!::WriteProfileString(_T("COSPEC"), product, m_ctime.Format(_T("%Y.%m.%d")))) { 
			AfxMessageBox(_T("Lock Information Handling Error!!")); 
		//	temp.ReleaseBuffer();
			return -1;
		}
		else return 0;
	}
	else {
		int baseyear = min(_ttoi(temp.Left(4)), current.GetYear()); 
		int year = _ttoi(temp.Left(4)); 
		int month = _ttoi(temp.Mid(5, 2)); 
		int day = _ttoi(temp.Right(2)); 

		long date1 = getPassDay(year, month, day, baseyear);
		long date2 = getPassDay(current.GetYear(), current.GetMonth(), current.GetDay(), baseyear);

		return date2-date1;
	}
//	temp.ReleaseBuffer();
	return -1;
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
	CString filename;
	filename = m_strCPPath + DATA_FILE_NAME;
	CFileFind ff;

	if (ff.FindFile(filename) == 0)
		return -1;

	if (!LoadInfo())
		return -2;

	if (m_headerAll.IsEmpty())
		return 0;

	if (!IsNumber(random1) || !IsNumber(random2) || !IsNumber(random3) || !IsNumber(random4))
		return -2;

	CFileStatus rStatus;
	filename = m_strCPPath + LOCK_FILE_NAME;
	
	// 날짜 비교...
	CFile::GetStatus(filename, rStatus);
	if (memcmp((void *)&(rStatus.m_ctime), (void*)&m_ctime, sizeof(CTime)) != 0 ||
		memcmp((void *)&(rStatus.m_mtime), (void*)&m_mtime, sizeof(CTime)) != 0)
		return -3;

	return 1;
}

BOOL CAuthorizationCode::IsAuthorize()
{
	CString code = GetAuthorizationCode();
	if (m_headerAll.CompareNoCase(code) == 0)
		return TRUE;
	return FALSE;
}

void CAuthorizationCode::Initialize()
{
	m_headerAll = _T("z6w8on!kw");
	m_FirstTime = m_LastTime = CTime::GetCurrentTime();
	MakeRandomNumber();
}

