#ifndef _CALL_DLG_FUNC_H_
#define _CALL_DLG_FUNC_H_

int callModDlg(); //Modify Type Returned.

/************
bTHRESHOLD : 문턱 그리기 여부
bWALL     : 벽 끝과의 거리 설정 여부
DIST      : 벽 끝과의 거리
WIDTH     : 개구부 너비
Retrun Value : IDOK or IDCANCEL
*************/
int callWotDlg(BOOL& bTHRESHOLD, BOOL& bWALL, double& DIST, double& WIDTH);

#endif // _CALL_DLG_FUNC_H_