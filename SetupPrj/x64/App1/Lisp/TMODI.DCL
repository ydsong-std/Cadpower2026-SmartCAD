

text_modify : dialog {
  label = " 문자 수정 ";
  : row {
     : boxed_column {
	label = "선택";
	: toggle
	{
	   label = "크기:";
	   key	 = "ht";
	}
	: toggle
	{
	   label = "너비 비율:";
	   key	 = "wf";
	}
	: toggle
	{
	   label = "회전 각도:";
	   key	 = "ra";
	}
	: toggle
	{
	   label = "기울기 각도:";
	   key	 = "oa";
	}
     }
     : boxed_column {
	label = "값";
	: edit_box
	{
	   key = "e_ht";
	   edit_width = 5;
	   edit_limit = 5;
	}
	: edit_box
	{
	   key = "e_wf";
	   edit_width = 5;
	   edit_limit = 5;
	}
	: edit_box
	{
	   key = "e_ra";
	   edit_width = 5;
	   edit_limit = 5;
	}
	: edit_box
	{
	   key = "e_oa";
	   edit_width = 5;
	   edit_limit = 5;
	}
     }
  }
  : boxed_column {
     label = "선택";
     : toggle {
	label = "밑줄";
	key   = "under";
     }
     : toggle {
	label = "첨자";
	key   = "case";
     }
  }
  : row {
     : boxed_column {
	: toggle
	{
	   label = "스타일";
	   key	 = "t_st";
	}
	: popup_list
	{
	   key	      = "t_style";
	   edit_width = 9;
	}
     }
     : boxed_column {
	: toggle
	{
	   label = "정렬";
	   key	 = "t_just";
	}
	: popup_list
	{
	   key	      = "t_justify";
	   edit_width = 9;
	}
     }
  }
  spacer_1;
  ok_cancel;
}
