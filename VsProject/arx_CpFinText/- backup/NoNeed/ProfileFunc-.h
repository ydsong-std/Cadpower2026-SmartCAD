#ifndef __PROFILEFUNC_H_19981230
#define __PROFILEFUNC_H_19981230

/*CString _GetWinFolder();
CString _GetINIDlgFile();
CString _GetINIColumnFile();
CString _GetCadpowerFolder();
CString _GetDlgInfoFile();*/
void _SavePro(char section[], char title[], int data, CString inifile);
void _SavePro(char section[], char title[], double data, CString inifile);
void _SavePro(char section[], char title[], float data, CString inifile);
void _SavePro(char section[], char title[], char *buffer, CString inifile);
void _SavePro(char section[], char title[], CString buffer, CString inifile);
void _SavePro(char section[], char title[], bool data, CString inifile);
void _SavePro(char section[], char title[], ULONG data, CString inifile);

void _LoadPro(char section[], char title[], int& data, int init, CString inifile);
void _LoadPro(char section[], char title[], double& data, double init, CString inifile);
void _LoadPro(char section[], char title[], float& data, float init, CString inifile);
void _LoadPro(char section[], char title[], char ret[], char init[], CString inifile);
void _LoadPro(char section[], char title[], 
			CString& ret, CString init, CString inifile);
void _LoadPro(char section[], char title[], bool& ret, bool init, CString inifile);
void _LoadPro(char section[], char title[], ULONG& data, ULONG init, CString inifile);

#endif