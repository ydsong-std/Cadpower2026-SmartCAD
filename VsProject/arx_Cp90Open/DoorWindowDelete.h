#ifndef __DOORWINDOWDELETE__H__INCLUDED
#define __DOORWINDOWDELETE__H__INCLUDED


extern "C"
void DoorWindowDeleteProc(void);

BOOL DeleteInWindow(const AcGePoint3d pt1, const AcGePoint3d pt2);

void JointOtherWall(const AcGePoint3d pt1, const AcGePoint3d pt2);


#endif // __DOORWINDOWDELETE__H__INCLUDED