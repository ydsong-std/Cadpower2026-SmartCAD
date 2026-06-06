
#ifndef __ROOMNAME_H__
#define __ROOMNAME_H__

/////////////////////////////////////////////////////////////////////////////

class CRoomName
{
// Construction
public:
	CRoomName();
	~CRoomName() {};
	void DoOrderRoomName(int	 Order,
						 int	 RecordNo,
						 CString RoomNo,	
						 CString RoomName,
						 double  Height,		
						 double  Area);

	BOOL ModifyRoomName(ads_name ename, 
						AcDbObjectId blockId, 
						AcGePoint3d insertPt,
						int		Order,
						int		RecordNo,
						CString RoomNo,
						CString RoomName,
						double  Height,		
						double  Area);

private:
	int		m_Order;
	int		m_RecordNo;
	CString m_RoomNo;
	CString m_RoomName;
	double  m_Height;
	double  m_Area;
	double  m_Scale;

	BOOL MakeRoomName(const AcGePoint3d pInsert);
	BOOL IsDataChenged(const AcDbObjectId blockId);

};

#endif
