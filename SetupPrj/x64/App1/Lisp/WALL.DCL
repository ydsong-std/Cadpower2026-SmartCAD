dcl_settings : default_dcl_settings { audit_level = 0; }
gwall_data:dialog{
	label="GLASS WALL DRAW DIALOG";
	:column	{
		:column{
			label="Glass Wall Frame";
			:boxed_row{
				:radio_button{
					label="Length";
					key="l1";
					width=10;
				}
				:radio_button{
					label="Number";
					key="n1";
					width=10;
				}
				:edit_box	{
				key="len";
				edit_limit=5;
				edit_width=5;
				}
			}
			:boxed_row{
				:edit_box	{
				label="Height :";
				key="hgt";
				edit_limit=5;
				edit_width=5;
				}
				:edit_box	{
				label="Width :";
				key="wid";
				edit_limit=5;
				edit_width=5;
				}
			}
			:space	{	height = 1;		} 
		}
		space_1;
		:row{
			label="Justify";
			:radio_button{
				label="Left";
				key="l";
				width=10;
			}
			:radio_button{
				label="Center";
				key="c";
				width=10;
			}
			:radio_button{
				label="Right";
				key="r";
				width=10;
			}
		}//row
	}//column
	space_1;
	:row{
		label="Wall Location";
		:radio_button{
			label="Outside";
			key="o";
			width=10;
		}
		:radio_button{
			label="Normal";
			key="n";
			width=10;
		}
		:radio_button{
			label="Inside";
			key="i";
			width=10;
		}
	}//row
	space_1;
	ok_cancel;
}

wall:dialog{
 label="WALL DRAW DIALOG";
 :row {
  :button{
   label="Standard Wall Type...";
   key="swdl";
  }
  :button{
   label="User Wall Type...";
   key="wdl";
  }
 }
 :row{
  label="Layer Setting";
  :button{
   label="Finish Line Layer";
   key="fin_l";
  }
  :text_part{
   key="fin_lt";
   width=5;
  }
  :button{
   label="Wall Layer";
   key="col_l";
  }
  :text_part{
   key="col_lt";
   width=5;
  }
  :button{
   label="Free Wall Layer";
   key="wal_l";
  }
  :text_part{
   key="wal_lt";
   width=5;
  }
 }
 :row{
 :boxed_column{
  label="Wall Draw Run";
  :row{
  :toggle{
    label="Message ON/OFF";
    key="msg";
  }
  :toggle{
   label="Hatch Draw";
   key="wh";
  }
  :toggle{
   label="Auto Break";
   key="ab";
  }
  }
  :button{
   label="Point Draw";
   key="pd";
  }
  :button{
   label="Center Line Select";
   key="clo";
  }
  :button{
   label="Polyline Select";
   key="p_s";
  }
  :button{
   label="Box Draw";
   key="bd";
  }
  :button{
   label="Two Point Draw";
   key="tpd";
  }
  :button{
   label="Center Line Offset Draw";
   key="cld";
  }
  :button{
   label="Column Wall Draw";
   key="cwd";
  }
 }
 :boxed_column{
  label="Wall Modify Run";
  :row{
   :button{
    label="Wall Change";
    key="wc";
   }
  }
  :toggle{
    label="Different Wall";
    key="cr_tt";
  }
  :row{
   :button{
    label="Cross Trim";
    key="cr_t";
   }
   :button{
    label="Tee Trim";
    key="te_t";
   }
  }
  :row {
   :button{
    label="Corner Trim";
    key="co_t";
   }
   :image_button {
    key="ctm1";
    color=0;
    width=6;
    aspect_ratio=0.75;
    fixed_width=true;
    fixed_height=true;
   }
  }
  :row {
   :image_button {
    key="ctm2";
    color=0;
    width=6;
    aspect_ratio=0.75;
   }
   :image_button {
    key="ctm3";
    color=0;
    width=6;
    aspect_ratio=0.75;
   }
   :image_button {
    key="ctm4";
    color=0;
    width=6;
    aspect_ratio=0.75;
   }
   :image_button {
    key="ctm5";
    color=0;
    width=6;
    aspect_ratio=0.75;
   }
  }
  :row{
   :button{
    label="Wall Cap";
    key="w_cap";
   }
   :edit_box{
    label="Cap Distance:";
    key="cap_d";
    edit_limit=3;
    edit_width=3;
   }
  }
 }
 }
 spacer_1;
 :row{
  fixed_width = true;
  alignment = centered ;
  ok_cancel;
 }
}

