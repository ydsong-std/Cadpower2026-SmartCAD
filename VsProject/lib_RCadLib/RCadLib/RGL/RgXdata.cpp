#include "stdafx.h"
#include "RgXdata.h"



RgXdata::RgXdata(AcDbObjectId objId,CString strAppName,bool bWrite)
{
	m_pObj=NULL;
	m_pLast=NULL;
	m_xData=NULL;	

	m_strAppName = strAppName;
	m_objId=objId;

	m_bWriteMode = bWrite;

	Open();
}

RgXdata::RgXdata(AcDbObject* pObj,CString strAppName,bool bWrite)
{
	m_pObj=pObj;
	m_pLast=NULL;
	m_xData=NULL;	
	m_objId = AcDbObjectId::kNull;

	m_strAppName = strAppName;	
	m_bWriteMode = bWrite;

	Open();
}

RgXdata::~RgXdata()
{
	Close();
}

void RgXdata::SetAppName(CString appName)
{
	m_strAppName.Format(_T("%s"),appName);
}

void RgXdata::SetObjectId(AcDbObjectId objId)
{
	m_objId=objId;
}

bool RgXdata::Open()
{	
	if(!m_objId.isNull())
	{
		if(acdbOpenObject(m_pObj, m_objId,m_bWriteMode?AcDb::kForWrite:AcDb::kForRead)!=Acad::eOk)
		{
			return false;
		}
	}	
	
	if(m_pObj==NULL) return false;

	m_xData = m_pObj->xData((LPCTSTR)m_strAppName);

	if (m_xData != NULL)
	{   
		m_pLast = GetLast();			

	} else {        
		ads_regapp((LPCTSTR)m_strAppName);

		m_xData = ads_newrb(AcDb::kDxfRegAppName);
		m_pLast = m_xData;			

		const size_t nSize = _tcslen((LPCTSTR)m_strAppName) + 1;

		m_pLast->resval.rstring	= (TCHAR*) malloc(nSize * sizeof(TCHAR));
		_tcscpy_s(m_pLast->resval.rstring, nSize, m_strAppName);
		
	}
	return true;
}

void RgXdata::Close()
{	
	if(m_pObj!=NULL){
		
		if(m_bWriteMode)
		{
			m_pObj->upgradeOpen();
			m_pObj->setXData(m_xData);        			
		}		
		acutRelRb(m_xData);
	}	

	if(!m_objId.isNull())
	{
		if(m_pObj!=NULL) m_pObj->close();
	}


	m_pObj=NULL;
	m_xData=NULL;
	m_pLast=NULL;
	m_objId = AcDbObjectId::kNull;
}




struct resbuf* RgXdata::NewResbuf(LPCTSTR lpszVal)
{
	struct resbuf *pTemp;	

	const size_t nSize = _tcslen(lpszVal) + 1;

	pTemp = ads_newrb(AcDb::kDxfXdAsciiString);   

	pTemp->resval.rstring = (TCHAR*) malloc(nSize * sizeof(TCHAR));
	memset(pTemp->resval.rstring,0x0,nSize * sizeof(TCHAR));

	_tcscpy_s(pTemp->resval.rstring, nSize,lpszVal);

	return pTemp;
}

struct resbuf* RgXdata::NewResbuf(double resVal)
{	
	struct resbuf *pTemp;	

	pTemp=ads_newrb(AcDb::kDxfXdReal);    
	pTemp->resval.rreal=resVal;

	return pTemp;
}

struct resbuf* RgXdata::NewResbuf(int resVal)
{
	struct resbuf *pTemp;	

	pTemp=ads_newrb(AcDb::kDxfXdInteger32);    
	pTemp->resval.rlong = resVal;

	return pTemp;
}

struct resbuf* RgXdata::NewResbuf(const AcGePoint3d& pt)
{
	struct resbuf *pTemp;	

