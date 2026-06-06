// ArcDimensionEditorReactor.h: interface for the ArcDimensionEditorReactor class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_ARCDIMENSIONEDITORREACTOR_H__80165B49_0B0B_475F_B6C7_CFA740694F4A__INCLUDED_)
#define AFX_ARCDIMENSIONEDITORREACTOR_H__80165B49_0B0B_475F_B6C7_CFA740694F4A__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class ArcDimensionEditorReactor : public AcEditorReactor  
{
public:
	// Constructor / Destructor
	ArcDimensionEditorReactor(const bool autoInitAndRelease = true);
	virtual ~ArcDimensionEditorReactor();

	//{{AFX_ARX_METHODS(ArcDimensionEditorReactor)
	virtual void commandEnded(const TCHAR* cmdStr);	// Unicode 2006.05
	//}}AFX_ARX_METHODS

private:
	// Auto initialization and release flag.
	bool m_autoInitAndRelease;
};

#endif // !defined(AFX_ARCDIMENSIONEDITORREACTOR_H__80165B49_0B0B_475F_B6C7_CFA740694F4A__INCLUDED_)
