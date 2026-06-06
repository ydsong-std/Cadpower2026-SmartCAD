/*----- Header file define -----*/
#include "stdafx.h"
#include "header.h"
//#include "CpMacro.h"
//#include "swlock.h"
//#include "common.h"
//#include "80.h"
#include "dwm.h"
//#include "IsActiveCmd.h"



void move(ads_point,ads_point);
void layeroff(void);
void layeron(void);
extern void layersearch(void);  //--- R14 BY HAN

extern int GetLayerLength; // ???


extern "C"
void DoorWindowMove(void)
{
	ads_printf(_T("\n>> Door, Window Move"));  

	if (!LOCK_OK())
	{
		LOCK_ERROR_MSG(6);
		return;
	}	

	CString DwgName;
	if (isActiveCmd(DwgName)) {
		DwgName.MakeUpper();
		ads_printf(_T("\n도면 [%s]에서 이미 사용중입니다."), DwgName);  
		return;
	}

//	int ln,ln1,re;
	int ln,ln1;  //modified by iknow  

	ads_point pt1,pt2;
//	char *YesNo="N";	// by iknow...   기본 적으로 레이어 끄고.. 변수 사용안함.

	cpads_init();


//	GetLayerLength = 0;        //--- R14 BY HAN		// block by iknow

	// for(i=0;i<32;i++)       //--- R14 BY HAN
    //		ComTable[i] = malloc(sizeof(char[32])); 


//  modified by iknow (2002.03.09 요청사항)
/*
    ads_initget(0,"Y N");
    //re = ads_getkword("\n>> Layer OFF ? (Y/N) [N]: ", YesNo);
	re = ads_getkword("\n레이어를 끄겠습니까 ? <Y/N>: ", YesNo);
	switch(re){
	case RTCAN:
	case RTERROR:
		cpads_reco();
		ads_retvoid();
		return;
	case RTNORM:
		if(strcmp(strupr(YesNo),"Y")==0){
			layersearch();
			layeroff();
		}
		break;
	}
*/

	while(!ads_usrbrk())
    {
		//_MSGTable(422);	//"\n>>First corner [1.P] : "
		//if(ads_getpoint(NULL,MsgBUF,pt1) != RTNORM)
		if(GetPoint(NULL, _T("\n시작점: "),pt1) != RTNORM)  
		{   
			cpads_reco();
			ads_retvoid();
//			if(strcmp(strupr(YesNo),"Y")==0)	// by iknow.
//				layeron();
			return;
		}

		ln = ln1 = 0;
		pt2[0] = pt2[1] = pt2[2] = 0;
       
		//_MSGTable(575); //"\n>>Other  corner  [2.P]  : "
		//if(ads_getcorner(pt1,MsgBUF,pt2) != RTNORM)
		if(GetCorner(pt1,_T("\n다음점: "),pt2) != RTNORM)  
		{
			cpads_reco();
			ads_retvoid();
//			if(strcmp(strupr(YesNo),"Y")==0)	// by iknow.
//				layeron();
			return;
		}
		move(pt1,pt2);
	}
//	if(strcmp(strupr(YesNo),"Y")==0)			// by iknow.
//		layeron();
	cpads_reco();
	ads_retvoid();
}