	pTemp= ads_newrb(AcDb::kDxfXdXCoord);    
	pTemp->resval.rpoint[0]=pt.x;
	pTemp->resval.rpoint[1]=pt.y;
	pTemp->resval.rpoint[2]=pt.z;

	return pTemp;
}


struct resbuf* RgXdata::NewResbuf(const AcGeVector3d& vec)
{
	struct resbuf *pTemp;	

	pTemp= ads_newrb(AcDb::kDxfXdXCoord);    
	pTemp->resval.rpoint[0]=vec.x;
	pTemp->resval.rpoint[1]=vec.y;
	pTemp->resval.rpoint[2]=vec.z;

	return pTemp;
}


struct resbuf* RgXdata::NewResbuf(bool resVal)
{
	struct resbuf *pTemp;	

	pTemp=ads_newrb(AcDb::kDxfXdInteger16);    
	pTemp->resval.rint= resVal?1:0;

	return pTemp;
}
//<---
struct resbuf* RgXdata::NewInt16Resbuf(int resVal)
{
	struct resbuf *pTemp;	

	pTemp=ads_newrb(AcDb::kDxfXdInteger16);
	pTemp->resval.rint = resVal;

	return pTemp;
}
//--->
bool RgXdata::SetResVal(struct resbuf *pBuf,LPCTSTR lpszVal)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdAsciiString) return false;

	if(pBuf->resval.rstring!=NULL) 
	{
		free(pBuf->resval.rstring);
	}

	const size_t nSize = _tcslen(lpszVal) + 1;
	pBuf->resval.rstring = (TCHAR*) malloc(nSize * sizeof(TCHAR));
	memset(pBuf->resval.rstring,0x0,nSize * sizeof(TCHAR));

	_tcscpy_s(pBuf->resval.rstring, nSize,lpszVal);

	return true;
}

bool RgXdata::SetResVal(struct resbuf *pBuf,int val)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdInteger32) return false;
	
	pBuf->resval.rlong = val;
	
	return true;
}

bool RgXdata::SetResVal(struct resbuf *pBuf,double val)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdReal) return false;

	pBuf->resval.rreal = val;

	return true;
}

bool RgXdata::SetResVal(struct resbuf *pBuf,const AcGePoint3d& pt)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdXCoord) return false;
	
	pBuf->resval.rpoint[0]=pt.x;
	pBuf->resval.rpoint[1]=pt.y;
	pBuf->resval.rpoint[2]=pt.z;

	return true;
}

bool RgXdata::SetResVal(struct resbuf *pBuf,const AcGeVector3d& vec)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdXCoord) return false;

	pBuf->resval.rpoint[0]=vec.x;
	pBuf->resval.rpoint[1]=vec.y;
	pBuf->resval.rpoint[2]=vec.z;

	return true;
}


bool RgXdata::SetResVal(struct resbuf *pBuf,bool bValue)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdInteger16) return false;

	pBuf->resval.rint = bValue?1:0;
	
	return true;
}


//---------------
bool RgXdata::GetResVal(struct resbuf *pBuf,CString& strValue)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdAsciiString) return false;

	strValue.Format(_T("%s"), pBuf->resval.rstring);

	return true;
}

bool RgXdata::GetResVal(struct resbuf *pBuf,int& val)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdInteger32) return false;

	val = pBuf->resval.rlong;

	return true;
}

bool RgXdata::GetResVal(struct resbuf *pBuf,double& val)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdReal) return false;

	val = pBuf->resval.rreal;

	return true;
}

bool RgXdata::GetResVal(struct resbuf *pBuf,AcGePoint3d& pt)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdXCoord) return false;

	pt.x = pBuf->resval.rpoint[0];
	pt.y = pBuf->resval.rpoint[1];
	pt.z = pBuf->resval.rpoint[2];

	return true;
}

