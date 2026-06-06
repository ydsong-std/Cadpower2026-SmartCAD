#ifndef __FILERENAMEFUNC_H
#define __FILERENAMEFUNC_H

/////////////////////////////////////////////////////////////////////////////
//
//	FileRenameFunc.h
//
//		찾기경로로 찾아지는 파일대신 캐드파워의경로의 파일을 사용할수 있도록함.
//		ex) ACAD.PAT
//		Loading시 찾기경로에서 찾아진 모든 ACAD.PAT를 ACAD.PAT_ 로 바꾸고.
//		Unloading시 원래의 내용으로 복구.
//
//		- made by iknow - 2002/12/16
/////////////////////////////////////////////////////////////////////////////



void FileRename();
void FileRecover();




#endif	//__FILERENAMEFUNC_H