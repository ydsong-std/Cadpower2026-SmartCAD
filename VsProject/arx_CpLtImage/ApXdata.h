#ifndef	_AP_XDATA_H_
#define _AP_XDATA_H_

class ApXdata
{
public:
	enum OpenMode          { kForRead           = 0,
                             kForWrite          = 1};

	ApXdata();
	BOOL			Open(int openMode);
	void			Close();

	void			SetAppName(TCHAR* appName);	
	void			SetObjectId(AcDbObjectId objId);
	void			AddXdata(double resVal);
	void			AddXdata(CString resString);
	void			AddXdata(AcGePoint3d pt);
	void			AddXdata(ads_point pt);
	void			AddXdata(int resVal);
	void			AddXdata(struct resbuf* xData);
	BOOL			GetXdata(int nIndex,AcGePoint3d& resVal);
	BOOL			GetXdata(int nIndex,CString& resVal);
	BOOL			GetXdata(int nIndex,int& resVal);
	BOOL			GetXdata(int nIndex,double& resVal);
	struct resbuf*  GetXdata();
	struct resbuf*	GetLast();
	void			RemoveXdata();
	BOOL			IsExistXdata();
	void			PrintXdata();
private:
	AcDbObjectId	m_objId;
	CString			m_strAppName;
	AcDbObject*		m_pObj;
	struct resbuf*  m_pLast;
	struct resbuf*  m_xData;	

	int				m_nMode;

};
#endif