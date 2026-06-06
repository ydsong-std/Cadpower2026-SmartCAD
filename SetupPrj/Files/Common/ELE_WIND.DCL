
ele_wind : dialog {
  label = "입면창 그리기";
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
	   label = "폭";
	   key	 = "win_wid";
	   edit_width = 5;
	   edit_limit = 5;
	}
	: edit_box {
	   label = "높이";
	   key	 = "win_hgt";
	   edit_width = 5;
	   edit_limit = 5;
	}
     }
     : boxed_column {
	label = "격자 설정";
	: edit_box {
	   label = "열의 수";
	   key	 = "x-num";
	   edit_width = 5;
	   edit_limit = 5;
	}
	: edit_box {
	   label = "행의 수";
	   key	 = "y-num";
	   edit_width = 5;
	   edit_limit = 5;
	}
     }
     : boxed_column {
	label = "부재폭 설정";
	: edit_box {
	   label = "세로재 폭";
	   key	 = "mul_wid";
	   edit_width = 5;
	   edit_limit = 5;
	}
	: edit_box {
	   label = "가로재 폭";
	   key	 = "trn_wid";
	   edit_width = 5;
	   edit_limit = 5;
	}
     }
  }
  : row {
     : boxed_column {
	: edit_box {
	   label = "입면선 거리";
	   key	 = "edge_int";
	   edit_width = 5;
	   edit_limit = 5;
	}
	: edit_box {
	   label = "미들창 수";
	   key	 = "pro_num";
	   edit_width = 5;
	   edit_limit = 5;
	}
     }
     : boxed_column {
	: edit_box {
	   label = "미닫이 크기";
	   key	 = "sld_wid";
	   edit_width = 5;
	   edit_limit = 5;
	}
	: edit_box {
	   label = "미들창 높이";
	   key	 = "pro_hgt";
	   edit_width = 5;
	   edit_limit = 5;
	}
     }
     : boxed_column {
       : button {
	  label = "레이어";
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
