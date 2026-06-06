// ErasePurgeCFG.h

#ifndef __ERASEPURGECFG__H__INCLUDED
#define __ERASEPURGECFG__H__INCLUDED

class CErasePurgeCFG
{
public:
	typedef enum {
		EraseOption = 0,
		PurgeOption
	} ErasePurgeOption;

	typedef enum {
		LayerSelect = 0,
		BlockSelect,
		LinetypeSelect,
		TextStyleSelect,
		DimStyleSelect,
		ColorSelect
	} ErasePurgeSelct;
	
	CErasePurgeCFG();
	virtual ~CErasePurgeCFG();
	CErasePurgeCFG& operator = (CErasePurgeCFG& cfg);
	
	//----------------------------------------------------------------
	int				getOption() const
	{ return m_nOption; }
	int				getSelect() const
	{ return m_nSelect; }
	BOOL			getTotalSelect() const
	{ return m_bTotalSelect; }

	//----------------------------------------------------------------
	void			setOption(const int nOption)
	{ m_nOption = nOption; }
	void			setSelect(const int nSelect)
	{ m_nSelect = nSelect; }
	void			setTotalSelect(const BOOL bTotalSelect)
	{ m_bTotalSelect = bTotalSelect; }

private:
	int				m_nOption;
	int				m_nSelect;
	BOOL			m_bTotalSelect;
};

#endif // __ERASEPURGECFG__H__INCLUDED