fwall_data1:dialog{
 label="STANDARD WALL TYPE";
 :row{
  :image_button{
    key="sw1";
    color=0;
    width=15;
    aspect_ratio=0.75;
    allow_accept=true;
  }
  :image_button{
    key="sw2";
    color=0;
    width=15;
    aspect_ratio=0.75;
    allow_accept=true;
  }
  :image_button{
    key="sw3";
    color=0;
    width=15;
    aspect_ratio=0.75;
    allow_accept=true;
  }
 }
 :row{
  :image_button{
    key="sw4";
    color=0;
    width=15;
    aspect_ratio=0.75;
    allow_accept=true;
  }
  :image_button{
    key="sw5";
    color=0;
    width=15;
    aspect_ratio=0.75;
    allow_accept=true;
  }
  :image_button{
    key="sw6";
    color=0;
    width=15;
    aspect_ratio=0.75;
    allow_accept=true;
  }
 }
 :row{
  :image_button{
    key="sw7";
    color=0;
    width=15;
    aspect_ratio=0.75;
    allow_accept=true;
  }
  :image_button{
    key="sw8";
    color=0;
    width=15;
    aspect_ratio=0.75;
    allow_accept=true;
  }
  :image_button{
    key="sw9";
    color=0;
    width=15;
    aspect_ratio=0.75;
    allow_accept=true;
  }
 }
 :row{
  :radio_button{
   label="None";
   key="f1";
  }
  :radio_button{
   label="Outside Wall";
   key="f2";
  }
  :radio_button{
   label="Inside Wall";
   key="f3";
  }
  :radio_button{
   label="Both";
   key="f4";
  }
 }
 :boxed_row{
  label="Wall Corner Trim Method";
  :row{
   :image_button{
    key="ctm1";
    color=0;
    width=6;
    aspect_ratio=0.75;
    fixed_width=true;
    fixed_height=true;
   }
   :image_button{
    key="ctm2";
    color=0;
    width=6;
    aspect_ratio=0.75;
    fixed_width=true;
    fixed_height=true;
   }
   :image_button{
    key="ctm3";
    color=0;
    width=6;
    aspect_ratio=0.75;
    fixed_width=true;
    fixed_height=true;
   }
   :image_button{
    key="ctm4";
    color=0;
    width=6;
    aspect_ratio=0.75;
    fixed_width=true;
    fixed_height=true;
   }
  }
 }
 ok_cancel;
}

