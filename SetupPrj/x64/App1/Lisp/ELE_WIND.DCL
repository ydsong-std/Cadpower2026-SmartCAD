
ele_wind : dialog {
  label = "ELEVATION WINDOW";
   : row {
      : icon_image {
	 key = "k_wd_img1";
	 width = 14;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_wd_img2";
	 width = 14;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_wd_img3";
	 width = 14;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_wd_img4";
	 width = 14;
	 aspect_ratio=0.75;
      }
   }
   : row {
      : icon_image {
	 key = "k_wd_img5";
	 width = 14;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_wd_img6";
	 width = 14;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_wd_img7";
	 width = 14;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_wd_img8";
	 width = 14;
	 aspect_ratio=0.75;
      }
   }
   : row {
      : icon_image {
	 key = "k_wd_img9";
	 width = 14;
	 aspect_ratio=0.75;
      }
     : boxed_column {
	: edit_box {
	   label = "Width";
	   key	 = "win_wid";
	   edit_width = 5;
	   edit_limit = 5;
	}
	: edit_box {
	   label = "Height";
	   key	 = "win_hgt";
	   edit_width = 5;
	   edit_limit = 5;
	}
     }
     : boxed_column {
	label = "Number of Case";
	: edit_box {
	   label = "X-way";
	   key	 = "x-num";
	   edit_width = 5;
	   edit_limit = 5;
	}
	: edit_box {
	   label = "Y-way";
	   key	 = "y-num";
	   edit_width = 5;
	   edit_limit = 5;
	}
     }
     : boxed_column {
	label = "Width";
	: edit_box {
	   label = "Mullion";
	   key	 = "mul_wid";
	   edit_width = 5;
	   edit_limit = 5;
	}
	: edit_box {
	   label = "Transom";
	   key	 = "trn_wid";
	   edit_width = 5;
	   edit_limit = 5;
	}
     }
  }
  : row {
     : boxed_column {
	: edit_box {
	   label = "Edge Interval";
	   key	 = "edge_int";
	   edit_width = 5;
	   edit_limit = 5;
	}
	: edit_box {
	   label = "Project Number";
	   key	 = "pro_num";
	   edit_width = 5;
	   edit_limit = 5;
	}
     }
     : boxed_column {
	: edit_box {
	   label = "Slide Width";
	   key	 = "sld_wid";
	   edit_width = 5;
	   edit_limit = 5;
	}
	: edit_box {
	   label = "Project Height";
	   key	 = "pro_hgt";
	   edit_width = 5;
	   edit_limit = 5;
	}
     }
     : boxed_column {
       : button {
	  label = "LAYER";
	  key	= "ew_layer";
       }
	   :row{
		spacer_1;
		: text_part{
			key="ew_lay_txt";
			width=10;
		}
	   }
     }
  }
  ok_cancel;
}
