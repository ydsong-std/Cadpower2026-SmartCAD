#include "stdafx.h"
#include "LibData.h"


////////////////////////////////////////////////////////////////////

LibData& LibData::operator=(const LibData& copyFrom)
{
	m_strCode = copyFrom.m_strCode;
	m_strMaker = copyFrom.m_strMaker;
	m_strCapa = copyFrom.m_strCapa;
	m_strSize = copyFrom.m_strSize;
	m_strModel = copyFrom.m_strModel;
	m_strType = copyFrom.m_strType;
	m_strFile = copyFrom.m_strFile;
	return *this;
}

////////////////////////////////////////////////////////////////////

LibInfo::~LibInfo()
{
	ResetData();
}

void LibInfo::ResetData()
{
	POSITION pos;

	pos=m_LibList.GetHeadPosition();
	while(pos){
		LibData* pData=(LibData*)m_LibList.GetNext(pos);
		if(pData!=NULL)	delete pData;		
	}
	m_LibList.RemoveAll();	
}

BOOL LibInfo::ReadData(CString strFileName)
{
	FILE *fp;
	CString strLine;
	
	ResetData();

	if((fp=_tfopen((LPCTSTR)strFileName,_T("rt")))==NULL){	
        AfxMessageBox(_T("파일을 열수 없습니다!"));	
		return FALSE;
    }

	ReadLine(strLine,fp);
	
	for(;;){
		if(feof(fp))break;
		if(!ReadLine(strLine,fp)) break;

		LibData* pData;
		pData=GetLibData(strLine);
		if(pData!=NULL)	m_LibList.AddTail(pData);

	}

	fclose(fp);
	return TRUE;
}

BOOL LibInfo::WriteData(CString strFileName)
{
	FILE *fp;
	CString strLine;
	
	if((fp=_tfopen((LPCTSTR)strFileName,_T("wt")))==NULL){	
        AfxMessageBox(_T("파일을 열수 없습니다!"));	
		return FALSE;
    }
// 코맨트 줄..
	WriteLine(_T(";코드	메이커	용량	크기		모델명		형태		파일명(이미지파일명)\r\n"), fp);	

	POSITION pos=m_LibList.GetHeadPosition();
	while(pos){
		LibData* pData=(LibData*)m_LibList.GetNext(pos);
		if(pData!=NULL){
			CString strLine;
			strLine += pData->m_strCode;
			strLine += _T("\t");
			strLine += pData->m_strMaker;
			strLine += _T("\t");
			strLine += pData->m_strCapa;
			strLine += _T("\t");
			strLine += pData->m_strSize;
			strLine += _T("\t");
			strLine += pData->m_strModel;
			strLine += _T("\t");
			strLine += pData->m_strType;
			strLine += _T("\t");
			strLine += pData->m_strFile;
			strLine += _T("\r\n");
			if(!WriteLine(strLine, fp))	break;
		}
	}
	fclose(fp);
	return TRUE;
}

BOOL LibInfo::ReadLine(CString& strLine,FILE* fp)
{
	TCHAR buffer[500];	

	if(_fgetts(buffer,500,fp)==NULL) return FALSE;	
	strLine = buffer;		// x64...

	StrTrim(strLine);

	return TRUE;
}

BOOL LibInfo::WriteLine(const CString& strLine, FILE* fp)
{
	if (strLine.IsEmpty())	return FALSE;
	_fputts(strLine, fp);	
	return TRUE;
}

void LibInfo::StrTrim(CString & strTemp)
{
	strTemp.TrimLeft();
	strTemp.TrimRight();
}

void LibInfo::GetStartEndNum(CString strLine)
{
	CTokenizer tok(strLine, _T(","));	
	CString cs;

	tok.Next(cs);
	m_nStartNum=_ttoi((LPCTSTR)cs);	

	tok.Next(cs);
	m_nEndNum=_ttoi((LPCTSTR)cs);	

}

LibData* LibInfo::GetLibData(CString strLine)
{
	CTokenizer tok(strLine, _T(" \t"));	
	CString cs;

	LibData* pData=new LibData;
	tok.Next(cs);
	pData->m_strCode=cs;

	tok.Next(cs);
	pData->m_strMaker=cs;

	tok.Next(cs);
	pData->m_strCapa=cs;

	tok.Next(cs);
	pData->m_strSize=cs;

	tok.Next(cs);
	pData->m_strModel=cs;

	tok.Next(cs);
	pData->m_strType=cs;

	tok.Next(cs);
	pData->m_strFile=cs;
	
	return pData;	
}
