
dcl_settings : default_dcl_settings { audit_level = 0; }

cur_box : dialog {
  aspect_ratio = 0;
  label = "커튼 박스 그리기";
//  initial_focus = "ucsp_front";
  : row {
    : column {
      key = "curt_img";
      : image_button {
	key	     = "cur_1";
	width	     = 7;
	aspect_ratio = 1.0;
	color	     = 0;
	allow_accept = true;
      }
      : image_button {
	key	     = "cur_2";
	width	     = 7;
	aspect_ratio = 1.0;
	color	     = 0;
	allow_accept = true;
      }
      : image_button {
	key	     = "cur_3";
	width	     = 7;
	aspect_ratio = 1.0;
	color	     = 0;
	allow_accept = true;
      }
      : image_button {
	key	     = "cur_4";
	width	     = 7;
	aspect_ratio = 1.0;
	color	     = 0;
	allow_accept = true;
      }
    }
    :column {
       : toggle {
	  label    = "회전";
	  mnemonic = "R";
	  key	   = "tog_rot1";
       }
       : boxed_radio_row {
	 key = "wd_st";
	 : radio_button {
	   label    = "목재";
	   mnemonic = "W";
	   key	    = "cur_wood";
	 }
	 : radio_button {
	   label    = "철재";
	   mnemonic = "S";
	   key	    = "cur_steel";
	 }
      }
      :boxed_column {
	 label = "커튼 박스 크기";
	 : edit_box {
	    label    = "목 : ";
	    mnemonic = "i";
	    key      = "cu_wd";
	    width    = 3;
	 }
	 : edit_box {
	    label    = "높이: ";
	    mnemonic = "H";
	    key      = "cu_ht";
	    width = 3;
	 }
      }
      :boxed_column {
	 label = "천장";
	 : edit_box {
	    label    = "높이: ";
	    mnemonic = "e";
	    key      = "ce_ht";
	    width    = 3;
	 }
	 : edit_box {
	    label    = "간격 : ";
	    mnemonic = "p";
	    key      = "ce_sp";
	    width    = 3;
	 }  // edit_box
      }  //boxed_column
    }
  }
  : boxed_row {
    : button {
       label = "레이어";
       key   = "cur_layer";
    }
    : text_part{
      key="cur_lay_txt";
      width=5;
    }
  }
  spacer_1;
  ok_cancel;
}