fwall_data:dialog{
 label="STANDARD WALL TYPE";
 :row{
 :list_box{	 
    label = "Wall Type";
    width = 12;
//  height = 10;
//  fixed_height  = true;
    key = "list1";
    tabs = "7";
 }
 : column {
//        height = 10;
//    fixed_height  = true;
 :row
 {
	:text
	{
	key="text1";
	}
	:text
	{
	key="text2";
	}
	:text
	{
	key="text3";
	}
	
}
 :row{
  :image_button{
    key="sw1";
    color=0;
    width=12;
    aspect_ratio=0.75;
    allow_accept=true;
    height = 5;
    fixed_height  = true;
  }
  :image_button{
    key="sw2";
    color=0;
    width=12;
    aspect_ratio=0.75;
    allow_accept=true;
    height = 5;
    fixed_height  = true;
  }
  :image_button{
    key="sw3";
    color=0;
    width=12;
    aspect_ratio=0.75;
    allow_accept=true;
    height = 5;
    fixed_height  = true;
  }
  

 }
 :row
 {
	:text
	{
	key="text4";
	}
	:text
	{
	key="text5";
	}
	:text
	{
	key="text6";
	}
 }

 :row{
  :image_button{
    key="sw4";
    color=0;
    width=12;
    aspect_ratio=0.75;
    allow_accept=true;
    height = 5;
    fixed_height  = true;
  }

  :image_button{
    key="sw5";
    color=0;
    width=12;
    aspect_ratio=0.75;
    allow_accept=true;
    height = 5;
    fixed_height  = true;
  }
  :image_button{
    key="sw6";
    color=0;
    width=12;
    aspect_ratio=0.75;
    allow_accept=true;
    height = 5;
    fixed_height  = true;
  }
  

 }
 
:row
 {
	:text
	{													   
	key="text7";
	}
	:text
	{
	key="text8";
	}
	:text
	{
	key="text9";
	}

 }

 :row{
  :image_button{
    key="sw7";
    color=0;
    width=12;
    aspect_ratio=0.75;
    allow_accept=true;
    height = 5;
    fixed_height  = true;
  }
  :image_button{
    key="sw8";
    color=0;
    width=12;
    aspect_ratio=0.75;
    allow_accept=true;
    height = 5;
    fixed_height  = true;
  }
  :image_button{
    key="sw9";
    color=0;
    width=12;
    height=3;
    aspect_ratio=0.75;
    allow_accept=true;
    height = 5;
    fixed_height  = true;
  }
 }
 }//column
 } //row
 //spacer_1;
 :boxed_column
 {
 	height = 2;
 :row
 {
	:button
	{
	label="Home";
    key="home";
	width = 10;
	mnemonic = "H";
	}
	:button
	{
	label="Prev";
    key="prev";
	width = 10;
	mnemonic = "P";
	}
	:button
	{
	label="Next";
    key="next";
	width = 10;
	mnemonic = "N";
	}
	:button
	{
	label="End";
    key="end";
	width = 10;
	mnemonic = "E";
	}
}
:row
 {
	:button
	{
	label="Append";
    key="append";
	width = 10;
	mnemonic = "A";
	}
	spacer_1;
	:button
	{
	label="Modify";
    key="modify";
	width = 10;
	mnemonic = "M";
	}
	spacer_1;
	:button
	{
	label="Delete";
    key="delete";
	width = 10;
	mnemonic = "D";
	}
 }
 }
 //spacer_1;
 //ok_cancel;
:ok_cancel  : row {
	: row {	//column
		//fixed_width = true;
		alignment = centerd;
//                spacer_1;
                :ok_button      { width = 18;   } //
		:cancel_button	{ width = 18;	} //
		spacer_1;
	}}
}


