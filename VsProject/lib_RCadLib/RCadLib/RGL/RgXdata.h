#ifndef	_RG_XDATA_H_
#define _RG_XDATA_H_

class RgXdata
{
public:	
	RgXdata(AcDbObjectId objId,CString strAppName,bool bWrite=false);
	RgXdata(AcDbObject* pObj,CString strAppName,bool bWrite = false);

	~RgXdata();

	void			SetAppName(CString appName);
	void			SetObjectId(AcDbObjectId objId);

	bool			SetData(CString strName, int val);
	bool			SetData(CString strName, double val);
	bool			SetData(CString strName, LPCTSTR lpszValue);
	bool			SetData(CString strName, bool bValue);
	bool			SetData(CString strName, const AcGePoint3d& pt);
	bool			SetData(CString strName, const AcGeVector3d& vec);

	bool			GetData(CString strName, int& val);
	bool			GetData(CString strName, double& val);
	bool			GetData(CString strName, CString& strValue);
	bool			GetData(CString strName, bool& bValue);
	bool			GetData(CString strName, AcGePoint3d& pt);
	bool			GetData(CString strName, AcGeVector3d& vec);
	// <--- [20120409]JGKang_적법성 검토용 함수 추가
	bool            SetIntTagData(int nName, int val);
	bool            SetIntTagData(int nName, CString val);
	bool            GetIntTagData(int nName, int& val);
	bool            GetIntTagData(int nName, CString& val);
    //--->
	void			Clear();
	bool			IsExistXdata();
	bool			IsExistField(CString strName);
	
	void			Print();
	void			Close();
	
private:
	AcDbObjectId		m_objId;
	CString				m_strAppName;

	AcDbObject*			m_pObj;
	struct resbuf*		m_pLast;
	struct resbuf*		m_xData;	

	bool				m_bWriteMode;

	struct resbuf*  Xdata();
	struct resbuf*	GetLast();	
	bool			Open();

	//new
	void			AddTail(struct resbuf *pBuf);
	void			AddXData(struct resbuf *pName,struct resbuf *pValue);
	
	struct resbuf * FindXData(CString strName);
	struct resbuf * FindXData(int nName);

	struct resbuf*	NewResbuf(LPCTSTR lpszVal);
	struct resbuf*	NewResbuf(double resVal);
	struct resbuf*	NewResbuf(int resVal);
	struct resbuf*	NewResbuf(const AcGePoint3d& pt);
	struct resbuf*	NewResbuf(const AcGeVector3d& vec);
	struct resbuf*	NewResbuf(bool resVal);
	//<---[20120409]JGKang_적법성 검토용 함수 추가
	struct resbuf*	NewInt16Resbuf(int resVal);
	//--->
	bool			SetResVal(struct resbuf *pBuf,bool bValue);
	bool			SetResVal(struct resbuf *pBuf,const AcGePoint3d& pt);
	bool			SetResVal(struct resbuf *pBuf,const AcGeVector3d& vec);
	bool			SetResVal(struct resbuf *pBuf,double val);
	bool			SetResVal(struct resbuf *pBuf,int val);
	bool			SetResVal(struct resbuf *pBuf,LPCTSTR lpszVal);
	bool			GetResVal(struct resbuf *pBuf,CString& strValue);	
	bool			GetResVal(struct resbuf *pBuf,int& val);	
	bool			GetResVal(struct resbuf *pBuf,double& val);
	bool			GetResVal(struct resbuf *pBuf,AcGePoint3d& pt);
	bool			GetResVal(struct resbuf *pBuf,AcGeVector3d& vec);
	bool			GetResVal(struct resbuf *pBuf,bool& bValue);
	//<---[20120409]JGKang_적법성 검토용 함수 추가
	bool            SetLegalityResVal(struct resbuf *pBuf,int nVal);
	bool            SetLegalityResVal(struct resbuf *pBuf,LPCTSTR lpszVal);
	bool            GetLegalityResVal(struct resbuf *pBuf,int& nVal);
	bool            GetLegalityResVal(struct resbuf *pBuf,CString& val);
	//--->
};
#endif