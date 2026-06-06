// WallDrawCFG.h

#ifndef __WALLDRAWCFG__H__INCLUDED
#define __WALLDRAWCFG__H__INCLUDED

#include <afxcoll.h>

class CWallDrawCFG
{
public:
	CWallDrawCFG();
	virtual ~CWallDrawCFG();
	CWallDrawCFG& operator = (CWallDrawCFG& cfg);

	CStringList m_TopFinList, m_BotFinList, m_CenLocList;
	
	//----------------------------------------------------------------
	void		initList();
	int				getWallTypePos() const
	{ return m_nWallTypePos; }
	int				getTopFinPos() const
	{ return m_nTopFinPos; }
	int				getTopFin() const
	{ return m_nTopFin; }
	int				getOutThk() const
	{ return m_nOutThk; }
	int				getSpcThk() const
	{ return m_nSpcThk; }
	int				getInThk() const
	{ return m_nInThk; }
	int				getBotFinPos() const
	{ return m_nBotFinPos; }
	int				getBotFin() const
	{ return m_nBotFin; }
	int				getCenLocPos() const
	{ return m_nCenLocPos; }
	int				getCenLocValue() const
	{ return m_nCenLocValue; }
	int				getDrawMethod() const
	{ return m_nDrawMethod; }
	BOOL			getAutoBreak() const
	{ return m_bAutoBreak; }
	BOOL			getMessageOnOff() const
	{ return m_bMessageOnOff; }

	CString			getFinLayer() const
	{ return m_szFinLayer; }
	Adesk::UInt16	getFinColor() const
	{ return m_nFinColor; }
	CString			getColLayer() const
	{ return m_szColLayer; }
	Adesk::UInt16	getColColor() const
	{ return m_nColColor; }
	CString			getWalLayer() const
	{ return m_szWalLayer; }
	Adesk::UInt16	getWalColor() const
	{ return m_nWalColor; }

	//----------------------------------------------------------------
	void			setWallTypePos(const int nWallTypePos)
	{ m_nWallTypePos = nWallTypePos; }
	void			setTopFinPos(const int nTopFinPos)
	{ m_nTopFinPos = nTopFinPos; }
	void			setTopFin(const int nTopFin)
	{ m_nTopFin = nTopFin; }
	void			setOutThk(const int nOutThk)
	{ m_nOutThk = nOutThk; }
	void			setSpcThk(const int nSpcThk)
	{ m_nSpcThk = nSpcThk; }
	void			setInThk(const int nInThk)
	{ m_nInThk = nInThk; }
	void			setBotFinPos(const int nBotFinPos)
	{ m_nBotFinPos = nBotFinPos; }
	void			setBotFin(const int nBotFin)
	{ m_nBotFin = nBotFin; }
	void			setCenLocPos(const int nCenLocPos)
	{ m_nCenLocPos = nCenLocPos; }
	void			setCenLocValue(const int nCenLocValue)
	{ m_nCenLocValue = nCenLocValue; }
	void			setDrawMethod(const int nDrawMethod)
	{ m_nDrawMethod = nDrawMethod; }
	void			setAutoBreak(const BOOL bAutoBreak)
	{ m_bAutoBreak = bAutoBreak; }
	void			setMessageOnOff(const BOOL bMessageOnOff)
	{ m_bMessageOnOff = bMessageOnOff; }

	void			setFinLayer(const CString szLayer)
	{ m_szFinLayer = szLayer; }
	void			setFinColor(const Adesk::UInt16 nColor)
	{ m_nFinColor = nColor; }
	void			setColLayer(const CString szLayer)
	{ m_szColLayer = szLayer; }
	void			setColColor(const Adesk::UInt16 nColor)
	{ m_nColColor = nColor; }
	void			setWalLayer(const CString szLayer)
	{ m_szWalLayer = szLayer; }
	void			setWalColor(const Adesk::UInt16 nColor)
	{ m_nWalColor = nColor; }

private:
	int				m_nWallTypePos;
	int				m_nTopFinPos;
	int				m_nTopFin;
	int				m_nOutThk;
	int				m_nSpcThk;
	int				m_nInThk;
	int				m_nBotFinPos;
	int				m_nBotFin;
	int				m_nCenLocPos;
	int				m_nCenLocValue;
	int				m_nDrawMethod;
	BOOL			m_bAutoBreak;
	BOOL			m_bMessageOnOff;

	CString			m_szFinLayer;
	Adesk::UInt16	m_nFinColor;
	CString			m_szColLayer;
	Adesk::UInt16	m_nColColor;
	CString			m_szWalLayer;
	Adesk::UInt16	m_nWalColor;
};

#endif // __WALLDRAWCFG__H__INCLUDED