//ltlib.dcl
dcl_settings : default_dcl_settings { audit_level = 0; }
ltlib : dialog  {
     aspect_ratio = 0;
     label = "지시선 문자 라이브러리";
     : row {
         : list_box {
           label = "문자 라이브러리                                              정렬    크기   문자유형";
           key = "fp_list";
           width =  68;
           height = 10;
           allow_accept = true;
		   tabs = "40 45 50";
         }
     }
     :row{
       : column {
         label="삽입 문자 설정";
         : edit_box{
               key="name_1";
               label="문자 내용 : ";
               allow_accept = true;
               edit_width=50;
               edit_limit=50;
               mnemonic = "N";
         }
        : radio_row {
          :text_part {
                label="문자 정렬 : ";
          }
        : radio_button {
                label      = "좌측";
                key        = "left";
                mnemonic = "L";
        }
        : radio_button {
                label      = "중간";
                key        = "cen";
                mnemonic = "C";
        }
        : radio_button {
                label      = "가운데";
                key        = "mid";
                mnemonic = "M";
        }
        : radio_button {
                label      = "우측";
                key        = "right";
                mnemonic = "R";
        }
        }
         :row{
         : edit_box{
               key="t_h";
               label="문자 높이 : ";
               allow_accept = true;
               edit_width=3;
               edit_limit=3;
               mnemonic = "H";
         }
		 :space{
			width = 3;
		 }
         : popup_list{
               key="t_s";
               label="문자 유형 : ";
               allow_accept = true;
               edit_width=10;
               edit_limit=10;
               mnemonic = "S";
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
             width           = 7;
             alignment = centered;
             mnemonic = "A";
           }
           : button {
             label = "삽입 (I)";
             key = "ins_data";
             fixed_width     = true;
             width           = 7;
             alignment = centered;
             mnemonic = "I";
           }
           : button {
             label = "삭제 (D)" ;
             key   = "rem_data" ;
             fixed_width     = true;
             width           = 7;
             alignment = centered;
             mnemonic = "D";
           }
            : button {
             label = "실행 (R)";
             key = "run_data";
             fixed_width     = true;
             width           = 7;
             alignment = centered;
             //is_default       = true;
             mnemonic = "R";
           }
           : button {
             label = " 종료 (E) ";
             key = "cancel";
             fixed_width     = true;
             width           = 7;
             alignment = centered;
             is_cancel       = true;
             mnemonic = "E";
           }
         }
       }
     }
     spacer_1;
}
