
slab : dialog {
   label="SLAB & BEAM DRAW";
   initial_focus = "beam_td";
   : row {
      : boxed_column {
	  label = "BEAM";
	  : edit_box {
	     label = "Distance :";
	     key   = "beam_td";
	     width = 4;
	  }
	  : edit_box {
	     label = "Height   :";
	     key   = "beam_ht";
	     width = 4;
	  }
	  : edit_box {
	     label = "Width    :";
	     key   = "beam_wd";
	     width = 4;
	  }
	  : edit_box {
	     label = "Out Width:";
	     key   = "out_ww";
	     width = 4;
	  }
      }
      : boxed_column {
	  label = "SLAB";
	  : edit_box {
	     label = "Thickness:";
	     key   = "slab_thk";
	     width = 4;
	  }
	  : edit_box {
	     label = "Out Width:";
	     key   = "slab_thk1";
	     width = 4;
	  }
	  : toggle {
	      label = "Rotate";
	      key   = "tog_rot";
	  }
      }
   }
   spacer_1;
   ok_cancel;
}

