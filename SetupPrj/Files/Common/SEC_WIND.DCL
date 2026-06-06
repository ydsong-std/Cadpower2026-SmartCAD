
sec_wind : dialog {
  label = "단면창 그리기";
   : row {
      : icon_image {
	 key = "k_sw_img1";
	 width = 13;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_sw_img2";
	 width = 13;
	 aspect_ratio=0.75;
      }
   }
   : row {
      : icon_image {
	 key = "k_sw_img3";
	 width = 13;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_sw_img4";
	 width = 13;
	 aspect_ratio=0.75;
      }
   }
      : boxed_row {
	 label = "창 설정";
	 : edit_box {
	    label = "높이";
	    key   = "swin_hgt";
	    edit_width = 5;
	    edit_limit = 5;
	 }
	 : edit_box {
	    label = "각도";
	    key   = "swin_dir";
	    edit_width = 4;
	    edit_limit = 4;
	 }
      }
      : boxed_column {
	 : edit_box {
	    label = "창틀 두께";
	    key   = "swin_thk";
	    edit_width = 6;
	    edit_limit = 6;
	 }
	 : edit_box {
	    label = "슬라이드 크기";
	    key   = "swin_sld";
	    edit_width = 6;
	    edit_limit = 6;
	 }
      }
	: boxed_row {
		: button {
		label = "레이어";
		key	 = "sw_layer";
		}
		: text_part{
		key="sw_lay_txt";
		width=5;
		}
    : toggle {
	 label = "창틀선";
	 key   = "sill_key";
	}
	}
	ok_cancel;
}