wall_edit:dialog{
 label="WALL EDIT";
 : row {	//	column
 
 :column  {		 // row
 
 :boxed_row{
  label="Wall Image";
  :image{
      key="w_image";
	  fixed_width = true;
	  fixed_height = true;
      color=0;
      width=23;
      height=10;
  } // image
 } // boxed_row
 : column {
 :boxed_row{
  label="Wall Corner Trim Method";
  //width=30;
  :image_button{
    key="ctm1";
    color=0;
    width=5;
    height=3;
	aspect_ratio=0.75;
    fixed_width=true;
    fixed_height=true;
   }
   :image_button{
    key="ctm2";
    color=0;
    width=5;
    height=3;
    aspect_ratio=0.75;
    fixed_width=true;
    fixed_height=true;
   }
   :image_button{
    key="ctm3";
    color=0;
    width=5;
    height=3;
    aspect_ratio=0.75;
    fixed_width=true;
    fixed_height=true;
   }
   :image_button{
    key="ctm4";
    color=0;
    width=5;
    height=3;
    aspect_ratio=0.75;
    fixed_width=true;
    fixed_height=true;
   }
 }//boxed_row

 : column{
 : boxed_column{
    :text { label = "Center Line Offset :"; }
	:row {
	  //  :space	{width=2;}	
		:edit_box{
			 label = "(in->out)";
			 key   = "os";
			 edit_limit=10;
			 edit_width=5;
		  }
	  }
}
: boxed_column{
  :edit_box{
		label="Wall Name :";
		key="wn";
		edit_limit=10;
		edit_width=5;
	  }
	  //spacer_1;
  }
  }

  }//
}//row






:boxed_column {
  label="Wall Data List";
  //width = 60;
 // height = 60;	
    //fixed_width=true;
    //fixed_height=true;
// : row {


  :column{ 
	:concatenation{
	:spacer { width = 3;	}
	:text_part{		   label="-----------    Inside    -----------";    }
	}
    : row {
	  : concatenation {	//	  	   row
		 :text_part{
			label=" 1'st Line --------";
			width = 13;
		 }
/*		 :button{
			 label="Layer";
			 key="layer1";
			 width = 2.5;
		 }
		// :spacer { width = 2;	}
		 :edit_box{
			 key="lay1";
			 edit_limit=5;
			 edit_width=3;
		 }
*/
		 : toggle
		 {
			 key = "chk1";
		 }
		 :row
		 {
			 :radio_button
			 {
				label = "Fin";
				key = "lay1_1";
			 }
			 :radio_button
			 {
				label = "Wal";
				key = "lay1_2";
			 }
		 }
	  } //concatenation
	} // row
    :row{
	  :concatenation{
		  :edit_box{
			 label="  Thick1:";
			 key="thick1";
			 edit_limit=5;
			 edit_width=4;
			 width = 5;
		  }
		  :space{	width = 0.3;	}
		  :image_button{	
			 key="0";
			 width = 5;
		 }
		 :space{	width = 0.7;	}
		 :edit_box{
			 key="hat1";
			 edit_limit=5;
			 edit_width=4;
		 } 
	  } //concatenation
    } // row
    : row {
	   :concatenation{
		 :text_part{
			label=" 2'nd Line --------";
			width = 13;
		 }
		 : toggle
		 {
			 key = "chk2";
		 }
		 :row
		 {
			 :radio_button
			 {
				label = "Fin";
				key = "lay2_1";
			 }
			 :radio_button
			 {
				label = "Wal";
				key = "lay2_2";
			 }
		 }
	  }
	} // row
    :row{
	  :concatenation{
		  :edit_box{
			 label="  Thick2:";
			 key="thick2";
			 edit_limit=5;
			 edit_width=4;
			 width = 5;
		  }
		  :space{	width = 0.3;	}
		  :image_button{	
			 key="1";
			 width = 5;
		 }
		 :space{	width = 0.7;	}
		 :edit_box{
			 key="hat2";
			 edit_limit=5;
			 edit_width=4;
		 } 
	  } //concatenation
    } // row
	: row {
	  :concatenation{
		 :text_part{
			label=" 3'rd Line --------";
			width = 13;
		 }
		 : toggle
		 {
			 key = "chk3";
		 }
		 :row
		 {
			 :radio_button
			 {
				label = "Fin";
				key = "lay3_1";
			 }
			 :radio_button
			 {
				label = "Wal";
				key = "lay3_2";
			 }
		 }
	  }
	} // row
    :row{
	  :concatenation{
		  :edit_box{
			 label="  Thick3:";
			 key="thick3";
			 edit_limit=5;
			 edit_width=4;
			 width = 5;
		  }
		  :space{	width = 0.3;	}
		  :image_button{	
			 key="2";
			 width = 5;
		 }
		 :space{	width = 0.7;	}
		 :edit_box{
			 key="hat3";
			 edit_limit=5;
			 edit_width=4;
		 } 
	  } //concatenation
    } // row
//   }//column 
   //:spacer { width = 1;	}
//   :column{	
	: row {
	  :concatenation{
		 :text_part{
			label=" 4'th Line --------";
			width = 13;
		 }
		 : toggle
		 {
			 key = "chk4";
		 }
		 :row
		 {
			 :radio_button
			 {
				label = "Fin";
				key = "lay4_1";
			 }
			 :radio_button
			 {
				label = "Wal";
				key = "lay4_2";
			 }
		 }
	  }
	} // row
    :row{
	  :concatenation{
		  :edit_box{
			 label="  Thick4:";
			 key="thick4";
			 edit_limit=5;
			 edit_width=4;
			 width = 5;
		  }
		  :space{	width = 0.3;	}
		  :image_button{	
			 key="3";
			 width = 5;
		 }
		 :space{	width = 0.7;	}
		 :edit_box{
			 key="hat4";
			 edit_limit=5;
			 edit_width=4;
		 } 
	  } //concatenation
    } // row
    : row {
	  :concatenation{
		 :text_part{
			label=" 5'th Line --------";
			width = 13;
		 }
		 : toggle
		 {
			 key = "chk5";
		 }
		 :row
		 {
			 :radio_button
			 {
				label = "Fin";
				key = "lay5_1";
			 }
			 :radio_button
			 {
				label = "Wal";
				key = "lay5_2";
			 }
		 }
	  }
	} // row
    :row{
	  :concatenation{
		  :edit_box{
			 label="  Thick5:";
			 key="thick5";
			 edit_limit=3;
			 edit_width=3;
			 width = 5;
		  }
		  :space{	width = 0.3;	}
		  :image_button{	
			 key="4";
			 width = 5;
		 }
		 :space{	width = 0.7;	}
		 :edit_box{
			 key="hat5";
			 edit_limit=5;
			 edit_width=4;
		 } 
	  } //concatenation
    } // row
	: row {
	  :concatenation{
		 :text_part{
			label=" 6'th Line --------";
			width = 13;
		 }
		 : toggle
		 {
			 key = "chk6";
		 }
		 :row
		 {
			 :radio_button
			 {
				label = "Fin";
				key = "lay6_1";
			 }
			 :radio_button
			 {
				label = "Wal";
				key = "lay6_2";
			 }
		 }
	  }
	} // row
   :concatenation{
   :spacer { width = 3;	}
   :text_part{		   label="-----------    Outside    -----------";    }
   }
   } //column
  //////////////////////////////////////////////////////
//  }// row

  } //boxed_column
 
 }//column
 ok_cancel;
}