bool RgXdata::GetResVal(struct resbuf *pBuf,AcGeVector3d& vec)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdXCoord) return false;

	vec.x = pBuf->resval.rpoint[0];
	vec.y = pBuf->resval.rpoint[1];
	vec.z = pBuf->resval.rpoint[2];

	return true;
}

bool RgXdata::GetResVal(struct resbuf *pBuf,bool& bValue)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdInteger16) return false;

	bValue = pBuf->resval.rint==1?true:false;

	return true;
}
//<---[20120409]JGK_적법성 검토 전용 Get,Set ResVal 함수
bool RgXdata::SetLegalityResVal(struct resbuf *pBuf,int nVal)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdInteger16) return false;

	pBuf->resval.rint = nVal;

	return true;
}

bool RgXdata::SetLegalityResVal(struct resbuf *pBuf,LPCTSTR lpszVal)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdAsciiString) return false;

	if(pBuf->resval.rstring!=NULL) 
	{
		free(pBuf->resval.rstring);
	}

	const size_t nSize = _tcslen(lpszVal) + 1;
	pBuf->resval.rstring = (TCHAR*) malloc(nSize * sizeof(TCHAR));
	memset(pBuf->resval.rstring,0x0,nSize * sizeof(TCHAR));

	_tcscpy_s(pBuf->resval.rstring, nSize,lpszVal);

	return true;
}

bool RgXdata::GetLegalityResVal(struct resbuf *pBuf,int& nVal)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdInteger16) return false;

	nVal = pBuf->resval.rint;

	return true;
}

bool RgXdata::GetLegalityResVal(struct resbuf *pBuf,CString& val)
{
	if(pBuf==NULL) return false;
	if(pBuf->restype!=AcDb::kDxfXdAsciiString) return false;

	val = pBuf->resval.rstring;

	return true;
}
//--->
void RgXdata::AddXData(struct resbuf *pName,struct resbuf *pValue)
{
	AddTail(pName);
	AddTail(pValue);
}

void RgXdata::AddTail(struct resbuf *pBuf)
{
	m_pLast->rbnext= pBuf;
	m_pLast = pBuf;
}

struct resbuf * RgXdata::FindXData(CString strName)
{
	if (m_xData == NULL) return NULL;

	struct resbuf *pTemp;	
	int nCount=0;

	pTemp=m_xData;
	while(pTemp!=NULL)
	{				
		if(pTemp->restype!=AcDb::kDxfRegAppName) 
		{
			if(nCount%2==0)
			{
				if(pTemp->restype==AcDb::kDxfXdAsciiString)
				{
					CString strTemp(pTemp->resval.rstring);

					if(strTemp.CompareNoCase(strName)==0)
					{
						return pTemp->rbnext;					
					}				
				}			
			}
			nCount++;
		}
		pTemp=pTemp->rbnext;		
	}			
	
	return NULL;
}

struct resbuf * RgXdata::FindXData(int nName)
{
	if (m_xData == NULL) return NULL;

	struct resbuf *pTemp;
	int nCount=0;

	pTemp=m_xData;
	while(pTemp!=NULL)
	{				
		if(pTemp->restype!=AcDb::kDxfRegAppName) 
		{
			if(nCount%2==0)
			{
				if(pTemp->restype==AcDb::kDxfXdInteger16)
				{
					int nTemp = pTemp->resval.rint;

					if(nTemp == nName)
					{
						return pTemp->rbnext;					
					}				
				}			
			}
			nCount++;
		}
		pTemp=pTemp->rbnext;		
	}			
	return NULL;
}



bool RgXdata::IsExistXdata()
{
	if(m_xData==m_pLast) return false;

	return true;
}


bool RgXdata::IsExistField(CString strName)
{
	if(m_xData==NULL || m_pLast==NULL) return false;    

	struct resbuf *pVal = FindXData(strName);

	if(pVal!=NULL)
	{
		return true;
	}

	return false;
}

