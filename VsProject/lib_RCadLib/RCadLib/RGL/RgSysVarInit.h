#ifndef __RG_SYSTEM_VARIABLE_INIT_H__
#define __RG_SYSTEM_VARIABLE_INIT_H__

#define	RGS_OS_NONE		0
#define RGS_OS_END		1
#define RGS_OS_MID		2
#define RGS_OS_CEN		4
#define RGS_OS_NODE		8
#define RGS_OS_QUA		16
#define RGS_OS_INT		32
#define RGS_OS_INS		64
#define RGS_OS_PER		128
#define RGS_OS_TAN		256
#define RGS_OS_NEA		512
#define RGS_OS_QUICK	1024

#define RGS_ORTHO_ON	1
#define RGS_ORTHO_OFF	0

typedef struct RgSysVar
{
	CString sVarName;
	resbuf	rbVar;
}RSV;

typedef	RgArrayTemplate<RSV> RgRSVArray;

class RgSysVarInit
{
public:
	RgSysVarInit() 
	{
		m_rsvArr.SetPhysicalLength(100);
		m_rsvArr.SetGrowLength(5);

		add_sys(_T("CMDECHO"));
		add_sys(_T("OSMODE"));		
		add_sys(_T("ORTHOMODE"));
		add_sys(_T("CMDDIA"));
		//add_sys(_T("FILEDIA"));
		add_sys(_T("ATTDIA"));
		add_sys(_T("DYNMODE"));
		//...

		rg_VarSetShort(_T("CMDECHO"), 0);
		rg_VarSetShort(_T("OSMODE"), 0);
		rg_VarSetShort(_T("ORTHOMODE"), 0);
		rg_VarSetShort(_T("CMDDIA"), 0);
		//rg_VarSetShort(_T("FILEDIA"), 0);
		rg_VarSetShort(_T("ATTDIA"), 0);
		rg_VarSetShort(_T("DYNMODE"), 0);
		//...

		//acedCommand(RTSTR,_T("undo"),RTSTR,_T("G"),RTNONE);
	}
	
	~RgSysVarInit() 
	{ 
		//acedCommand(RTSTR,_T("undo"),RTSTR,_T("E"),RTNONE);

		for(int i=0; i<m_rsvArr.Length(); i++)
			ads_setvar(m_rsvArr[i].sVarName, &m_rsvArr[i].rbVar);
	}

public:
	void add_sys(CString sName)
	{
		RSV data;
		data.sVarName = sName;
		ads_getvar(data.sVarName, &data.rbVar);
		m_rsvArr.Append(data);
	}

private:
	RgRSVArray m_rsvArr;

};

#endif
