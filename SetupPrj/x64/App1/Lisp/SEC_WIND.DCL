
sec_wind : dialog {
  label = "SECTION WINDOW";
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
	 label = "Window";
	 : edit_box {
	    label = "Height";
	    key   = "swin_hgt";
	    edit_width = 5;
	    edit_limit = 5;
	 }
	 : edit_box {
	    label = "Angle";
	    key   = "swin_dir";
	    edit_width = 4;
	    edit_limit = 4;
	 }
      }
      : boxed_column {
	 : edit_box {
	    label = "Thickness of Frame";
	    key   = "swin_thk";
	    edit_width = 6;
	    edit_limit = 6;
	 }
	 : edit_box {
	    label = "Height of Slide";
	    key   = "swin_sld";
	    edit_width = 6;
	    edit_limit = 6;
	 }
      }
	: boxed_row {
		: button {
		label = "LAYER";
		key	 = "sw_layer";
		}
		: text_part{
		key="sw_lay_txt";
		width=5;
		}
    : toggle {
	 label = "Sill Line";
	 key   = "sill_key";
	}
	}
	ok_cancel;
}
