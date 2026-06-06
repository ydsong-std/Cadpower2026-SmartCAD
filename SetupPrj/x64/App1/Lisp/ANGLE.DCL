angle : dialog {
    label = "ANGLE DRAW";
    : row {
	: list_box {
	    label = "Steel List";
	    key = "s_list";
	    width = 18;
	    height = 6;
	    mnemonic   = "S";
	    allow_accept = true;
	}
	: column {
	    spacer_1;
	    : row {
		: boxed_column {
		    label = "Angle Size";
		    : edit_box {
			label	   = "Width      (mm):";
			key	   = "width";
			mnemonic   = "W";
			width = 2;
			alignment = left;
		    }
		    :edit_box {
			label	   = "Flange thk (mm):";
			key	   = "flange";
			mnemonic   = "F";
			width = 3;
			alignment = left;
		    }
		    :edit_box {
			label	   = "Filler Pitch   :";
			key	   = "filler";
			mnemonic   = "i";
			width = 4;
			alignment = left;
		    }
		    :toggle {
			label	   = "Axis Angle:";
			key	   = "axis";
			mnemonic   = "A";
			width = 3;
			alignment = left;
		    }
		}

	    }
	}
    }
    : row {
       : boxed_column {
	   :text { label = "Gap of Center Line"; }
	   spacer_1;
	   : edit_box {
	       label	  = "Start :";
	       key	  = "st_gab";
	       mnemonic   = "t";
	       width =4;
	   }
	   : edit_box {
	       label	  = "End   :";
	       key	  = "gab_end";
	       mnemonic   = "E";
	       width =4;
	   }
	   spacer_1;
       }
       : boxed_column {
	   : text { label = "Bolt Spec"; }
	   : edit_box {
	       label	  = "Member       :";
	       mnemonic   = "M";
	       key	  = "memb_2";
	       width	  = 3;
	       color	  = black;
	   }
	   : edit_box {
	       label	  = "Edge Dist(mm):";
	       mnemonic   = "d";
	       key	  = "edge";
	       width	  = 3;
	   }
	   : edit_box {
	       label	  = "Pitch    (mm):";
	       mnemonic   = "P";
	       key	  = "pit#1";
	       width	  = 4;
	   }
       }

    }
     ok_cancel;
}