bool RgXdata::SetData(CString strName,int val)
{		
	if(m_xData==NULL || m_pLast==NULL) return false;    

	struct resbuf *pVal = FindXData(strName);

	if(pVal!=NULL)
	{
		return SetResVal(pVal,val);
	}
	else
	{
		AddXData(NewResbuf(strName),NewResbuf(val));	
	}

	return true;
}

bool RgXdata::SetData(CString strName, double val)
{
	if(m_xData==NULL || m_pLast==NULL) return false;    

	struct resbuf *pVal = FindXData(strName);

	if(pVal!=NULL)
	{
		return SetResVal(pVal,val);
	}
	else
	{
		AddXData(NewResbuf(strName),NewResbuf(val));	
	}

	return true;
}

bool RgXdata::SetData(CString strName, LPCTSTR lpszValue)
{

	if(m_xData==NULL || m_pLast==NULL) return false;    

	struct resbuf *pVal = FindXData(strName);

	if(pVal!=NULL)
	{
		return SetResVal(pVal,lpszValue);
	}
	else
	{
		AddXData(NewResbuf(strName),NewResbuf(lpszValue));	
	}

	return true;
}

bool RgXdata::SetData(CString strName, bool bValue)
{

	if(m_xData==NULL || m_pLast==NULL) return false;    

	struct resbuf *pVal = FindXData(strName);

	if(pVal!=NULL)
	{
		return SetResVal(pVal,bValue);
	}
	else
	{
		AddXData(NewResbuf(strName),NewResbuf(bValue));	
	}

	return true;
}

bool RgXdata::SetData(CString strName, const AcGePoint3d& pt)
{
	if(m_xData==NULL || m_pLast==NULL) return false;    

	struct resbuf *pVal = FindXData(strName);

	if(pVal!=NULL)
	{
		return SetResVal(pVal,pt);
	}
	else
	{
		AddXData(NewResbuf(strName),NewResbuf(pt));	
	}

	return true;
}

bool RgXdata::SetData(CString strName, const AcGeVector3d& vec)
{
	if(m_xData==NULL || m_pLast==NULL) return false;    

	struct resbuf *pVal = FindXData(strName);

	if(pVal!=NULL)
	{
		return SetResVal(pVal,vec);
	}
	else
	{
		AddXData(NewResbuf(strName),NewResbuf(vec));	
	}

	return true;
}
//<---[20120409]JGK_적법성 검토용 int 태그값 set 추가
//bool RgXdata::SetData(int nName,int val)
//{		
//	if(m_xData==NULL || m_pLast==NULL) return false;    
//
//	struct resbuf *pVal = FindXData(nName);
//
//	if(pVal!=NULL)
//	{
//		return SetResVal(pVal,val);
//	}
//	else
//	{
//		AddXData(NewResbuf(nName),NewResbuf(val));	
//	}
//
//	return true;
//}
//
//bool RgXdata::SetData(int nName, double val)
//{
//	if(m_xData==NULL || m_pLast==NULL) return false;    
//
//	struct resbuf *pVal = FindXData(nName);
//
//	if(pVal!=NULL)
//	{
//		return SetResVal(pVal,val);
//	}
//	else
//	{
//		AddXData(NewResbuf(nName),NewResbuf(val));	
//	}
//
//	return true;
//}
//
//bool RgXdata::SetData(int nName, LPCTSTR lpszValue)
//{
//
//	if(m_xData==NULL || m_pLast==NULL) return false;    
//
//	struct resbuf *pVal = FindXData(nName);
//
//	if(pVal!=NULL)
//	{
//		return SetResVal(pVal,lpszValue);
//	}
//	else
//	{
//		AddXData(NewResbuf(nName),NewResbuf(lpszValue));	
//	}
//
//	return true;
//}
//
//bool RgXdata::SetData(int nName, bool bValue)
//{
//
//	if(m_xData==NULL || m_pLast==NULL) return false;    
//
//	struct resbuf *pVal = FindXData(nName);
//
//	if(pVal!=NULL)
//	{
//		return SetResVal(pVal,bValue);
//	}
//	else
//	{
//		AddXData(NewResbuf(nName),NewResbuf(bValue));	
//	}
//
//	return true;
//}
//
//bool RgXdata::SetData(int nName, const AcGePoint3d& pt)
//{
//	if(m_xData==NULL || m_pLast==NULL) return false;    
//
//	struct resbuf *pVal = FindXData(nName);
//
//	if(pVal!=NULL)
//	{
//		return SetResVal(pVal,pt);
//	}
//	else
//	{
//		AddXData(NewResbuf(nName),NewResbuf(pt));	
//	}
//
//	return true;
//}
//
//bool RgXdata::SetData(int nName, const AcGeVector3d& vec)
//{
//	if(m_xData==NULL || m_pLast==NULL) return false;    
//
//	struct resbuf *pVal = FindXData(nName);
//
//	if(pVal!=NULL)
//	{
//		return SetResVal(pVal,vec);
//	}
//	else
//	{
//		AddXData(NewResbuf(nName),NewResbuf(vec));	
//	}
//
//	return true;
//}
//--->
bool RgXdata::SetIntTagData(int nName, int val)
{
	if(m_xData==NULL || m_pLast==NULL) return false;

	struct resbuf *pVal = FindXData(nName);

	if(pVal!=NULL)
	{
		return SetLegalityResVal(pVal,val);
	}
	else
	{
		AddXData(NewInt16Resbuf(nName),NewInt16Resbuf(val));
	}

	return true;
}

