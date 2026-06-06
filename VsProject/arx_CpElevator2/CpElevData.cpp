#include "stdafx.h"		//-- by iknow... 2004.01.28 --//
#include "CpElevData.h"


CpElevInfo::~CpElevInfo()
{
	ResetData();
}

void CpElevInfo::ResetData()
{
	POSITION pos;

	pos=m_elevList.GetHeadPosition();
	while(pos){
		CpElevData* pData=(CpElevData*)m_elevList.GetNext(pos);
		if(pData!=NULL)	delete pData;		
	}
	m_elevList.RemoveAll();	
}

BOOL CpElevInfo::ReadData(CString strFileName)
{
	FILE *fp;
	CString strLine;
	
	ResetData();

	if((fp=_tfopen((LPCTSTR)strFileName,_T("rt")))==NULL){	
        AfxMessageBox(_T("파일을 열수 없습니다!"));	
		return FALSE;
    }
	
	ReadLine(strLine,fp);
	ReadLine(strLine,fp);
	GetStartEndNum(strLine);

	ReadLine(strLine,fp);
	ReadLine(strLine,fp);
	m_nType=_ttoi((LPCTSTR)strLine);	

	ReadLine(strLine,fp);
	
	for(;;){
		if(feof(fp))break;
		if(!ReadLine(strLine,fp)) break;

		CpElevData* pData;
		pData=GetElevData(strLine);
		if(pData!=NULL)	m_elevList.AddTail(pData);

	}	

	fclose(fp);
	return TRUE;

}

//-- by iknow... 2006.5.23 --// data 파일은 아스키로 유지...  추후 변경할것...
BOOL CpElevInfo::ReadLine(CString& strLine,FILE* fp)
{
	TCHAR buffer[500];	

	if(_fgetts(buffer,500,fp)==NULL) return FALSE;	
	strLine = buffer;	

	StrTrim(strLine);

	return TRUE;
}

void CpElevInfo::StrTrim(CString & strTemp)
{
	strTemp.TrimLeft();
	strTemp.TrimRight();
}

void CpElevInfo::GetStartEndNum(CString strLine)
{
	CTokenizer tok(strLine, _T(","));	
	CString cs;

	tok.Next(cs);
	m_nStartNum=_ttoi((LPCTSTR)cs);	

	tok.Next(cs);
	m_nEndNum=_ttoi((LPCTSTR)cs);	

}

CpElevData* CpElevInfo::GetElevData(CString strLine)
{
	CTokenizer tok(strLine, _T(" \t"));	
	CString cs;

	CpElevData* pData=new CpElevData;
	tok.Next(cs);
	pData->m_strSpeed=cs;

	tok.Next(cs);
	pData->m_strMan=cs;

	tok.Next(cs);
	pData->m_strKg=cs;

	tok.Next(cs);
	pData->m_strWidth=cs;

	tok.Next(cs);
	pData->m_strInSize=cs;

	tok.Next(cs);
	pData->m_strOffset=cs;
	
	int i=0;
	while(tok.Next(cs)){
		pData->m_strOutSize[i++]=cs;
	}
	
	return pData;	
}