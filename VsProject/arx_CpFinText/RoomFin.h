
#ifndef __ROOMFIN_H__
#define __ROOMFIN_H__

/////////////////////////////////////////////////////////////////////////////

class CRoomFin
{
private:
	int		m_Order;
	int		m_RecordNo;
	CString m_RoomNo;	//실번호
	CString m_RoomName;	//실명
	CString m_Floor1;	//바닥 바탕재료
	CString m_Floor2;	//바닥 마감재료
	CString m_Base;		//걸레받이
	CString m_WallExt;	//외측벽면 바탕재료 
	CString m_WallInt;	//내측벽면 바탕재료 
	CString m_WallFin;	//벽면 마감재료 
	CString m_Ceiling1;	//천정 바탕재료
	CString m_Ceiling2;	//천정 마감재료
	CString m_Remark;	//비고
	double  m_Height;	//천정고(mm)
	double  m_Area;		//면적(m2)

	double m_Scale;

	CString StringCat(CString string1, CString string2);
	BOOL MakeRoomFin(const AcGePoint3d pInsert);
	BOOL IsDataChenged(const AcDbObjectId blockId);

// Construction
public:
	CRoomFin();   // standard constructor
	~CRoomFin() {};
	void DoOrderRoomFin(int		Order,
						int		RecordNo,
						CString RoomNo,
						CString RoomName,
						CString Floor1,
						CString Floor2,
						CString Base,
						CString WallExt,
						CString WallInt,
						CString WallFin,
						CString Ceiling1,
						CString Ceiling2,
						CString Remark,
						double  Height,
						double  Area);

	BOOL ModifyRoomFin(ads_name ename, 
						AcDbObjectId blockId,
						AcGePoint3d InsPt,
						int		Order,
						int		RecordNo,
						CString RoomNo,
						CString RoomName,
						CString Floor1,
						CString Floor2,
						CString Base,
						CString WallExt,
						CString WallInt,
						CString WallFin,
						CString Ceiling1,
						CString Ceiling2,
						CString Remark,
						double  Height,
						double  Area);

	
};

#endif
