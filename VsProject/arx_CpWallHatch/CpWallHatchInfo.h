#ifndef __CP_WallHatchInfo_H__
#define __CP_WallHatchInfo_H__

class CHatchInfo: public CObject
{
public:
	CString		m_strHatchName;
	CString		m_strLayer;
	int			m_nColor;
	double		m_dScale;
};

class CWallHatchInfo: public CObject
{
public:
	CString		m_strWallName; //벽체유형
	CObList		m_hatchList;
};


class CWallHatchInfoList: public CObject
{
private:
	CObList	m_whdInfoList;

public:
	~CWallHatchInfoList();

	void			AddWallType(CString strName);
	void			AddHatchInfo(int index,CString strHatchName,CString strLayer,int nColor,double scale);
	CWallHatchInfo* GetListItem(int index);
	CHatchInfo*		GetHatchListItem(int widx,int hidx);
	void			RemoveAllList(CObList& obList);
	void			RemoveAt(int widx);
	void			RemoveAt(int widx,int hidx);
	void			CopyItem(int widx);
	void			CopyItem(int widx,int hidx);
	void			SaveData(CString strFile);
};

#endif