wall_data:dialog{						 
 label="USER WALL TYPE";
 :row{
 :boxed_column {
  label="Wall Data List";
  :row{
   :list_box{
    key="w_list";
    height = 5;
	width = 85;
	tabs  = "11 20 29 38 47 56 65 74";
   }
  }
  :row{
     :edit_box{
      label="Wall Name:";
      key="wn";
      edit_limit=10;
      edit_width=10;
     }
     :edit_box{
      label="Out F.L:";
      key="oflt";
      edit_limit=8;
      edit_width=8;
     }
     :edit_box{
      label="In F.L:";
      key="iflt";
      edit_limit=8;
      edit_width=8;
     }
  }
  :column{
     :edit_box{
      label="<1>Outside Wall Thick:";
      key="owt1";
      edit_limit=8;
      edit_width=8;
     }
     :edit_box{
      label="<2>Outside Wall Thick:";
      key="owt2";
      edit_limit=8;
      edit_width=8;
     }
     :edit_box{
      label="<3>Outside Wall Thick:";
      key="owt3";
      edit_limit=8;
      edit_width=8;
     }
     :text_part{
      label=" Center Line ----  --  --------  --  ----";
     }
     :edit_box{
      label="<3>Inside  Wall Thick:";
      key="iwt3";
      edit_limit=8;
      edit_width=8;
     }
     :edit_box{
      label="<2>Inside  Wall Thick:";
      key="iwt2";
      edit_limit=8;
      edit_width=8;
     }
     :edit_box{
      label="<1>Inside  Wall Thick:";
      key="iwt1";
      edit_limit=8;
      edit_width=8;
     }
  }
  :row{
     :button{
      label="Adddata";
      key="add_dfs";
     }
     :button{
      label="Insdata";
      key="ins_dfs";
     }
     :button{
      label="Remdata";
      key="rem_dfs";
     }
  }
 }
 : column {
 :boxed_column{
  label="Wall Image";
  :image{
      key="w_image";
      color=0;
      width=15;
      height=12;
     } // image
  } // boxed_column

 spacer_1;
  :boxed_column {
   label="Free Wall Corner Method";
     : row {
        :radio_button{
         label="Method1";
         key="m1";
         }
           :radio_button{
            label="Method2";
            key="m2";
           }
      }
    spacer_1;
    : row  {
            :radio_button{
            label="Method3";
            key="m3";
           }
           :radio_button{
            label="Method4";
            key="m4";
           }  // radio_button
       } // row
  }  // boxed_column
 }
 }
 ok_cancel;
}

