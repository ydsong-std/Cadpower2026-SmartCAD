
#pragma once

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "dbidmap.h"
#include "aced.h"


class EditorReactor : public AcEditorReactor
{
public:

	// Constructor / Destructor
	EditorReactor(const bool autoInitAndRelease = true);
	virtual ~EditorReactor();

	//{{AFX_ARX_METHODS(EditorReactor)
	//}}AFX_ARX_METHODS
	virtual void sysVarChanged        (const TCHAR* varName, Adesk::Boolean success);
	virtual void sysVarWillChange     (const TCHAR* varName);

private:
	// Auto initialization and release flag.
	bool m_autoInitAndRelease;
};

