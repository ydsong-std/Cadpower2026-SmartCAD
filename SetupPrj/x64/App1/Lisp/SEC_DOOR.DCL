
sec_door : dialog {
  label = "SECTION DOOR";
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
	 label = "Sill Line";
	 key   = "sill_key";
      }
      : boxed_row {
	: button {
	   label = "LAYER";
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
	 label = "Openning...";
	 : edit_box {
	    label = "Height:";
	    key   = "op_width";
	    edit_width = 8;
	    edit_limit = 5;
	 }
	 : edit_box {
	    label = "Direction<Angle>:";
	    key   = "op_dir";
	    edit_width = 8;
	    edit_limit = 8;
	 }
      }
      : boxed_column {
	 label = "Frame...";
	 : edit_box {
	    label = "Width:";
	    key   = "fr_width";
	    edit_width = 8;
	    edit_limit = 5;
	 }
	 : edit_box {
	    label = "Margin:";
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