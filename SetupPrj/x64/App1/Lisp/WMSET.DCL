wmset:dialog{
   label="WALL MODIFY SETTING DIALOG";
   /*
   :row{
    :button{
     label="Finish Line Layer";
     key="finish";
    }
    :text_part{
     key="finish_t";
     width=5;
    }
   }
   :row{
    :button{
     label="Wall  Line  Layer";
     key="wall";
    }
    :text_part{
     key="wall_t";
     width=5;
    }
   }
   :row{
    :button{
     label="Free  Wall  Layer";
     key="free";
    }
    :text_part{
     key="free_t";
     width=5;
    }
   }
   */
  :boxed_column {
    :toggle{
		 label="     Different Wall";
		 key="different";
    }
    :edit_box{
		 label="Cap Distance:";
		 key="cap_d";
		 fixed_width = true;
		 width=25;
		 edit_limit=5;
		 edit_width=5;
    }
   }
  :boxed_column {
   label="Corner Trim Type";
   : row{
	   :image_button {
		key="s1";
		color=0;
		//fixed_width = true;
		fixed_height = true;
		width=5;
		height=3;
		aspect_ratio=0.75;
	   }
	   :image_button {
		key="s2";
		color=0;
		//fixed_width = true;
		fixed_height = true;
		width=5;
		height=3;
		aspect_ratio=0.75;
	   }
   //}
   //: row {
	   :image_button {
		key="s3";
		color=0;
		//fixed_width = true;
		fixed_height = true;
		width=5;
		height=3;
		aspect_ratio=0.75;
	   }
	   :image_button {
		key="s4";
		color=0;
		//fixed_width = true;
		fixed_height = true;
		width=5;
		height=3;
		aspect_ratio=0.75;
	   }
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
  :row{
    alignment = centered ;
    ok_cancel;
  }
}
