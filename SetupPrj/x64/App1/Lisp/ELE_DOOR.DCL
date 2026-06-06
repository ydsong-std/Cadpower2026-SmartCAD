
ele_door : dialog {
   label = "ELEVATION DOOR";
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
	    label = "Door spec";
	    : edit_box {
	       label = "Height";
	       key   = "k_dr_ht";
	       edit_width = 7;
	    }
	    : edit_box {
	       label = "Width ";
	       key   = "k_dr_wd";
	       edit_width = 7;
	    }
	 }
	 : row {
	    : boxed_radio_row {
	       label = "Hinge point";
	       key   = "k_dr_hinge";
	       : radio_button {
		  label = "R";
		  key	= "k_dr_r";
	       }
	       : radio_button {
		  label = "L";
		  key	= "k_dr_l";
	       }
	    }
	    : boxed_row {
	      : button {
		 label = "LAYER";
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