bool RgXdata::SetIntTagData(int nName, CString val)
{
	if(m_xData==NULL || m_pLast==NULL) return false;    

	struct resbuf *pVal = FindXData(nName);

	if(pVal!=NULL)
	{
		return SetLegalityResVal(pVal,val);
	}
	else
	{
		AddXData(NewInt16Resbuf(nName),NewResbuf(val));	
	}
	return true;
}

bool RgXdata::GetData(CString strName, int& val)
{
	if(m_xData==NULL || m_pLast==NULL) return false;    

	struct resbuf *pVal = FindXData(strName);

	return GetResVal(pVal,val);
}

bool RgXdata::GetData(CString strName, double& val)
{
	if(m_xData==NULL || m_pLast==NULL) return false;    

	struct resbuf *pVal = FindXData(strName);

	return GetResVal(pVal,val);
}

bool RgXdata::GetData(CString strName, CString& strValue)
{
	if(m_xData==NULL || m_pLast==NULL) return false;    

	struct resbuf *pVal = FindXData(strName);

	return GetResVal(pVal,strValue);
}

bool RgXdata::GetData(CString strName, bool& bValue)
{
	if(m_xData==NULL || m_pLast==NULL) return false;    

	struct resbuf *pVal = FindXData(strName);

	return GetResVal(pVal,bValue);
}

bool RgXdata::GetData(CString strName, AcGePoint3d& pt)
{
	if(m_xData==NULL || m_pLast==NULL) return false;    

	struct resbuf *pVal = FindXData(strName);

	return GetResVal(pVal,pt);
}

