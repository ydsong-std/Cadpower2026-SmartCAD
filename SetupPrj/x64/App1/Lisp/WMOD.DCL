dcl_settings : default_dcl_settings { audit_level = 0; }
wmod :dialog{
    label="WALL MODIFY";
    : column {
	    : column {
        : row {  //column

			: image_button {
                //label = "Cross  Trim";
                key = "cross";
				width = 13;
				height = 5;
            }
            : image_button {
                //label = " Tee  Trim ";
                key = "tee";
				width = 13;
				height = 5;
            }
            : image_button {
                //label = "Corner  Trim";
                key = "corner";
				width = 13;
				height = 5;
            }
		}
		: row {
            : image_button {
                //label = "Wall  Cap";
                key = "cap";
				width = 13;
				height = 5;
            }
            : image_button {
                //label = "Change  Wall";
                key = "change";
				width = 13;
				height = 5;
            }
            : image_button {
                key = "aa";
				width = 13;
				height = 5;
            }
        }
		}
        : boxed_column {
            label = "Current Setting";
		   :row {
			:edit_box{
			 label="Cap Distance:";
			 key="cap_d";
			 edit_limit=3;
			 edit_width=5;
			}
			space;
			:toggle{
			 label="Different Wall";
			 key="different";
			}
		   }
		  :boxed_row {
		   label="Corner Trim Type";
		   :image_button {
			key="s1";
			color=0;
			width=5.5;
			height=3;
			aspect_ratio=0.75;
		   }
		   :image_button {
			key="s2";
			color=0;
			width=5.5;
			height=3;
			aspect_ratio=0.75;
		   }
		   :image_button {
			key="s3";
			color=0;
			width=5.5;
			height=3;
			aspect_ratio=0.75;
		   }
		   :image_button {
			key="s4";
			color=0;
			width=5.5;
			height=3;
			aspect_ratio=0.75;
		   }
		   /*
		   :image_button {
			key="s5";
			color=0;
			width=5.5;
			aspect_ratio=0.75;
		   }
		   */
		  }
		  /*
		  :row {
		   :edit_box{
			label="Wall Fillet Radius:";
			key="fillet_rad";
			edit_limit=4;
			edit_width=4;
		   }
		  }
		  */

        }
    }
    spacer;
    ok_cancel_help;
    spacer;
}
