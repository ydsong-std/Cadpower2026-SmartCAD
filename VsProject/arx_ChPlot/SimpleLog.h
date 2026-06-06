#ifndef _SIMPLE_LOG_
#define _SIMPLE_LOG_


//	simple...  not safe on multithread app....

void SET_SIMPLE_LOG(LPCTSTR logFilePath);
void INIT_SIMPLE_LOG();
void SHOW_SIMPLE_LOG();
void SIMPLE_LOG(LPCTSTR pszFormat, ...);


#endif //_SIMPLE_LOG_
