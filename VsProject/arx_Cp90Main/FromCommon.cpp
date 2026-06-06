// made by lado

#include "StdAfx.h"
#include "aced.h"
#include "adslib.h"
#include "adsdlg.h"

//-- by iknow... 2004.12.13 --//	refactoring...
//#include "common.h"
//#include "CVar.h"
//#include "CpMacro.h"
//#include "CpVersion.h"


//added by iknow... 2003/01/07 from commonvar.h
//-----------------------------------------------------//
ads_point lm_base_pt; // ?
int ang_chk; // ?
ads_real open_ang; // ?

double  wot_o_wid = 0.0;
TCHAR OptionMessage[2]=_T("0"); 
TCHAR libmsgof[3]=_T("0\0"); 

ads_point bkin_pt;
ads_real bkin_ang;

int libcolor;

TCHAR CADP_DCL_PATH[_MAX_PATH] = _T("\0"); 

struct MultiList{
   struct resbuf *rList;
} MultiList;
struct MultiList Res_buf[500];			//-- by iknow... 2006.6.12 --// xac.h  와 중복 이름 변경..

static TCHAR *Ret=NULL; 

//-----------------------------------------------------//

//-- by iknow... 2007.4.4 --// CommonArx 사용...
//struct resbuf *lastrb(struct resbuf *rb)
//{
//    while (rb->rbnext != NULL)
//        rb = rb->rbnext;
//    return rb;
//}

/*
int col_strtonum(char *ss_col)
{
    short colnum;
    if (strcmpi(strupr(ss_col),"BYBLOCK") == 0) colnum = 0;
    else if (strcmpi(strupr(ss_col),"RED") == 0) colnum = 1;
    else if (strcmpi(strupr(ss_col),"YELLOW") == 0) colnum = 2;
    else if (strcmpi(strupr(ss_col),"GREEN") == 0) colnum = 3;
    else if (strcmpi(strupr(ss_col),"CYAN") == 0) colnum = 4;
    else if (strcmpi(strupr(ss_col),"BLUE") == 0) colnum = 5;
    else if (strcmpi(strupr(ss_col),"MAGENTA") == 0) colnum = 6;
    else if (strcmpi(strupr(ss_col),"WHITE") == 0) colnum = 7;
    else if (strcmpi(strupr(ss_col),"BYLAYER") == 0) colnum = 256;
    else colnum = (short)atoi(ss_col);
    return colnum;
}

char *col_numtostr(short ns_col)
{
    char COL_STR[8]="\0", *tmp = NULL, temp[100];
    switch(ns_col)
    {
        case 0   : strcpy(COL_STR, "BYBLOCK"); break;
        case 1   : strcpy(COL_STR, "RED"); break;
        case 2   : strcpy(COL_STR, "YELLOW"); break;
        case 3   : strcpy(COL_STR, "GREEN"); break;
        case 4   : strcpy(COL_STR, "CYAN"); break;
        case 5   : strcpy(COL_STR, "BLUE"); break;
        case 6   : strcpy(COL_STR, "MAGENTA"); break;
        case 7   : strcpy(COL_STR, "WHITE"); break;
        case 256 : strcpy(COL_STR, "BYLAYER"); break;
        default  : itoa(ns_col, COL_STR, 10); break;
    }
    strcpy(temp,COL_STR);
    tmp = &temp[0];
    return tmp;
}
*/

//-- by iknow... 2004.12.13 --//	refactoring...
int col_numtostr_(short ns_col, TCHAR* pszCol) 
{
	TCHAR COL_STR[8]=_T("\0"); 
    switch(ns_col)
    {
        case 0   : _tcscpy(COL_STR, _T("BYBLOCK")); break; 
        case 1   : _tcscpy(COL_STR, _T("RED")); break; 
        case 2   : _tcscpy(COL_STR, _T("YELLOW")); break; 
        case 3   : _tcscpy(COL_STR, _T("GREEN")); break; 
        case 4   : _tcscpy(COL_STR, _T("CYAN")); break; 
        case 5   : _tcscpy(COL_STR, _T("BLUE")); break; 
        case 6   : _tcscpy(COL_STR, _T("MAGENTA")); break; 
        case 7   : _tcscpy(COL_STR, _T("WHITE")); break; 
        case 256 : _tcscpy(COL_STR, _T("BYLAYER")); break; 
        default  : _itot(ns_col, COL_STR, 10); break; 
    }
    _tcscpy(pszCol,COL_STR); 
	return RTNORM;
} // modified by lado

