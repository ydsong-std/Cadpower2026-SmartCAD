

num_1 : dialog {
  label = " 숫자 배열 ";
  initial_focus = "k_start";
  : row {
    : column {
	: icon_image { key = "k_num_img1"; width = 15; aspect_ratio = 0.75;}
	: radio_button {
	    label = "숫자 타입";
	    key   = "key_num";
	}
	: radio_button {
	    label = "문자 타입";
	    key   = "key_alp";
	}
	: edit_box {
	    label = "시작:";
	    key   = "k_start";
	    edit_width = 5;
	    edit_limit = 5;
	}
	: edit_box {
	    label = "끝  :";
	    key   = "k_end";
	    edit_width = 5;
	    edit_limit = 5;
	}
    }
    : column {
       : edit_box {
	 label = "증가  :";
	 key = "ed_ic";
	 edit_width = 7;
	 edit_limit = 6;
       }
       : edit_box {
	 label = "문자 높이:";
	 key = "ed_ht";
	 edit_width = 7;
	 edit_limit = 6;
       }
       :text{
	label = "-- 숫자---";
       }
       : edit_box {
	 label = "간격:";
	 key   = "ed_dst";
	 edit_width = 5;
	 edit_limit = 5;
       }
       : edit_box {
	 label = "각도   :";
	 key   = "ed_ang";
	 edit_width = 5;
	 edit_limit = 5;
       }
       : button {
	 label = "점 입력 ";
	 key   = "bt_ip";
	 mnemonic = "I";
         is_default = true;
       }
       : button {
	 label = "자동 입력 ";
	 key   = "bt_cp";
	 mnemonic = "I";         
         is_cancel = true;
       }
       : boxed_row {
	 : button {
	    label = "레이어";
	    key   = "na_layer";
	 }
	 : text_part{
	   key="na_lay_txt";
	   width=5;
	 }
       }
    }
  }
  spacer_1;  spacer_1; 
}

