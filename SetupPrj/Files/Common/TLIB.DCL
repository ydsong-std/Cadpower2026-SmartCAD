//tlib.dcl
dcl_settings : default_dcl_settings { audit_level = 0; }
tlib : dialog  {
     aspect_ratio = 0;
     label = "문자 라이브러리";
     : row {
         : list_box {
           label = "문자 내용                                     정렬 크기 문자유형";
           key = "fp_list";
           width =  47;
           height = 10;
           allow_accept = true;
		   tabs = "30 33 36";
         }
     }
     :row{
       : column {
         label="삽입 문자 설정";
         : edit_box{
               key="name_1";
               label="문자 내용 : ";
               allow_accept = true;
               edit_width=30;
	       edit_limit=30;
               mnemonic = "N";
         }
            : radio_row {
		:text_part {
                   label="문자 정렬 : ";
		}
                : radio_button {
                    label      = "좌측";
                    key        = "left";
                    mnemonic = "F";
                }
                : radio_button {
                    label      = "중간";
                    key        = "cen";
                    mnemonic = "F";
                }
                : radio_button {
                    label      = "가운데";
                    key        = "mid";
                    mnemonic = "F";
                }
                : radio_button {
                    label      = "우측";
                    key        = "right";
                    mnemonic = "F";
                }
            }

         :row{
         : edit_box{
               key="t_h";
               label="문자 높이 : ";
               allow_accept = true;
               edit_width=5;
               edit_limit=5;
               mnemonic = "H";
			   width=25;
         }
         : popup_list{
               key="t_s";
               label="문자 유형 : ";
               allow_accept = true;
               edit_width=10;
               edit_limit=10;
               mnemonic = "S";
			   width=25;
         }
         }
         :row{
         : edit_box{
               key="bt_h";
               label="문자 상자 높이 : ";
               allow_accept = true;
               edit_width=5;
               edit_limit=5;
               mnemonic = "B";
			   width=25;
         }
         : edit_box{
               key="bt_w";
               label="문자 상자 폭 : ";
               allow_accept = true;
               edit_width=5;
               edit_limit=5;
               mnemonic = "W";
			   width=25;
         }
         }
		 spacer_1;
       }
      }
       spacer_1;
      :row{
       :column{
         : row {
           : button {
             label = "추가 (A)";
             key = "add_data";
             fixed_width     = true;
             width           = 8;
             alignment = centered;
             mnemonic = "A";
           }
           : button {
             label = "삽입 (I)";
             key = "ins_data";
             fixed_width     = true;
             width           = 8;
             alignment = centered;
             mnemonic = "I";
           }
           : button {
             label = "삭제 (D)" ;
             key   = "rem_data" ;
             fixed_width     = true;
             width           = 8;
             alignment = centered;
             mnemonic = "D";
           }
            : button {
             label = "실행 (R)";
             key = "run_data";
             fixed_width     = true;
             width           = 8;
             alignment = centered;
             //is_default       = true;
             mnemonic = "R";
           }
         }
         :row {
          :toggle{
           label="상자 그리기";
           key="btd";
           width           = 8;
          }
          :toggle{
           label="상자크기 고정";
           key="fixb";
           width           = 8;
          }
           : button {
             label = "종료 (E) ";
             key = "cancel";
             fixed_width     = true;
             width           = 8;
             alignment = centered;
             is_cancel       = true;
             mnemonic = "E";
           }
         }
       }
     }
     spacer_1;
}