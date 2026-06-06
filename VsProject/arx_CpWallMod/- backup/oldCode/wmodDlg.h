#ifndef _WMOD_DIALOG_H_20000316
#define _WMOD_DIALOG_H_20000316

int callModDlg(); //Modify Type Returned.

/************
bTHRESHOLD : 문턱 그리기 여부
bWALL     : 벽 끝과의 거리 설정 여부
DIST      : 벽 끝과의 거리
WIDTH     : 개구부 너비
Retrun Value : IDOK or IDCANCEL
*************/
int callWotDlg(BOOL& bTHRESHOLD, BOOL& bWALL, double& DIST, double& WIDTH);

#endif