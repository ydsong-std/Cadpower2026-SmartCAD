dcl_settings : default_dcl_settings { audit_level = 0;}

ume : dialog {
	label = "User Macro Edit";
	: row {
		  : column {
			  : list_box {
				  label  = "Command";
				  key    = "ky_LisBx";
				  width  = 20;
				  height = 13;
		          fixed_width = true;
				  //fixed_height = true;
			  }
		  }//colum
         	  : column {
		  	  : spacer {  height = 1; }
			: edit_box {
			  label   = "Edit";
			  key     = "ky_EdiBx";
			  edit_width  = 12;
			  edit_limit  = 100;
			  fixed_width = true;
			  //width = 15  ;
			}
			space_1;
			: button {
			     label = "Insert";
			     key   = "ky_Insert"; 
			     width = 15;	
			}
			: button {
			     label = "Delete";
			     key   = "ky_Del"; 
			     width = 15;	
			}
			space_1;
			: button {
			     label = "Update";
			     key   = "ky_Update"; 
			     width = 15;	
			}
			: button {
				  label = "New";
				  key   = "ky_Clear"; 
				  width = 15;
			}
			//space_1;
			//: button {
			//     label = "Save";
			//     key   = "ky_Save"; 
			//     width = 5;	
			//}

	            }//colum

	}//row


	: row {
		: text {
		  label   = "File name :";
		  key     = "ky_Pass1";
		  width = 6;
        }
		: text {
		  key     = "ky_Pass";
		  width = 25;
        }
	}

	space;
    : row{
			//:spacer	{	width = 2;	}
			: button {
			     label = "Open";
			     key   = "ky_Open"; 
			     width = 12;	
			}
	:ok_cancel : row {
		: row {
			fixed_width = true;
			alignment = centerd;
			//:spacer	{	width = 2;	}
			:ok_button	{	label = "Save";	 key   = "ky_Save"; width = 12;	}
			//:spacer	{	width = 2;	}
			:cancel_button	{	label = "Exit"; width = 12;	}
			//:spacer	{	width = 2;	}
		}
	}
	}

//	spacer_1;
//	ok_cancel;

}//main
	