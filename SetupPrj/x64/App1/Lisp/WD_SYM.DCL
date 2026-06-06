//-------------------------------------------------------------------------//
// Leader draw and text library dialogue box.				   //
// 1994. 1. 31. 							   //

dcl_settings : default_dcl_settings { audit_level = 0;}

symb : dialog {
   label = "개구부 심볼";
      : row
      {
	 : column
	 {
	    : list_box
	    {
	       label	    = "그룹";
	       key	    = "sym_list";
	       width	    = 10;
	       height	    = 6;
	       fixed_width  = true;
	    }
	 }
	 : column
	 {
	    label = "  심볼";
	    : image_button
	    {
	       key	    = "sym_img";
	       color	    = graphics_background;
	       allow_accept = true;
	       aspect_ratio = 0.75;
	       width	    = 9;
	       fixed_width  = true;
	    }
	    : button
	    {
	       label	= "추가";
	       key	= "add";
	       mnemonic = "A";
	       fixed_width = "true";
	    }
	    : button
	    {
	       label	= "삭제";
	       key	= "del";
	       mnemonic = "D";
	       fixed_width = "true";
	    }
	 }
	 : column
	 {
	 label = "문자역 입력";
	       : edit_box
	       {
		  label      = "심볼 문자 : ";
		  key	     = "txt";
		  mnemonic   = "T";
		  edit_width = 7;
		  edit_limit = 5;
	       }
	       : edit_box
	       {
		  label      = "문자 크기 : ";
		  key	     = "t_height";
		  mnemonic   = "H";
		  edit_width = 7;
		  edit_limit = 5;
	       }
	       : edit_box
	       {
		  label      = "심볼 크기 : ";
		  key	     = "sym_size";
		  mnemonic   = "S";
		  edit_width = 7;
		  edit_limit = 5;
	       }
//	       : popup_list
//	       {
//		  label      = "Style:";
//		  key	     = "st_list";
//		  edit_width = 10;
//	       }
	    : row
	    {
	       : edit_box
	       {
		  key	   = "_pm";
		  edit_width = 5;
		  edit_limit = 5;
	       }
	       : button
	       {
		  label    = "+";
		  key	   = "plus";
		  fixed_width = "true";
	       }
	       : button
	       {
		  label    = "-";
		  key	   = "minus";
		  fixed_width = "true";
	       }
	    }
	 } // end boxed_column
      } // end row
      : boxed_row {
	: button {
	   label = "문자 레이어";
	   key	 = "wst_layer";
	}
	: text_part{
	  key="wst_lay_txt";
	  width=5;
	}
	: button {
	   label = "심볼 레이어";
	   key	 = "wst_slayer";
	}
	: text_part{
	  key="wst_slay_txt";
	  width=5;
	}
      }
   spacer_1;
   ok_cancel;
} // end dlea.dcl

//-------------------------------------------------------------------------//
