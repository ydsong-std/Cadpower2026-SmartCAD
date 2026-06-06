
//
//    DimTChg.DCL
//
//    (C) Copyright 1993 by GUNCAD CO.
//
//    By Merlin
//    1997/11/12
//
//   Description
//
//
//
//

//dcl_settings : default_dcl_settings { audit_level = 0; }

dim_chg
: dialog 
{
	label = "Dim Textstyle";

	: text_part
	{
		label = "이 변경은 현재 도면의 디멘젼 텍스트 스타일을 ";
	}
	: text_part
	{
		label = "변경시킵니다.  계속 하시겠습니까?";
	}

	spacer_1;
	ok_cancel;
//	errtile;

}


