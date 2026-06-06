//
//    CPINIT.DCL
//
//    (C) Copyright 1996 by GUNCAD CO.
//
//    By Sung-Rok
//    1996/9/04
//
//   Description
//
//
//   REVISION
//
//

cpinit
: dialog {
   label = "CADPOWER START";
   : row {
     : boxed_column {
        : image {
           key = "logo";
           width = 25;
           aspect_ratio = 0.75;
           color = black;
        }
		/*
       :row{
         : text {
		label = "File Name";
		 }
		 : edit_box {
            key   = "dwgname";
            edit_width = 16;
            edit_limit = 30;
            fixed_width = true;
         }
       } // row
	   */
	   : concatenation {	  //
           	/* 	
		 : text {
		    key = "scale_text";
		    width=6;
		 }
		 */
		: text_part {
			label = "  Scale : 1/ ";
		}
		: edit_box {
			key   = "scale";
			edit_width = 5;
			edit_limit = 5;
			fixed_width = false;
		}
                :spacer_1{
                    }
                :spacer_1{
                    }
	   }
           //:spacer_1{
           //    }
	
	   : button {
		  label = "Default Setting";
		  key   = "set";
		  mnemonic = "D";
         	  //  fixed_width=true;
		  allow_accept=true;
		  //  width=13;	
		 }  
           spacer;
     }
     : boxed_column {
		width = 15;
        : text_part {
          label="Power and Power.";
        }
        : text_part {
          label="CADPOWER";
	}
        : text_part {
          label="(1997.07.20)";
        }
        : text_part {
          label="------------------------------";
        }
        : text_part {
          label="Developer:";
        }
        : text_part {
          label="GAUNCAD Institute of Tech."; //Gun CAD Tech. Lab.";
        }
        //: text_part {
        //  label="Tel. 598 - 1486";
        //}
        : text_part {
          label="------------------------------";
        }
        : text_part {
          label="Distributor:";
        }
        : text_part {
          label="GAUNCAD Co.,Ltd.";
        }
        : text_part {
          label="Tel. 584-6480"; //  http://www.ait.co.kr";
        }
        : text_part {
          label="http://www.ait.co.kr";
        }
     }
   }

   :spacer_1{
       }
   :row{
     ok_cancel;
     /*
     :button{
	  label = "New";
       	  key="newdwg";
	  mnemonic = "N";
	  //fixed_width=true;
	  allow_accept=true;
	  //width=13;
	  }
     */
     : button {
	  label = "Open Dwg";
	  key   = "opendwg";
	  mnemonic = "O";
   	  fixed_width=true;
	  allow_accept=true;
	  width=13;	
	  }
   }
      
  // ok_cancel;
}


dwg_exists : dialog {
    label ="Warning";
    : paragraph {
        : text_part {
            label ="The Drawing file already exists.";
        }
        : text_part {
            label = "Do you want to replace it?";
        }
    }
    spacer_1;
    : row {
        fixed_width = true;
        alignment = centered;
        : default_button {
            label = "Yes";
            mnemonic = /*MSG15*/"Y";
            key = "yes";
            width = 8;
        }
        : spacer {
            width = 2;
        }
        : button {
            label = "No";
            mnemonic = /*MSG17*/"N";
            key = "no";
            width = 8;
        }
    }
}



