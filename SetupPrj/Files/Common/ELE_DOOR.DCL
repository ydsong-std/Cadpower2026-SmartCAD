
ele_door : dialog {
   label = "입면문 그리기";
   : row {
      : icon_image {
	 key = "k_dr_img1";
	 width = 15;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_dr_img2";
	 width = 15;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_dr_img3";
	 width = 15;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_dr_img4";
	 width = 15;
	 aspect_ratio=0.75;
      }
   }
   : row {
      : icon_image {
	 key = "k_dr_img5";
	 width = 15;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_dr_img6";
	 width = 15;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_dr_img7";
	 width = 15;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_dr_img8";
	 width = 15;
	 aspect_ratio=0.75;
      }
   }
   : row {
      : icon_image {
	 key = "k_dr_img9";
	 width = 15;
	 aspect_ratio=0.75;
      }
      : icon_image {
	 key = "k_dr_img10";
	 width = 15;
	 aspect_ratio=0.75;
      }
      : column {
	 : boxed_row {
	    label = "문 크기";
	    : edit_box {
	       label = "높이";
	       key   = "k_dr_ht";
	       edit_width = 7;
	    }
	    : edit_box {
	       label = "폭";
	       key   = "k_dr_wd";
	       edit_width = 7;
	    }
	 }
	 : row {
	    : boxed_radio_row {
	       label = "경첩위치";
	       key   = "k_dr_hinge";
	       : radio_button {
		  label = "우측";
		  key	= "k_dr_r";
	       }
	       : radio_button {
		  label = "좌측";
		  key	= "k_dr_l";
	       }
	    }
	    : boxed_row {
	      : button {
		 label = "레이어";
		 key   = "ed_layer";
	      }
	      : text_part{
		key="ed_lay_txt";
		width=5;
	      }
	    }
	 }
      }
   }
   ok_cancel;
}