wrun:dialog{
 label="WALL DRAW DIALOG";
 :row{
  :column{
   label="Wall Draw Method";
   :button{
    label="Point Draw";
    key="pd";
   }
   :button{
    label="Center Line Select";
    key="clo";
   }
   :button{
    label="Polyline Select";
    key="p_s";
   }
   :button{
    label="Box Draw";
    key="bd";
   }
   :button{
    label="Two Point Draw";
    key="tpd";
   }
   :button{
    label="Center Line Offset Draw";
    key="cld";
   }
   :button{
    label="Column Wall Draw";
    key="cwd";
   }
  }
  :column{
   label="Wall Draw Setting Method";
   :row{
    :button{
     label="Wall  Line  Layer";
     key="col_l";
    }
    :text_part{
     key="col_lt";
     width=5;
    }
   }
   :row{
    :button{
     label="Free  Wall  Layer";
     key="wal_l";
    }
    :text_part{
     key="wal_lt";
     width=5;
    }
   }
   :row{
    : space	{	width=3;	}	
    :text_part { //button
     label="Finish Line Layer :";
     //key="fin_l";
	 width=12;
    }
    :text_part{
     key="fin_lt";
     width=6;
    }
   }
   spacer_1;
   :toggle{
    label="Message ON/OFF";
    key="msg";
   }
   :toggle{
    label="Hatch Draw";
    key="wh";
   }
   :toggle{
    label="Auto Break";
    key="ab";
   }
   :edit_box{
    label="Cap Distance:";
    key="cap_d";
    edit_limit=5;
    edit_width=5;
   }
  }
 }
 spacer_1;
 :row{
  fixed_width = true;
  alignment = centered ;
  ok_cancel;
 }
}






//////////////////////////////////////////////////////////////////////////////////
wset:dialog{
 label="WALL DRAW SETTING";
 :row{
  :column{
   label="Wall Draw Setting Method";
   :row{
    :button{
     label="Wall  Line  Layer";
     key="col_l";
    }
    :text_part{	  //text_part
     key="col_lt";
     edit_width=5;
     width=5;
    }
   }
   :row{
    :button{
     label="Free  Wall  Layer";
     key="wal_l";
    }
    :text_part{		//text_part
     key="wal_lt";
     width=5;
    }
   }
   :row{
    : space	{	width=3;	}	
    :text_part{
     label="Finish Line Layer :";
     //key="fin_l";
    }
    :text_part{
     key="fin_lt";
     width=6;
    }
   }	
   spacer_1;
   :toggle{
    label="Message ON/OFF";
    key="msg";
   }
   :toggle{
    label="Hatch Draw";
    key="wh";
   }
   :toggle{
    label="Auto Break";
    key="ab";
   }
   :edit_box{
    label="Cap Distance:";
    key="cap_d";
    edit_limit=5;
    edit_width=5;
   }
 spacer;
  }
 }
 spacer;
 :row{
  fixed_width = true;
  alignment = centered ;
  ok_cancel;
 }
}



