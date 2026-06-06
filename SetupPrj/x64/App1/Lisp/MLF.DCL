//-------------------------------------------------------------------------//
// DWG file make to drawing entities in selected layer program
// dialogue box.
// 1993. 12. 6.
//-------------------------------------------------------------------------//

dcl_settings : default_dcl_settings { audit_level = 0;}

mlf : dialog {
   label = "파일 생성 툴";
   : column
   {
      : boxed_row
      {
      label = "파일 생성 방법...";
         : radio_button
         {
            label    = "레이어 선택";
            key      = "sel_lay";
            mnemonic = "L";
         }
         : radio_button
         {
            label    = "블럭 선택";
            key      = "sel_blk";
            mnemonic = "B";
         }
         : radio_button
         {
            label    = "엔티티 선택";
            key      = "sel_ent";
            mnemonic = "E";
         }
      }
      : row
      {
         : list_box
         {
            label           = "레이어 또는 블럭";
            key             = "dsp_list";
            width           = 12;
            multiple_select = true;
         }
         : column
         {
         key = "lst_ctrl";
            : list_box
            {
               label  = "아이템 선택";
               key    = "sel_item";
               width  = 12;
               height = 6;
               multiple_select = true;
            }
            : row
            {
               : button
               {
                  label    = "리스트 추가";
                  key      = "add_lst";
                  mnemonic = "A";
               }
               : button
               {
                  label    = "리스트 삭제";
                  key      = "del_lst";
                  mnemonic = "D";
               }
            }
            : button
            {
               label    = "객체 추가 <<";
               key      = "sel_obj";
               mnemonic = "B";
            }
         } // end column
      } // end row
      : row
      {
         : boxed_column
         {
         label = "엔티티 선택";
         key   = "ent_ctrl";
            : radio_button
            {
               label = "사각형";
               key   = "rect";
            }
            : radio_button
            {
               label = "다각형";
               key   = "poly";
            }
            : button
            {
               label = "선택 >>";
               key   = "select_ent";
            }
            : text { key = "sel_txt"; }
         } // end boxed_column
         : boxed_column
         {
            label = "DWG 생성";
            : row
            {
               : button
               {
                  label = "다른 이름으로 저장";
                  key   = "f_name";
                  mnemonic = "S";
                  width = 10;
                  fixed_width = true;
               }
               : text { 
                  width = 20;
                  key = "f_name_txt"; 
               }
            }
            : text { label = "기준점 :";}
            : row
            {
               : column
               {
                  : edit_box
                  {
                     label    = "X = ";
                     key      = "x_pt";
                     mnemonic = "X";
                  }
                  : edit_box
                  {
                     label    = "Y = ";
                     key      = "y_pt";
                     mnemonic = "Y";
                  }
                  : edit_box
                  {
                     label    = "Z = ";
                     key      = "z_pt";
                     mnemonic = "Z";
                  }
               } // end column
               : column
               {
                  : button
                  {
                     label    = "점 선택 <<";
                     key      = "pick_pt";
                     mnemonic = "P";
                  }
                  : toggle
                  {
                     label    = "Oops command";
                     key      = "oops_cmd";
                     mnemonic = "O";
                  }
               }
            } // end row
         } // end boxed_column
      } // end row
   } // end column
   spacer_1;
   ok_cancel;
} // end mlf.dcl

//-------------------------------------------------------------------------//

bn_exist : dialog {
   label = "경고";
   : paragraph
   {
      : text_part
      {
         label = "블럭이 이미 디렉토리에 존재합니다.";
      }
      : text_part
      {
         label = "새로운 블럭으로 대치하시겠습니까?";
      }
   }
   spacer_1;
   : row
   {
      fixed_width = true;
      alignment   = centered;
      : button
      {
         label    = "대치";
         Mnemonic = "R";
         key      = "yes";
         width    = 8;
      }
      : spacer {
         width = 2;
      }
      : default_button
      {
         label = "취소";
         key   = "no";
         width = 8;
      }
   }
} // end bn_exist

//-------------------------------------------------------------------------//

