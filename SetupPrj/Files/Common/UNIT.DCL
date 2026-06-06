dcl_settings : default_dcl_settings { audit_level = 0; }

unit : dialog {
  label = " 실별 면적표 그리기 ";
  :row{
	 :column{
		  :boxed_column{
		   label  = "면적표 설정";
		  :text {
			label = "실명                                 면적(㎡)                   면적(평)";
		  }   
		  : list_box {
			key    = "k_un_lst1";
			width = 30;
                        height = 3;
			tabs = "15 22";
		  }
          : edit_box {
             label = "실      명 :";
             key  = "k_un_akey1";
             edit_width = 34;
			 edit_limit = 20;
			 //width = 30;
          }
		  : row {
			  : edit_box {
				 label = "면적(㎡) :";
				 key  = "k_un_akey2";
				 edit_width = 8;
			  }
			  : edit_box {
				 label = "면적(평):";
				 key  = "k_un_akey3";
				 edit_width = 8;
			  }
		  }
		  :row {
			  : button {
				label = "추 가";
				key   = "k_un_add1";
				width = 7;
			  }
			  : button {
				label = "삭 제";
				key   = "k_un_del1";
				width = 7;
			  }
		//  }
		 // :row {
			  : button {
				label = "변 경";
				key   = "k_un_up1";
				width = 7;
			  }
			  : button {
				label = "<<면적지정";
				key   = "k_un_area1";
				width = 7;
			  }
		  }

		}
		:boxed_column{
		   label  = "실명 설정";
			  : row {
			  : popup_list {
				key    = "k_un_lst2";
				width = 20;
				height = 5;
				allow_accept = true;
			  }
			  : edit_box {
				 label = "실 명 :";
				 key  = "k_un_akey";
				 edit_width = 10;
				 edit_limit = 20;
			  }
			  }
			  :row {
				  : button {
					label = "추 가";
					key   = "k_un_add";
					width = 5;
				  }
				  : button {
					label = "삭 제";
					key   = "k_un_del";
					width = 5;
				  }
			//  }//row
			//  :row {
				  : button {
					label = "변 경";
					key   = "k_un_up";
					width = 5;
				  }
			  }
		} //boxed

	 }//	column
	 :column{
		:column{
			label = " 면 적 표 ";
			: image_button {
				   key = "unit_01";
				   height = 7;
				   aspect_ratio = 1.33;
				   color = 0;
				   allow_accept = true;
			}
		}
		spacer;
		:column{
			label = " 실    명 ";
		   : image_button {
				key = "unit_02";
				height = 7;
				aspect_ratio = 1.33;
				color = 0;
				allow_accept = true;
		   }
		}//column
	} //column
} // row
spacer;  

:column {
label   = "세부 설정";
  :row{
    : column {
      label   = "문자 속성";
      : edit_box {
        label      = "높       이 :";
        key        = "k_un_size";
        edit_width = 10;
        edit_limit = 10;
      }
      : edit_box {
        label      = "소  숫  점 :";
        key        = "k_un_pre";
        edit_width = 10;
        edit_limit = 10;
      }
      : popup_list {
         label       = "문자 유형 :";
         mnemonic    = "y";
         key         = "u_style";
         edit_width  = 10;
         fixed_width = ture;
      }
	  spacer;
    }

    :row {
	  :column {
		label   = "셀 크기";
	  :column {
		  : edit_box {
			label      = "가 로 :";
			key        = "k_un_row";
			edit_width = 10;
			edit_limit = 10;
		  }
		  : edit_box {
			label      = "세 로 :";
			key        = "k_un_col";
			edit_width = 10;
			edit_limit = 10;
		  }
	  }	 
	  spacer;
	  }
	  :column{
	  :row {
		   : button {
			  label = "문자 도면층";
			  key   = "unit_tlayer";
			  width = 15;
		   }
		   : text_part{
			 key="unit_tlay_txt";
			  width = 5;
		   }
	  }
	  :row {
		   : button {
			  label = "선 도면층";
			  key   = "unit_slayer";
			  width = 15;
		   }
		   : text_part{
			 key="unit_slay_txt";
			  width = 5;
		   }
	  } // row
	  }
	}
  }	//row
  
  spacer;
  }
  
  spacer;
  ok_cancel;
}