//////////////////////////////////////////////////////////////////////////////////
wset1:dialog{
 label="WALL DRAW SETTING";
 :row{
  :column{
   label="Wall Draw Setting Method";
   :row{
    :button{
     label="Finish Line Layer";
     key="fin_l";
    }
    :text_part{
     key="fin_lt";
     width=5;
    }
   }
   :row{
    :button{
     label="Wall  Line  Layer";
     key="col_l";
    }
    :edit_box{	  //text_part
     key="col_lt";
     edit_width=5;
     width=5;
    }
   }
   :row{
    :button{
     label="Free  Wall  Layer";
     key="wal_l";
    }
    :edit_box{		//text_part
     key="wal_lt";
     width=5;
    }
   }
   :edit_box{
    label="Cap Distance:";
    key="cap_d";
    edit_limit=3;
    edit_width=3;
   }
  }
  :column{
   label="Wall Draw Option";
   :toggle{
    label="Message ON/OFF";
    key="msg";
   }
   :toggle{
    label="Hatch Draw";
    key="wh";
   }
   :toggle{
    label="Auto Break";
    key="ab";
   }
   //:toggle{
   // label="Change Symbol";
   // key="cs_tt";
   //}
  }
 }
 spacer_1;
 :row{
  fixed_width = true;
  alignment = centered ;
  ok_cancel;
 }
}
///////////////////////////////////////////////////////////////////////////
wmod:dialog{
   label="WALL MODIFY DIALOG";
   :row{
    :button{
     label="Finish Line Layer";
     key="fin_l";
    }
    :text_part{
     key="fin_lt";
     width=5;
    }
   }
   :row{
    :button{
     label="Wall  Line  Layer";
     key="col_l";
    }
    :text_part{
     key="col_lt";
     width=5;
    }
   }
   :row{
    :button{
     label="Free  Wall  Layer";
     key="wal_l";
    }
    :text_part{
     key="wal_lt";
     width=5;
    }
   }
   :button{
    label="Wall Change";
    key="wc";
   }
  :toggle{
    label="Different Wall";
    key="cr_tt";
  }
  :row{
   :button{
    label="Cross Trim";
    key="cr_t";
   }
   :button{
    label="Tee Trim";
    key="te_t";
   }
  }
  :row {
   :button{
    label="Corner Trim";
    key="co_t";
   }
   :image_button {
    key="ctm1";
    color=0;
    width=6;
    aspect_ratio=0.75;
    fixed_width=true;
    fixed_height=true;
   }
  }
  :row {
   :image_button {
    key="ctm2";
    color=0;
    width=6;
    aspect_ratio=0.75;
   }
   :image_button {
    key="ctm3";
    color=0;
    width=6;
    aspect_ratio=0.75;
   }
   :image_button {
    key="ctm4";
    color=0;
    width=6;
    aspect_ratio=0.75;
   }
   :image_button {
    key="ctm5";
    color=0;
    width=6;
    aspect_ratio=0.75;
   }
  }
  :row{
   :button{
    label="Wall Cap";
    key="w_cap";
   }
   :edit_box{
    label="Cap Distance:";
    key="cap_d";
    edit_limit=3;
    edit_width=3;
   }
  }
 spacer_1;
 :row{
  fixed_width = true;
  alignment = centered ;
  ok_cancel;
 }
}

wmset:dialog{
   label="WALL MODIFY SETTING DIALOG";
   :row{
    :button{
     label="Finish Line Layer";
     key="fin_l";
    }
    :text_part{
     key="fin_lt";
     width=5;
    }
   }
   :row{
    :button{
     label="Wall  Line  Layer";
     key="col_l";
    }
    :text_part{
     key="col_lt";
     width=5;
    }
   }
   :row{
    :button{
     label="Free  Wall  Layer";
     key="wal_l";
    }
    :text_part{
     key="wal_lt";
     width=5;
    }
   }
   :row {
   :edit_box{
    label="Cap Distance:";
    key="cap_d";
    edit_limit=3;
    edit_width=3;
   }
   :toggle{
    label="Different Wall";
    key="cr_tt";
   }
   }
  :boxed_row {
   label="Corner Trim Type";
   :image_button {
    key="ctm1";
    color=0;
    width=5.5;
    aspect_ratio=0.75;
   }
   :image_button {
    key="ctm2";
    color=0;
    width=5.5;
    aspect_ratio=0.75;
   }
   :image_button {
    key="ctm3";
    color=0;
    width=5.5;
    aspect_ratio=0.75;
   }
   :image_button {
    key="ctm4";
    color=0;
    width=5.5;
    aspect_ratio=0.75;
   }
   :image_button {
    key="ctm5";
    color=0;
    width=5.5;
    aspect_ratio=0.75;
   }
  }
 :row{
  fixed_width = true;
  alignment = centered ;
  ok_cancel;
 }
}
													  