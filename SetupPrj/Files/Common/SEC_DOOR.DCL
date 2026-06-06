
sec_door : dialog {
  label = "단면문 그리기";
   : row {
      : icon_image {
	 key = "k_sd_img1";
	 width = 15;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_sd_img2";
	 width = 15;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_sd_img3";
	 width = 15;
	 aspect_ratio=0.75;
      }
   }
   : row {
      : toggle {
	 label = "문틀선";
	 key   = "sill_key";
      }
      : boxed_row {
	: button {
	   label = "레이어";
	   key	 = "sd_layer";
	   width = 15;
	}
	: text_part{
	  key="sd_lay_txt";
	  width=10;
	}
      }
   }
   : row {
      : boxed_column {
	 label = "크기";
	 : edit_box {
	    label = "높이:";
	    key   = "op_width";
	    edit_width = 8;
	    edit_limit = 5;
	 }
	 : edit_box {
	    label = "방향<각도>:";
	    key   = "op_dir";
	    edit_width = 8;
	    edit_limit = 8;
	 }
      }
      : boxed_column {
	 label = "문틀";
	 : edit_box {
	    label = "폭:";
	    key   = "fr_width";
	    edit_width = 8;
	    edit_limit = 5;
	 }
	 : edit_box {
	    label = "문위치:";
	    key   = "fr_margin";
	    edit_width = 8;
	    edit_limit = 8;
	 }
      }
   }
   spacer_1;
   ok_cancel;
}