int autoscale_xdata(TCHAR *asc_str) 
{
    ads_name ssGet, ssName;
    struct resbuf *rbList = NULL, *rbtail = NULL, *xdata = NULL;

    if (ads_ssget(_T("L"), NULL, NULL, NULL, ssGet) != RTNORM) 
        return FALSE;
    ads_ssname(ssGet, 0L, ssName);
    if ((rbList = ads_entget(ssName)) != NULL)
    {
        if (ads_tblsearch(_T("APPID"), asc_str, 0) == NULL) 
            ads_regapp(asc_str);

        xdata = ads_buildlist(-3,1001,asc_str,1000,_T("AUTOSCALE"),0); 
        rbtail = lastrb(rbList);
        rbtail->rbnext = xdata;

        if (ads_entmod(rbList) != RTNORM)
        {
            ads_relrb(xdata);
            ads_relrb(rbList);
            ads_ssfree(ssGet);
            return FALSE;
        }
    }
    ads_ssfree(ssGet);
    return TRUE;
}

int autoscale_erase(TCHAR *asc_str) 
{
    struct resbuf *xdata = NULL;
    ads_name ssGet;

    xdata = ads_buildlist(-3,1001,asc_str,0);

    if (ads_ssget(_T("X"),NULL,NULL, xdata, ssGet) != RTNORM) 
    {
        ads_relrb(xdata);
        return FALSE;
    }
    ads_command(RTSTR, _T("erase"), RTPICKS, ssGet, RTSTR, _T(""), RTNONE); 
    ads_relrb(xdata);
    return TRUE;
}
/*
char * _MSGTable (short code)
{
	char BUF[80]="\0";
	char filename[30]="\0";	   
	int i;
	FILE *fp;

	sprintf(filename, "%s\\message.dat", acpxLocation(8));
	if ( (fp = fopen(filename, "rt")) == NULL )
	{
		//sprintf(BUF, "\n%s file not found", filename);
		sprintf(BUF, "\n<*ERROR*> %s 파일을 찾을 수 없습니다.", filename);
		ads_printf(BUF);
		return NULL;
	}

	for(i=0; i<=code; i++) {
		if ( feof(fp) ) break;
		fgets(BUF, 100, fp);
		strcpy(BUF, strtok(BUF, "\""));
	}
	sprintf(MsgBUF, "\n%s", BUF);
	fclose(fp);
	return MsgBUF;
}
*/
int _MSGTable(short code, TCHAR* pszMSG) 
{
	TCHAR BUF[80]=_T("\0"); 
	TCHAR filename[30]=_T("\0"); 	   
	int i;
	FILE *fp;

	_stprintf(filename, _T("%s\\message.dat"), acpxLocation(8)); 
	if ( (fp = _tfopen(filename, _T("rt"))) == NULL ) 
	{
		//sprintf(BUF, "\n%s file not found", filename);
		_stprintf(BUF, _T("\n<*ERROR*> %s 파일을 찾을 수 없습니다."), filename); 
		ads_printf(BUF);
		return NULL;
	}

	for(i=0; i<=code; i++) {
		if ( feof(fp) ) break;
		_fgetts(BUF, 100, fp); 
		_tcscpy(BUF, _tcstok(BUF, _T("\""))); 
	}
	_stprintf(pszMSG, _T("\n%s"), BUF); 
	fclose(fp);

	return RTNORM;
} // modified by lado

int PathSeek(short nType, TCHAR * path) 
{
	_tcscpy(path, acpxLocation(nType)); 
	return RTNORM;
}

