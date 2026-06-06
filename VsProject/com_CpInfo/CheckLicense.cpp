#include "stdafx.h"
#include "Encode.h"
#include "CheckLicense.h"



BOOL UpdateLicenseFile()
{
	CString strFile = acpxLocation() + _T("\\") + STRING_LICENSE_FILE;
	FILE *fp = NULL;
	fp = _tfopen(strFile, _T("rt"));
	if (fp==NULL)	return FALSE;
	if (feof(fp))
	{
		fclose(fp);
		return FALSE;
	}

	char szLine[1025] = {0};	// 라이센스 파일은 아스키로 저장...
	fgets(szLine, 1025, fp);
	fclose(fp);

	CString strBuf(_T(""));
	BOOL bOk = DecodeString(CA2T(szLine), strBuf.GetBuffer(1025), STRING_ENCODE_KEY, 512);
	strBuf.ReleaseBuffer();
	if (!bOk || strBuf.IsEmpty())		return FALSE;

	// 라이센스 파일에 저장된 기본 정보 구하기...
	CString strAppName, strAuthoUrl, strCompany, strDepartment, strUserName, strCreateTime, strExpireTime;
	CToken tok(strBuf, _T("|"));
	TSTDSTRING token;
	for (int i=0;tok.Next(token);i++)
	{
		CString strTmp = token.c_str();
		if (strTmp.IsEmpty())	continue;
		if (strAppName.IsEmpty() && strTmp.Find(STRING_APPNAME_TAG)==0)
			strAppName = strTmp.Mid(_tcslen(STRING_APPNAME_TAG)+1);
		else if (strCompany.IsEmpty() && strTmp.Find(STRING_COMPANY_TAG)==0)
			strCompany = strTmp.Mid(_tcslen(STRING_COMPANY_TAG)+1);
		else if (strDepartment.IsEmpty() && strTmp.Find(STRING_DEPARTMENT_TAG)==0)
			strDepartment = strTmp.Mid(_tcslen(STRING_DEPARTMENT_TAG)+1);
		else if (strUserName.IsEmpty() && strTmp.Find(STRING_USERNAME_TAG)==0)
			strUserName = strTmp.Mid(_tcslen(STRING_USERNAME_TAG)+1);
		else if (strAuthoUrl.IsEmpty() && strTmp.Find(STRING_AUTHOURL_TAG)==0)
			strAuthoUrl = strTmp.Mid(_tcslen(STRING_AUTHOURL_TAG)+1);
		else if (strCreateTime.IsEmpty() && strTmp.Find(STRING_CREATETIME_TAG)==0)
			strCreateTime = strTmp.Mid(_tcslen(STRING_CREATETIME_TAG)+1);
		else if (strExpireTime.IsEmpty() && strTmp.Find(STRING_EXPIRETIME_TAG)==0)
			strExpireTime = strTmp.Mid(_tcslen(STRING_EXPIRETIME_TAG)+1);
		//else if (strUpdateTime.IsEmpty() && strTmp.Find(STRING_UPDATETIME_TAG)==0)
		//	strUpdateTime = strTmp.Mid(_tcslen(STRING_UPDATETIME_TAG)+1);
	}

	CTime tCur = CTime::GetCurrentTime();
	CString strCurrentTime;
	strCurrentTime.Format(_T("%04d%02d%02d%02d%02d"), tCur.GetYear(), tCur.GetMonth(), tCur.GetDay(), tCur.GetHour(), tCur.GetMinute());

	// 무조건 날짜 갱신.....  
	{
		CString strTmp(_T(""));
		strTmp.Format(_T("%s=%s|%s=%s|%s=%s|%s=%s|%s=%s|%s=%s|%s=%s|%s=%s|"), 
			STRING_APPNAME_TAG, STRING_PRODUCT_NAME, 
			STRING_COMPANY_TAG, strCompany,
			STRING_DEPARTMENT_TAG, strDepartment,
			STRING_USERNAME_TAG, strUserName, 
			STRING_AUTHOURL_TAG, strAuthoUrl,			
			STRING_EXPIRETIME_TAG, strExpireTime, 
			STRING_CREATETIME_TAG, strCreateTime,
			STRING_UPDATETIME_TAG, strCurrentTime );

		CString strBuf(_T(""));
		BOOL bOk = EncodeString(strTmp, strBuf.GetBuffer(1025), STRING_ENCODE_KEY, 512);
		strBuf.ReleaseBuffer();
		if (!bOk || strBuf.IsEmpty())		return FALSE;

		fp = _tfopen(strFile, _T("wt"));
		if (fp==NULL)					return FALSE;
		fprintf(fp, CT2A(strBuf));
		fclose(fp);
	}

	CTimeSpan tsSpan(0, 0, NUM_MIN_CHECK_INTERVAL*6, 0);
	CTime tChk = tCur + tsSpan;
	CString strTime;
	strTime.Format(_T("%04d%02d%02d%02d%02d"), tChk.GetYear(), tChk.GetMonth(), tChk.GetDay(), tChk.GetHour(), tChk.GetMinute());
	// 사용불가시나, 잔여시간 60분이내이면, 재전송....   , 
	if (!CheckLicenseFile() || strTime > strExpireTime)
	{
		// 라이센스 갱신을 위한 정보 전송때는 레지스트리에 등록된 정보 사용..
		CString strRegCompany, strRegDepartment, strRegUserName;
		RegKey rKey(acpxProductKey(), HKEY_LOCAL_MACHINE);
		strRegCompany = rKey.GetString(STRING_COMPANY_TAG);
		strRegDepartment = rKey.GetString(STRING_DEPARTMENT_TAG);
		strRegUserName = rKey.GetString(STRING_USERNAME_TAG);

		// 체크된것 일 경우.. 전송받은것으로 대체...
		CString strData(_T(""));
		strData.Format(_T("%s=%s&%s=%s&%s=%s&%s=%s"), 
			STRING_COMPANY_TAG, strRegCompany, 
			STRING_DEPARTMENT_TAG, strRegDepartment, 
			STRING_USERNAME_TAG, strRegUserName, 
			STRING_SYSTEMTIME_TAG, strCurrentTime);

		CString strResult;
		HttpFormSender sender(strAuthoUrl);
		DWORD ret = sender.sendForm(strData, strResult);
		if(ret<200 || ret>299)			return FALSE;
		if (strResult.IsEmpty())		return FALSE;
		if (strResult[0]==_T('#'))		
		{
			AfxMessageBox(strResult.Mid(1));
			return FALSE;		// 에러 메시지 일경우...
		}

		// 파일에 정보 쓰기...
		fp = _tfopen(strFile, _T("wt"));
		if (fp==NULL)					return FALSE;
		fprintf(fp, CT2A(strResult));
		fclose(fp);
	}	

	return TRUE;
}