bool RgXdata::GetData(CString strName, AcGeVector3d& vec)
{
	if(m_xData==NULL || m_pLast==NULL) return false;    

	struct resbuf *pVal = FindXData(strName);

	return GetResVal(pVal,vec);
}
//<---[20120409]JGK_적법성 검토용 int 태그값 get 추가
//bool RgXdata::GetData(int nName, int& val)
//{
//	if(m_xData==NULL || m_pLast==NULL) return false;    
//
//	struct resbuf *pVal = FindXData(nName);
//
//	return GetResVal(pVal,val);
//}
//
//bool RgXdata::GetData(int nName, double& val)
//{
//	if(m_xData==NULL || m_pLast==NULL) return false;    
//
//	struct resbuf *pVal = FindXData(nName);
//
//	return GetResVal(pVal,val);
//}
//
//bool RgXdata::GetData(int nName, CString& strValue)
//{
//	if(m_xData==NULL || m_pLast==NULL) return false;    
//
//	struct resbuf *pVal = FindXData(nName);
//
//	return GetResVal(pVal,strValue);
//}
//
//bool RgXdata::GetData(int nName, bool& bValue)
//{
//	if(m_xData==NULL || m_pLast==NULL) return false;    
//
//	struct resbuf *pVal = FindXData(nName);
//
//	return GetResVal(pVal,bValue);
//}
//
//bool RgXdata::GetData(int nName, AcGePoint3d& pt)
//{
//	if(m_xData==NULL || m_pLast==NULL) return false;    
//
//	struct resbuf *pVal = FindXData(nName);
//
//	return GetResVal(pVal,pt);
//}
//
//bool RgXdata::GetData(int nName, AcGeVector3d& vec)
//{
//	if(m_xData==NULL || m_pLast==NULL) return false;    
//
//	struct resbuf *pVal = FindXData(nName);
//
//	return GetResVal(pVal,vec);
//}
bool RgXdata::GetIntTagData(int nName, int& val)
{
	if(m_xData==NULL || m_pLast==NULL) return false;

	struct resbuf *pVal = FindXData(nName);

	return GetLegalityResVal(pVal,val);
}

bool RgXdata::GetIntTagData(int nName, CString& strValue)
{
	if(m_xData==NULL || m_pLast==NULL) return false;    

	struct resbuf *pVal = FindXData(nName);

	return GetLegalityResVal(pVal,strValue);
}
//--->
void RgXdata::Clear()
{
	struct resbuf* pTemp;

	if(m_xData==m_pLast) return;	

	pTemp=m_xData->rbnext;
	acutRelRb(pTemp);

	m_xData->rbnext=NULL;
	m_pLast = m_xData;
}

struct resbuf* RgXdata::GetLast()
{
	struct resbuf* pTemp;

	pTemp=m_xData;
	while(pTemp!=NULL){
		if(pTemp->rbnext==NULL) return pTemp;
		pTemp=pTemp->rbnext;
	}
	return NULL;
}

void RgXdata::Print()
{
	if (m_xData == NULL)
	{
		acutPrintf(_T("\nXDATA 정보가 없습니다.\n"));
		return;
	}

	if (m_xData == NULL) return ;

	struct resbuf *pTemp;	
	int nCount=0;

	pTemp=m_xData;
	while(pTemp!=NULL)
	{				
		if(pTemp->restype!=AcDb::kDxfRegAppName) 
		{
			if(nCount%2==0)
			{
				acutPrintf(_T("\n%s = "),pTemp->resval.rstring);			
			}
			else
			{				
				switch(pTemp->restype)
				{
				case AcDb::kDxfXdXCoord:				
					ads_printf(_T("(%f,%f,%f)"), pTemp->resval.rpoint[0],pTemp->resval.rpoint[1],pTemp->resval.rpoint[2]);
					break;
				case AcDb::kDxfXdReal:
					ads_printf(_T("%g"), pTemp->resval.rreal);		
					break;
				case AcDb::kDxfXdInteger16:
					ads_printf(_T("%s"), pTemp->resval.rint==1?_T("true"):_T("false"));		
					break;
				case AcDb::kDxfXdInteger32:
					ads_printf(_T("%d"), pTemp->resval.rlong);		
					break;
				case AcDb::kDxfXdAsciiString:
					ads_printf(_T("%s"), pTemp->resval.rstring);		
					break;
				}
			}
			nCount++;
		}
		else
		{
			acutPrintf(_T("\n*APPNAME* = %s"),pTemp->resval.rstring);

		}
		pTemp=pTemp->rbnext;		
	}	
}