void move(ads_point pt1,ads_point pt2)
{
	ads_name obj, ename;   //, obj1
	ads_real angle;
	ads_point spt,ept;
	struct resbuf *ess,*ess2,*ess3,*ess4,*ess5;
	int check,cnt=0;
	Adesk::Int32 len=0;
    //struct resbuf RB1;
//	char Layer1[20] = "\0";			// by iknow...  사용안함.
//	char off_lay[20][20];			// by iknow...  레이어 20개이상 될수도.
	CStringArray ConLayer, OffLayer;

	check = 0;
	angle = DTR(0.0);

    ads_ssget(_T("c"), pt1, pt2, NULL, obj);       
	ads_sslength(obj, &len);

//	modify by iknow
	TCHAR onCode[9][5]={_T("C02"), _T("C03"), _T("C04"), _T("C05"), _T("C06"), _T("C07"), _T("C08"), _T("C09"), _T("C12")};  
	TCHAR buf[256];  
	int i;	//-- by iknow... 2006.5.22 --// vc8 for scope 변경...
	for (i=0;i<9;i++)
	{
		Check_Layer(onCode[i], buf);
		ConLayer.Add(buf);
	}
//	CString wallayer, finlayer, widlayer, collayer;
//	wallayer.Format("%s", Check_Layer("C05"));
//	finlayer.Format("%s", Check_Layer("C12"));
//	widlayer.Format("%s", Check_Layer("C08"));
//	collayer.Format("%s", Check_Layer("C04"));

	for (i=0; i<(int)len; i++)
    {
	    if(ads_ssname(obj, i, ename) != RTNORM) 
			return;
		if((ess = ads_entget(ename)) == NULL)
			return; 
		if((ess2 = assoc(ess,0)) == NULL)
			return;   
		if((ess3 = assoc(ess,8)) == NULL)
			return;		// layer	attribute

		if(_tcsicmp(ess2->resval.rstring,_T("LINE")) == 0)  
		{
			if((ess4 = assoc(ess,10)) == NULL)
				return;   
			if((ess5 = assoc(ess,11)) == NULL)
				return;   

			Cpoint(spt, ess4->resval.rpoint);
		    Cpoint(ept, ess5->resval.rpoint);

//	Modify by iknow...
			for (int j=0;j<5;j++)			// 스트레치 방향 설정???
			{
				if(_tcsicmp(ConLayer[j], ess3->resval.rstring)==0)  
				{
					angle = ads_angle(spt,ept);
					check = 1;
					break;
				}
			}
//			if(wallayer.CompareNoCase(ess3->resval.rstring) == 0)
//			{
//				angle = ads_angle(spt,ept);
//				check = 1;
//			}
		}

// Modify by iknow
		bool addIt = true;
		for (int i=0;i<ConLayer.GetSize();i++)			// 벽... 아니면, 꺼야 할 목록에 더하기...
		{			
			if(_tcsicmp(ConLayer[i], ess3->resval.rstring)==0)  
			{
				addIt = false;
				break;
			}
		}		
		if(addIt)
		{
			for(int i=0;i<OffLayer.GetSize();i++)
			{
				if(_tcsicmp(OffLayer[i], ess3->resval.rstring)==0)  
				{
					addIt = false;
					break;
				}
			}
			if(addIt)
				OffLayer.Add(ess3->resval.rstring);			
		}
//
//		if(    (wallayer.CompareNoCase(ess3->resval.rstring) != 0)
//			&& (widlayer.CompareNoCase(ess3->resval.rstring) != 0)
//			&& (finlayer.CompareNoCase(ess3->resval.rstring) != 0) 
//			&& (collayer.CompareNoCase(ess3->resval.rstring) != 0) )
//		{
//			strcpy(off_lay[cnt++], ess3->resval.rstring); 
//		}	

		if(check == 1)
		{
			check = 0;			
			break;						
		}
	}
     
	com_rtstart(0, 0, 0, RTD(angle), 0, 0);
	ads_command(RTSTR,_T("snapang"), RTSTR_R,s4, 0);  
	com_rtsend();
	

	// wall과 win/door가 아닌 layer는 off
	cnt = OffLayer.GetSize();	// add by iknow

	if(cnt>0)
	{
		TCHAR buf[40];  
		struct resbuf tmp_buf;

		ads_getvar(_T("CLAYER"), &tmp_buf);  
		_tcscpy(buf, tmp_buf.resval.rstring);   
		
		for(int i=0;i<cnt;i++)
		{
//	modify by iknow			
			if(_tcsicmp(buf, OffLayer[i])==0)  
				ads_command(RTSTR,_T("-layer"),RTSTR,_T("OFF"),RTSTR,OffLayer[i],RTSTR,_T("Y"),RTSTR,_T(""),0);  
			else
				ads_command(RTSTR,_T("-layer"),RTSTR,_T("OFF"),RTSTR,OffLayer[i],RTSTR,_T(""),0);  
//			if(strcmpi(buf,off_lay[i])==0)
//				ads_command(RTSTR,"-layer",RTSTR,"OFF",RTSTR,off_lay[i],RTSTR,"Y",RTSTR,"",0);
//			else
//				ads_command(RTSTR,"-layer",RTSTR,"OFF",RTSTR,off_lay[i],RTSTR,"",0);
		}
	}
	ads_command(RTSTR,_T("stretch"),RTSTR,_T("c"),RTPOINT,pt1,RTPOINT,pt2,RTSTR,_T(""),0);  

	//ads_printf("\n>> first point of displacement:");
	ads_printf(_T("\n변위 시작점: "));  
	ads_command(RTSTR,PAUSE,0);
	//ads_printf("\n>> second point of displacement:");	
	ads_printf(_T("\n변위 다음점: "));  
	ads_command(RTSTR,PAUSE,0);                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                          
	ads_command(RTSTR,_T("snapang"), RTSTR, _T("0.0"), 0);  //--- R14 BY HAN   


	// wall과 win/door가 아닌 layer off한 것 다시 on
	if(cnt>0)
	{
		for(int i=0;i<cnt;i++)
		{
//	modify by iknow.
			ads_command(RTSTR,_T("-layer"),RTSTR,_T("ON"),RTSTR,OffLayer[i],RTSTR,_T(""),0);  
//			ads_command(RTSTR,"-layer",RTSTR,"ON",RTSTR,off_lay[i],RTSTR,"",0);
		}
	}
}


