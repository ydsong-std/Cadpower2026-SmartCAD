#include "stdafx.h"
#include "fileAttr.h"

//readonly 속성을 해제한다.
void fileProcess(CString file)
{
	CFileFind ff;
	CFileStatus rStatus;
	if (ff.FindFile(file) && CFile::GetStatus(file, rStatus)) {
		if (rStatus.m_attribute & 0x01) {
			rStatus.m_attribute &= 0xFE; //Off readOnly
			rStatus.m_attribute |= 0x20; //On write
			CFile::SetStatus(file, rStatus);
		}
	}
}
