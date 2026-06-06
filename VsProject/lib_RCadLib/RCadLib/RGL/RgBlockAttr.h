#ifndef	_RG_BLOCK_ATTR_H_
#define _RG_BLOCK_ATTR_H_

class RgBlockAttr
{
public:	
	RgBlockAttr(AcDbObjectId objId, bool bWrite=false);
	RgBlockAttr(AcDbObject* pObj, bool bWrite=false);
	~RgBlockAttr();

	void			SetObjectId(AcDbObjectId objId);

	bool			SetData(CString strTag,	int val, int colorIndex = -1);
	bool			SetData(CString strTag, double val, int colorIndex = -1);
	bool			SetData(CString strTag, LPCTSTR lpszValue, int colorIndex = -1);
	bool			SetData(CString strTag, bool val, int colorIndex = -1);

	bool			GetData(CString strTag, int& val);
	bool			GetData(CString strTag, double& val);
	bool			GetData(CString strTag, CString& strValue);
	bool			GetData(CString strTag, bool& val);

	void			Close();

private:
	AcDbObjectId	m_objId;
	AcDbObject*		m_pObj;
	bool			m_bWriteMode;

	bool			Open();

	bool			AddData(CString strTag, LPCTSTR lpszValue, int colorIndex);
};

#endif