void bkin (TCHAR bdir[20], TCHAR bname[50], int flag, TCHAR lcode[20]) 
{
    TCHAR nbname[_MAX_PATH]=_T("\0"),bdir1[_MAX_PATH] =_T("\0"), 
		boname[_MAX_PATH]=_T("\0"), get_key[_MAX_PATH]=_T("\0"); 
    TCHAR tmp_name[_MAX_PATH]=_T("\0"), pathLIB[_MAX_PATH]=_T("\0"),  
		i_lin[_MAX_PATH]=_T("\0"), i_lay[_MAX_PATH]=_T("\0"), actgo[_MAX_PATH]=_T("\0"); 
    int ins_type ,loop, loop1 = 1, r_pt2 =0, Ret;
    int sc_int, retcode, type_case = 0, pnt = 0;
    ads_real sc_fac, ro_ang, InScale;
    ads_name ss;
    ads_point ins_pt,cmd, pt2;
    ads_name last_sel;
    struct resbuf *rblist_list, *Spoint;
    int rc;
    struct resbuf *argList, *rslt = NULL;
	struct resbuf *pCmdList=NULL;

    cpads_init();

    _stprintf(pathLIB, _T("%s"), acpxLocation(9)); 
    _tcscpy(bdir1, bdir); 
    _tcscpy(boname, bname); 
    _tcscpy(tmp_name, bname); 
    //sprintf(nbname,"%s\\libr\\%s\\%s\0",pathLIB, bdir1, tmp_name);
	_stprintf(nbname,_T("%s\\%s\\%s\0"),pathLIB, bdir1, tmp_name); // modified by lado        
	if (ads_wcmatch(bname, _T("*-e*")) == RTNORM    
		&& ads_wcmatch(bname, _T("*-e.*")) != RTNORM) //form의 a1-1-e.dwg 때문..          
		//sprintf(nbname, "%s\\libr\\etc\\%s\0",pathLIB,tmp_name);
		_stprintf(nbname, _T("%s\\etc\\%s\0"),pathLIB,tmp_name); // modified by lado 
    //strcpy(i_lay,setlayer(lcode));
	setlayer(lcode, i_lay); // modified by lado

    sc_fac = cu_ltscl.resval.rreal;

	//if (nbname != "\0") {
	if (_tcscmp(nbname, _T("")) != 0) { 
        if (((_tcsicmp(bdir1, _T("DOOR"))) == 0) || ((_tcsicmp(bdir1, _T("WIND"))) == 0)) { 
            if (_totupper(tmp_name[1]) == _T('P')) 
                ins_type = 2;
            else
                ins_type = 1;
        }
        else
            ins_type = 1;
    }
    else
       ins_type = 0;
    
	// door나 window일 경우..
	if (ins_type == 2) {
		if (0/*WOT()==0*/) { // 일단은 막아놓고... by lado - 2002.01.17
           //_MSGTable(607);
			//if (ads_getpoint(NULL,MsgBUF/*"\n>> Pick insert point <*END*> : "*/, ins_pt) != RTNORM) {
			if (GetPoint(NULL,_T("\n삽입점: "), ins_pt) != RTNORM) {	 			
               cpads_reco();
               return;
            }

            sc_fac = 1.0;
            ro_ang = 0.0;

			//strcpy(i_lay,setlayer(lcode));
			setlayer(lcode, i_lay); // modified by lado

			pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
									 RTREAL, sc_fac,			// X scale
									 RTSTR, _T(""),					// Y scale 
									 RTREAL, RTD(ro_ang),		// rotation angle
									 RTNONE);
			ads_cmd(pCmdList);
			ads_relrb(pCmdList);

            cpads_reco();
            return;
        }

		//strcpy(i_lay,setlayer(lcode));
		setlayer(lcode, i_lay); // modified by lado

		if (bkin_pt) {
			/* 회전문 일때 insert point값을 조절한다.*/
			if (_tcsstr(_tcsupr(nbname), _T("2P-D305.DWG")) != NULL) { 
				ads_real tmp_ang;
				tmp_ang = (int)RTD(bkin_ang) % 360;
				ads_polar(bkin_pt, DTR(tmp_ang), wot_o_wid/2, bkin_pt);//open_ang
			}
			/* wall의 double문 일때 insert point값을 조절한다.*/
			if (_tcsstr(_tcsupr(nbname), _T("WIND")) != NULL) { 
				if(_tcsstr(_tcsupr(nbname), _T("2P-W3")) != NULL) { 
					Cpoint(bkin_pt, lm_base_pt);
				}
			}
			
			if ((_tcsstr(_tcsupr(nbname), _T("DOOR")) != NULL && _tcsstr(_tcsupr(nbname), _T("2P-D305.DWG")) == NULL) 
				|| (_tcsstr(_tcsupr(nbname), _T("WIND")) != NULL && _tcsstr(_tcsupr(nbname), _T("2P-W3")) != NULL)) { 
				if (ang_chk == 0) {
					// 1999.03.09 수정
					//ads_polar(bkin_pt, bkin_ang, wot_o_wid, bkin_pt);
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, bkin_pt,  
											RTSTR, _T(""), RTSTR, _T(""), RTREAL, RTD(bkin_ang), RTNONE);  
				}
				else {
					// 1999.03.09 수정
					ads_polar(bkin_pt, bkin_ang, wot_o_wid, bkin_pt);
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, bkin_pt, 
						RTSTR, _T(""), RTSTR, _T(""), RTREAL, RTD(bkin_ang)-180, RTNONE); 
				}

			}
			else {				 
				pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, bkin_pt, 
											RTSTR, _T(""), RTSTR, _T(""), RTREAL, RTD(bkin_ang), RTNONE); 
			}			
			ads_cmd(pCmdList);
			ads_relrb(pCmdList);

			/*if(strstr(strupr(nbname), "WIND")) != NULL && strstr(strupr(nbname), "2P-W3") != NULL) {
				ads_point tmp_pt;
				ads_polar(bkin_pt, bkin_ang, 100, tmp_pt);
			    set_var_int("osmode",0);
				ads_command(RTSTR, "mirror", RTSTR, "l", RTSTR, "", RTPOINT, bkin_pt,RTPOINT, tmp_pt, RTSTR, "y", RTNONE);		
			}*/
        } // end statement if (bkin_pt)
        else {
          ins_type = 1;
          flag = 2;
        }
    } // ins_type == 2  Door & Window 인 경우
    
	if (ins_type == 1) {     
		set_var_int(_T("osmode"), 33); 

		if (flag == 10) {
			if (_tcsicmp(OptionMessage, _T("0")) == 0)  
				loop = 0;
			else if (_tcsicmp(OptionMessage, _T("1")) == 0)  
				loop = 1;
			
			if (loop == 0) {
				//_MSGTable(607);
				//if (ads_getpoint(NULL, MsgBUF, ins_pt) != RTNORM) {
				if (GetPoint(NULL, _T("\n삽입점: "), ins_pt) != RTNORM) { 
					cpads_reco(); 
					return;
				}

				TCHAR szBuf[50]; 
				_stprintf(szBuf, _T("\n축척 <%.0f>: "), sc_fac); 
				//Ret = ads_getreal("\n>> Scale Factor <1.0> : ", &InScale);				
				Ret = ads_getreal(szBuf, &InScale);				
				switch(Ret) {
				case RTERROR : 
				case RTCAN :  
                    cpads_reco(); 
					return;   
				case RTNONE :
                    InScale = 1.0;
                    //ads_printf("\n>> Rotation Angle <0.00> : ");
					ads_printf(_T("\n회전 각도 <0.00>: ")); 
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
											 RTREAL, InScale,			// X scale
											 RTSTR, _T(""),					// Y scale     
											 RTSTR, PAUSE,
											 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
                    break;
				case RTNORM  :
                    //ads_printf("\n>> Rotation Angle <0.00> : ");
					ads_printf(_T("\n회전 각도 <0.00>: ")); 
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
											 RTREAL, InScale,			// X scale
											 RTSTR, _T(""),					// Y scale    
											 RTSTR, PAUSE,
											 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
                    break;
				}
			}
		} // end statement if (flag == 10)
		else {
			if (_tcsicmp(libmsgof,_T("0\0")) == 0) { 
				loop = 0;
				//_MSGTable(607);
				//if (ads_getpoint(NULL,MsgBUF/*"\n>> Pick insert point <*END*> : "*/, ins_pt) != RTNORM) {
				if (GetPoint(NULL,_T("\n삽입점: "), ins_pt) != RTNORM) { 
					cpads_reco();
					return;
				}
				
				switch(flag) {
				case 1 : 
					sc_fac = 1.0;
					ro_ang = 0.0;
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
											 RTREAL, sc_fac,			// X scale
											 RTSTR, _T(""),					// Y scale      
											 RTREAL, RTD(ro_ang),		// rotation angle					
											 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				case 2 : 
					sc_fac = 1.0;
					//_MSGTable(659);
					//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
					ads_printf(_T("\n회전 각도 <0.00>: ")); 
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
											 RTREAL, sc_fac,			// X scale
											 RTREAL, sc_fac,			// Y scale
											 RTSTR, PAUSE,				// rotation angle					
											 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				case 3 : 
					ro_ang = 0.0;
					//_MSGTable(665);
					//ads_printf(MsgBUF/*"\n>> Scale factor <1> : "*/);
					ads_printf(_T("\n축척 <1>: ")); 
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
											 RTSTR, PAUSE,				// X scale
											 RTSTR, _T(""),					// Y scale      
											 RTREAL, RTD(ro_ang),		// rotation angle					
											 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				case 4 :  
					if (_tcsicmp(boname,_T("2p-s120.dwg")) == 0) 
						sc_fac = 1.0;
					else {
						if (cu_ltscl.resval.rreal == 1.0) {
							//_MSGTable(665);
							//sc_int = ads_getreal(MsgBUF/*"\n>> Scale factor <1> : "*/, &sc_fac);
							sc_int = ads_getreal(_T("\n축척 <1>: "), &sc_fac); 
						}
						else
							sc_fac = cu_ltscl.resval.rreal;
					}
					
					if ((_tcsicmp(boname,_T("2p-s105.dwg")) == 0) || (_tcsicmp(boname,_T("2p-s106.dwg")) == 0) || 
						(_tcsicmp(boname,_T("2p-s114.dwg")) == 0) || (_tcsicmp(boname,_T("2p-s115.dwg")) == 0)) { 
						_tcscpy(actgo, i_lay); 
					}
					else {
						//_MSGTable(659);
						//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
						ads_printf(_T("\n회전 각도 <0.00>: ")); 
						pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
												 RTREAL, sc_fac,				// X scale
												 RTSTR, _T(""),						// Y scale  
												 RTSTR, PAUSE,					// rotation angle					
												 RTNONE);
						ads_cmd(pCmdList);
						ads_relrb(pCmdList);
					}
					break;
				case 5 : 
					//_MSGTable(665);
					//sc_int = ads_getreal(MsgBUF/*"\n>> Scale factor <1> : "*/, &sc_fac);
					sc_int = ads_getreal(_T("\n축척 <1>: "), &sc_fac); 
					if (!sc_fac)
						sc_fac = 1.0;
					//_MSGTable(659);
					//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
					ads_printf(_T("\n회전 각도 <0.00>: ")); 
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
												 RTREAL, sc_fac,				// X scale
												 RTSTR, _T(""),						// Y scale   
												 RTSTR, PAUSE,					// rotation angle					
												 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				default : 
					break;
				} // end switch
			} // if
			else 
				loop = 1;
		}

		while (loop) {
			//_MSGTable(912);
			//ads_printf(MsgBUF/*"\n>> This block insert to %s layer."*/, i_lay);
			ads_initget(8,_T("Layer Color LType Quit")); 
			//if ((retcode = ads_getpoint(NULL,"\n>> Layer/Color/LType/Quit/<Insert point> : ", cmd)) < 0) {
			if ((retcode = GetPoint(NULL,_T("\n레이어(L)/색상(C)/선유형(LT)/종료(Q)/<삽입점>: "), cmd)) < 0) {       
				if (retcode == RTKWORD && ads_getinput(get_key) == RTNORM) {
					if (!_tcsicmp(get_key, _T("Layer")))  
						type_case = 1;
					if (!_tcsicmp(get_key, _T("Color")))  
						type_case = 2;
					if (!_tcsicmp(get_key, _T("LType")))  
						type_case = 3;
					if (!_tcsicmp(get_key, _T("Quit")))   
						type_case = 4;
				}
			}
			else
				type_case = 0;
			
			switch(type_case) {
			case 0 : 
				Cpoint(ins_pt,cmd);
				switch(flag) {
				case 1 : 
					sc_fac = 1.0;
					ro_ang = 0.0;
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt,  
												 RTREAL, sc_fac,				// X scale
												 RTSTR, _T(""),						// Y scale  
												 RTREAL, RTD(ro_ang),			// rotation angle					
												 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				case 2 : 
					sc_fac = 1.0;
					//_MSGTable(659);
					//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
					ads_printf(_T("\n회전 각도 <0.00>: "));  
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
												 RTREAL, sc_fac,				// X scale
												 RTSTR, _T(""),						// Y scale  
												 RTSTR, PAUSE,			// rotation angle					
												 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				case 3 : 
					ro_ang = 0.0;
					//_MSGTable(665);
					//ads_printf(MsgBUF/*"\n>> Scale factor <1> : "*/);
					ads_printf(_T("\n축척 <1>: "));  
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt,  
												 RTSTR, PAUSE,				// X scale
												 RTSTR, _T(""),						// Y scale  
												 RTREAL, RTD(ro_ang),			// rotation angle					
												 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				case 4 : 
					if (_tcsicmp(boname,_T("2p-s120.dwg")) == 0)  
						sc_fac = 1.0;
					else {
						if (cu_ltscl.resval.rreal == 1.0) {
							//_MSGTable(665);
							//sc_int = ads_getreal(MsgBUF/*"\n>> Scale factor <1> : "*/, &sc_fac);
							sc_int = ads_getreal(_T("\n축척 <1>: "), &sc_fac);  
						}
						else
							sc_fac = cu_ltscl.resval.rreal;
					}
					if ((_tcsicmp(boname,_T("2p-s105.dwg")) == 0) || (_tcsicmp(boname,_T("2p-s106.dwg")) == 0) ||  
						(_tcsicmp(boname,_T("2p-s114.dwg")) == 0) || (_tcsicmp(boname,_T("2p-s115.dwg")) == 0)) {  
						_tcscpy(actgo, i_lay); 
					}
					else {
						//_MSGTable(659);
						//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
						ads_printf(_T("\n회전 각도 <0.00>: ")); 
						pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
														 RTREAL, sc_fac,				// X scale
														 RTSTR, _T(""),						// Y scale   
														 RTSTR, PAUSE,			// rotation angle		 			
														 RTNONE);
						ads_cmd(pCmdList);
						ads_relrb(pCmdList);
					}
					break;
				case 5 : 
					//_MSGTable(665);
					//sc_int = ads_getreal(MsgBUF/*"\n>> Scale factor <1> : "*/, &sc_fac);
					sc_int = ads_getreal(_T("\n축척 <1>: "), &sc_fac);  
					if (!sc_fac)
						sc_fac = 1.0;
					//_MSGTable(659);
					//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
					ads_printf(_T("\n회전 각도 <0.00>: "));  
					pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt,  
														 RTREAL, sc_fac,				// X scale
														 RTSTR, _T(""),						// Y scale   
														 RTSTR, PAUSE,			// rotation angle					
														 RTNONE);
					ads_cmd(pCmdList);
					ads_relrb(pCmdList);
					break;
				case 10 : 
					//Ret = ads_getreal("\n>> Scale Factor <1.0> : ", &InScale);
					Ret = ads_getreal(_T("\n축척 <1>: "), &InScale);  
					switch(Ret) {
					case RTERROR : 
					case RTCAN : 
						cpads_reco(); 
						return; 
					case RTNONE :
						InScale = 1.0;
						//ads_printf("\n>> Rotation Angle <0.00> : ");
						ads_printf(_T("\n회전 각도 <0.00>: ")); 
						pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
														 RTREAL, InScale,				// X scale
														 RTSTR, _T(""),						// Y scale       
														 RTSTR, PAUSE,			// rotation angle					
														 RTNONE);
						ads_cmd(pCmdList);
						ads_relrb(pCmdList);
						break;                                                  
					case RTNORM  :
						//ads_printf("\n>> Rotation Angle <0.00> : ");
						ads_printf(_T("\n회전 각도 <0.00>: ")); 
						pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt,        
														 RTREAL, InScale,				// X scale
														 RTSTR, _T(""),						// Y scale       
														 RTSTR, PAUSE,			// rotation angle					
														 RTNONE);
						ads_cmd(pCmdList);
						ads_relrb(pCmdList);
						break;
					}
					break;
					default : 
						break;
                 }
				 loop = 0;
				 break;
          case 1 : 
			  get_layer(_T("LAYER"),i_lay,_T("S"));  
			  _tcscpy(i_lay, CommonTable[GetLayerPos].List); 
			  ads_command(RTSTR, _T("-layer"),RTSTR,_T("s"),RTSTR,i_lay,RTSTR,_T(""),0); 
			  break;
          case 2 : 
			  argList = ads_buildlist(RTSTR,_T("acad_colordlg"), RTSHORT,libcolor, 0); 
			  rc = ads_invoke(argList, &rslt);
			  if ((rc != RTNORM) || (rslt == NULL))
				  ads_alert(_T("\nACAD_COLORDLG Function call failed.")); 
			  else if ( rslt->resval.rint >= 0 && rslt->resval.rint <= 256)
				  libcolor = rslt->resval.rint;
			  ads_relrb(argList);
			  //ads_relrb(rslt);
			  set_color((short)libcolor);
			  break;
          case 3 : 
			  get_layer(_T("LTYPE"),_T("CONTINUOUS"),_T("S")); 
			  _tcscpy(i_lin, CommonTable[GetLayerPos].List); 
			  ads_command(RTSTR,_T("-linetype"),RTSTR,_T("s"),RTSTR,i_lin,RTSTR,_T(""),0); 
			  break;
          case 4 : 
			  loop = 0; 
			  break;
          default : 
			  break;
        }
      } // while end

      if (_tcsicmp(libmsgof,_T("0\0")) == 0)  
		  loop1 = 0;
      if (_tcsicmp(actgo,_T("\0")) != 0)  
		  loop1 = 0;
      if (_tcsicmp(OptionMessage, _T("1")) == 0)  
		  loop1 = 1;
      while (loop1) {
		  ads_initget(RSG_OTHER,_T("Copy mIrror Move Rotate Scale Undo Quit"));  
		  //if ((retcode=ads_getkword("\n>> Copy/mIrror/Move/Rotate/Scale/Undo/<Quit> : ", get_key)) == RTNORM) {
		  if ((retcode=ads_getkword(_T("\n복사(C)/반사(I)/이동(M)/회전(R)/축척(S)/취소(U)/종료(Q): "), get_key)) == RTNORM) {   
			  if (!_tcsicmp(get_key, _T("Copy")))    
				  type_case = 1;
			  if (!_tcsicmp(get_key, _T("mIrror")))  
				  type_case = 2;
			  if (!_tcsicmp(get_key, _T("Move")))    
				  type_case = 3;
			  if (!_tcsicmp(get_key, _T("Rotate")))  
				  type_case = 4;
			  if (!_tcsicmp(get_key, _T("Scale")))   
				  type_case = 5;
			  if (!_tcsicmp(get_key, _T("Undo")))    
				  type_case = 6;
			  if (!_tcsicmp(get_key, _T("Quit")))    
				  type_case = 7;
			  
			  ads_entlast(last_sel);
			  rblist_list = ads_entget(last_sel);
			  Spoint = assoc(rblist_list, 10);
			  ins_pt[0] = Spoint->resval.rpoint[0];
			  ins_pt[1] = Spoint->resval.rpoint[1];
			  ins_pt[2] = Spoint->resval.rpoint[2];

			  switch(type_case) {
			  case 1: 
				  pnt = 1;
				  if (ads_entlast(ss) != RTNORM) {
					  //_MSGTable(381);
					  //ads_printf(MsgBUF/*"entity not found"*/);
					  ads_printf(_T("<*ERROR*> 엔티티를 찾을 수 없습니다."));  
				  }
				  while (pnt) {
					  //_MSGTable(383);
					  //if ((r_pt2 = ads_getpoint(ins_pt,MsgBUF/*"\n>> Second point of displacement [2.P] : "*/,pt2)) != RTNORM) {
					  if ((r_pt2 = GetPoint(ins_pt,_T("\n변위점: "),pt2)) != RTNORM) {   
						  cpads_reco();
						  ads_relrb(rblist_list);
						  return;
					  }
					  if (r_pt2 != 0) {
						  //_MSGTable(383);
						  //ads_getpoint(ins_pt,MsgBUF/*"\n>> Second point of displacement [2.P] : "*/, pt2);
						  GetPoint(ins_pt,_T("\n변위점: "), pt2);  
						  cpads_reco();
						  ads_relrb(rblist_list);
						  return;
					  }
					  ads_command(RTSTR, _T("copy"), RTENAME, ss, RTSTR, _T(""), RTPOINT, ins_pt, RTPOINT, pt2, RTNONE);  
				  }
				  break;
			  case 2: 
				  //_MSGTable(913);
				  //ads_printf(MsgBUF/*"\n>> First point of mirror line [1.P] : "*/);
				  ads_printf(_T("\nMirror선의 첫번째 점: "));  
				  ads_command(RTSTR, _T("mirror"), RTSTR, _T("l"), RTSTR, _T(""),RTSTR, PAUSE,RTSTR, PAUSE,RTSTR, _T("y"),RTNONE);  
				  break;
			  case 3: 
				  //_MSGTable(383);
				  //ads_printf(MsgBUF/*"\n>> Second point of displacemenr [2.P] : "*/);
				  ads_printf(_T("\nMirror선의 두번째 점: ")); 
				  ads_command(RTSTR, _T("move"), RTSTR, _T("l"), RTSTR, _T(""), RTPOINT, ins_pt, RTSTR, PAUSE,RTNONE); 
				  break;
			  case 4: 
				  //_MSGTable(659);
				  //ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
				  ads_printf(_T("\n회전 각도 <0.00>: ")); 
				  ads_command(RTSTR, _T("rotate"), RTSTR, _T("l"), RTSTR, _T(""), RTPOINT, ins_pt, RTSTR, PAUSE,RTNONE); 
				  break;
			  case 5: 
				  //_MSGTable(665);
				  //ads_printf(MsgBUF/*"\n>> Scale factor <1.0> : "*/);
				  ads_printf(_T("\n축척 <1>: ")); 
				  ads_command(RTSTR, _T("scale"), RTSTR, _T("l"), RTSTR, _T(""), RTPOINT, ins_pt, RTSTR, PAUSE, RTNONE); 
				  break;
			  case 6: 
				  ads_command(RTSTR, _T("u"), RTNONE); 
				  ads_redraw(NULL, 0);
				  break;
			  case 7: 
				  type_case = 0;
				  break;
			  default : 
				  break;
			  }
			  ads_relrb(rblist_list);
			  //ads_relrb(Spoint);
		  }
		  
		  loop1 = 0;
		  sc_fac = 1.0;
      }
    }
    
	if (_tcsicmp(actgo,_T("\0")) != 0) { 
		set_var_int(_T("ATTDIA"),1); 
		ads_command(RTSTR, _T("-layer"),RTSTR,_T("s"),RTSTR,actgo,RTSTR,_T(""),0); 
		//_MSGTable(659);
		//ads_printf(MsgBUF/*"\n>> Rotation angle <0.00> : "*/);
		ads_printf(_T("\n회전 각도 <0.00>: ")); 
		pCmdList = ads_buildlist(RTSTR, _T("insert"), RTSTR, nbname, RTPOINT, ins_pt, 
								 RTREAL, sc_fac,				// X scale
								 RTSTR, _T(""),						// Y scale    
								 RTSTR, PAUSE,					// rotation angle					
								 RTNONE);
		ads_cmd(pCmdList);
		ads_relrb(pCmdList);
    }

    cpads_reco();  
}
