truss : dialog {
    label = " TRUSS DRAW ";
    : row {
	: list_box {
	    label = "Steel List";
	    key = "s_list";
	    width = 25;
	    height = 4;
	    allow_accept = true;
	}
	: column {
	    : boxed_radio_row {
		label = "Steel Type";
		key   = "st_type";
		: radio_button {
		    label="H-Steel";
		    key  ="h_st";
		    allow_accept = true;
		}
		: radio_button {
		    label="L-Steel";
		    key  ="l_st";
		    allow_accept = true;
		}
		: radio_button {
		    label="C-Steel";
		    key  ="c_st";
		    allow_accept = true;
		  }  // radio_button
	      } // boxed_radio_row
	       : boxed_row {
		: boxed_column {
		    label = "Truss Lay Out";
		    : edit_box {
			label = "Length  (m)  :";
			key   = "length";
			edit_width = 4;
			edit_limit = 4;
			allow_accept = true;
			alignment = left;
		    }
		    :edit_box {
			label = "Member       :";
			key   = "memb_1";
			edit_width = 4;
			edit_limit = 4;
			allow_accept = true;
			alignment = left;
		    }
		    :edit_box {
			label = "Filler Pitich:";
			key   = "filler1";
			edit_width = 4;
			edit_limit = 4;
			allow_accept = true;
			alignment = left;
		    }
		}
		: boxed_column {
		    : edit_box {
			label = "End    Height(m):";
			key = "end_h";
			edit_width = 4;
			edit_limit = 4;
			color = black;
			allow_accept = true;
			alignment = left;
		    }
		    : edit_box {
			label = "Center Height(m):";
			key = "cen_h";
			edit_width = 4;
			edit_limit = 4;
			color = black;
			allow_accept = true;
			alignment = left;
		    }
		    : edit_box {
			label = "Center Depth (m):";
			key = "cen_d";
			edit_width = 4;
			edit_limit = 4;
			color = black;
			allow_accept = true;
			alignment = left;
		    } // edit_box
		}    // boxed_column
	    }	// row
	  }   // column
	}    // row
  : row {
    : boxed_column {
	    : radio_row {
	       key = "on_off";
	       : radio_button {
		   label = "Chord Member";
		   key	 = "tog1";
	       }
	       spacer_1;
	       spacer_1;
	       : radio_button {
		   label = "Vert & Diagonal";
		   key	 = "tog2";
	       }
	    }
	    : row {
	       :column {
		  : edit_box {
		      label = "Height:";
		      key = "hei";
		      edit_width = 10;
		      edit_limit = 10;
		  }
		  : edit_box {
		      label = "Thick :";
		      key = "thk1";
		      edit_width = 10;
		      edit_limit = 10;
		  }
	       }
	       : column {
		  : edit_box {
		      label = "   Width :";
		      key = "wid";
		      edit_width = 10;
		      edit_limit = 10;
		  }
		  : edit_box {
		      label = "   Thick :";
		      key = "thk2";
		      edit_width = 10;
		      edit_limit = 10;
		  } // edit_box
	       } //  column
	    } // ROW

	: toggle {
	    label = "Dimmension";
	    key = "dim";
	    alignment= centered;
	}
	}
      : boxed_column {
	: text {
	    label = "Bolt Spec";
	}
	: column {
	   : edit_box {
	       label = "Member       :";
	       key = "memb_2";
	       edit_width = 9;
	       edit_limit = 5;
	       color = black;
//	       allow_accept = true;
 //	       alignment = left;
	   }
	   : edit_box {
	       label = "Edge Dist(mm):";
	       key   = "edge";
	       edit_width = 9;
	       edit_limit = 5;
//	       allow_accept = true;
 //	       alignment = left;
	   }
	   : edit_box {
	       label = "Pitch    (mm):";
	       key   = "pit#1";
	       edit_width = 9;
	       edit_limit = 5;
//	       allow_accept = true;
 //	       alignment = left;
	   }
	}
       }
     }
      ok_cancel;
}