void layeroff(void)
{
	TCHAR tmp[40],buf[40];  
	int i;
	int nVer =0;
	struct resbuf tmp_buf;

	ads_getvar(_T("CLAYER"),    &tmp_buf);  
	_tcscpy(buf, tmp_buf.resval.rstring);   

	CString wallayer, finlayer, widlayer, collayer;
//	wallayer.Format("%s", Check_Layer("C05"));
//	finlayer.Format("%s", Check_Layer("C12"));
//	widlayer.Format("%s", Check_Layer("C08"));
//	collayer.Format("%s", Check_Layer("C04"));
	TCHAR chktmp[12];  
	Check_Layer(_T("C05"), chktmp);	wallayer.Format(chktmp);  
	Check_Layer(_T("C12"), chktmp);	finlayer.Format(chktmp);  
	Check_Layer(_T("C08"), chktmp);	widlayer.Format(chktmp);  
	Check_Layer(_T("C04"), chktmp);	collayer.Format(chktmp);  

	for(i=GetLayerLength-1; i>-1; i--) {  
	    _tcscpy(tmp,CommonTable[i].List);
		if((widlayer.CompareNoCase(tmp) != 0) &&
		   (wallayer.CompareNoCase(tmp) != 0) &&
		   (collayer.CompareNoCase(tmp) != 0) &&
		   (finlayer.CompareNoCase(tmp) != 0))
		{

			if(_tcsicmp(buf,tmp)==0)  
				ads_command(RTSTR,_T("-layer"),RTSTR,_T("OFF"),RTSTR,tmp,RTSTR,_T("Y"),RTSTR,_T(""),0);  
			else
				ads_command(RTSTR,_T("-layer"),RTSTR,_T("OFF"),RTSTR,tmp,RTSTR,_T(""),0);  
		}
	}
			
}

void layeron(void)
{
	TCHAR tmp[32];  
	int i;

	CString wallayer, finlayer, widlayer, collayer;
//	wallayer.Format("%s", Check_Layer("C05"));
//	finlayer.Format("%s", Check_Layer("C12"));
//	widlayer.Format("%s", Check_Layer("C08"));
//	collayer.Format("%s", Check_Layer("C04"));
	TCHAR chktmp[12];  
	Check_Layer(_T("C05"), chktmp);	wallayer.Format(chktmp);  
	Check_Layer(_T("C12"), chktmp);	finlayer.Format(chktmp);  
	Check_Layer(_T("C08"), chktmp);	widlayer.Format(chktmp);  
	Check_Layer(_T("C04"), chktmp);	collayer.Format(chktmp);  

    for(i=GetLayerLength-1; i>-1; i--) { 
	    _tcscpy(tmp,CommonTable[i].List);  
		if((widlayer.CompareNoCase(tmp) != 0) &&
		   (wallayer.CompareNoCase(tmp) != 0) &&
		   (collayer.CompareNoCase(tmp) != 0) &&
		   (finlayer.CompareNoCase(tmp) != 0))
		{
			ads_command(RTSTR,_T("-layer"),RTSTR,_T("ON"),RTSTR,tmp,RTSTR,_T(""),0);  
		}
	}
			
}



/***  R14 BY HAN
void layerprocess(void)
{
	struct resbuf *lName1,*lName2,*Table,*Com1,*Com2;

	Table = ads_tblnext("layer", 1);
	lName1 = assoc(Table, 2);
	Com1 = assoc(Table, 70); Com2 = assoc(Table, 62);
	if (Com1->resval.rint == 0 || Com1->resval.rint == 64 && Com2->resval.rint > 0)
		strcpy(ComTable[LayerLength++], lName1->resval.rstring);

	while ((Table = ads_tblnext("layer", 0)) != NULL) 
	{
		lName2 = assoc(Table, 2);
		Com1 = assoc(Table, 70); Com2 = assoc(Table, 62);
		if (Com1->resval.rint == 0 || Com1->resval.rint == 64 && Com2->resval.rint > 0)
			strcpy(ComTable[LayerLength++], lName2->resval.rstring);
	}
}
*/