BOOL CheckLicenseFile()
{
	CString strFile = acpxLocation() + _T("\\") + STRING_LICENSE_FILE;
	FILE *fp = _tfopen(strFile, _T("rt"));
	if (fp==NULL)	return FALSE;
	if (feof(fp))
	{
		fclose(fp);
		return FALSE;
	}

	char szLine[1025] = {0};	// 라이센스 파일은 아스키로 저장...
	fgets(szLine, 1025, fp);
	fclose(fp);

	CString strBuf(_T(""));
	BOOL bOk = DecodeString(CA2T(szLine), strBuf.GetBuffer(1025), STRING_ENCODE_KEY, 512);
	strBuf.ReleaseBuffer();

	if (!bOk || strBuf.IsEmpty())	return FALSE;

	CString strAppName, strCompany, strDepartment, strUserName, strCreateTime, strExpireTime, strUpdateTime;
	CToken tok(strBuf, _T("|"));
	TSTDSTRING token;
	for (int i=0;tok.Next(token);i++)
	{
		CString strTmp = token.c_str();
		if (strTmp.IsEmpty())		continue;
		if (strAppName.IsEmpty() && strTmp.Find(STRING_APPNAME_TAG)==0)
			strAppName = strTmp.Mid(_tcslen(STRING_APPNAME_TAG)+1);
		else if (strCompany.IsEmpty() && strTmp.Find(STRING_COMPANY_TAG)==0)
			strCompany = strTmp.Mid(_tcslen(STRING_COMPANY_TAG)+1);
		else if (strDepartment.IsEmpty() && strTmp.Find(STRING_DEPARTMENT_TAG)==0)
			strDepartment = strTmp.Mid(_tcslen(STRING_DEPARTMENT_TAG)+1);
		else if (strUserName.IsEmpty() && strTmp.Find(STRING_USERNAME_TAG)==0)
			strUserName = strTmp.Mid(_tcslen(STRING_USERNAME_TAG)+1);
		//else if (strAuthoUrl.IsEmpty() && strTmp.Find(STRING_AUTHOURL_TAG)==0)
		//	strAuthoUrl = strTmp.Mid(_tcslen(STRING_AUTHOURL_TAG)+1);
		else if (strCreateTime.IsEmpty() && strTmp.Find(STRING_CREATETIME_TAG)==0)
			strCreateTime = strTmp.Mid(_tcslen(STRING_CREATETIME_TAG)+1);
		else if (strExpireTime.IsEmpty() && strTmp.Find(STRING_EXPIRETIME_TAG)==0)
			strExpireTime = strTmp.Mid(_tcslen(STRING_EXPIRETIME_TAG)+1);
		else if (strUpdateTime.IsEmpty() && strTmp.Find(STRING_UPDATETIME_TAG)==0)
			strUpdateTime = strTmp.Mid(_tcslen(STRING_UPDATETIME_TAG)+1);
	}

	if (strAppName.CompareNoCase(acpxProductName())!=0)		return FALSE;

	CString strRegCompany, strRegDepartment, strRegUserName;
	RegKey rKey(acpxProductKey(), HKEY_LOCAL_MACHINE);
	strRegCompany = rKey.GetString(STRING_COMPANY_TAG);
	strRegDepartment = rKey.GetString(STRING_DEPARTMENT_TAG);
	strRegUserName = rKey.GetString(STRING_USERNAME_TAG);

	if (strCompany.CompareNoCase(strRegCompany)!=0)			return FALSE;
	if (strDepartment.CompareNoCase(strRegDepartment)!=0)	return FALSE;
	if (strUserName.CompareNoCase(strRegUserName)!=0)		return FALSE;

	CTime tCur = CTime::GetCurrentTime();
	CString strCurrentTime;
	strCurrentTime.Format(_T("%04d%02d%02d%02d%02d"), tCur.GetYear(), tCur.GetMonth(), tCur.GetDay(), tCur.GetHour(), tCur.GetMinute());

	// 최소 30분 간 체크가 안됀 경우..
	CTimeSpan tsSpan(0, 0, NUM_MIN_CHECK_INTERVAL*3, 0);
	CTime tChk = tCur - tsSpan;
	CString strChkTime;
	strChkTime.Format(_T("%04d%02d%02d%02d%02d"), tChk.GetYear(), tChk.GetMonth(), tChk.GetDay(), tChk.GetHour(), tChk.GetMinute());
	if (strChkTime > strUpdateTime)			return FALSE;

	// 날짜 되돌림...
	if (strCreateTime > strCurrentTime)		return FALSE;

	// 사용기간 만료..
	if (strCurrentTime > strExpireTime)		return FALSE;

	return TRUE;
}

//-- by iknow... 2007.3.8 --//
CString GetLicenseText()
{
	CString strBuf(_T(""));
	CString strFile = acpxLocation() + _T("\\") + STRING_LICENSE_FILE;
	FILE *fp = _tfopen(strFile, _T("rt"));
	if (fp==NULL)	return strBuf;
	if (feof(fp))
	{
		fclose(fp);
		return strBuf;
	}

	char szLine[1025] = {0};	// 라이센스 파일은 아스키로 저장...
	fgets(szLine, 1025, fp);
	fclose(fp);

	BOOL bOk = DecodeString(CA2T(szLine), strBuf.GetBuffer(1025), STRING_ENCODE_KEY, 512);
	strBuf.ReleaseBuffer();

	if (!bOk)	
		strBuf.Empty();

	return strBuf;
}