//-------------------------------------------------------------------------//
//                      User Make Block Dialogue Box                       //
//                                                                         //
//                            File   : usb.dcl                           //
//                            Date   : 1993.10.7                           //
//                            Author : Kim Y S                             //
//                                                                         //
//-------------------------------------------------------------------------//

dcl_settings : default_dcl_settings { audit_level = 0;}

usb1 : dialog {
   label        = "사용자 정의 라이브러리";
   : column
   {
      : row
      {
         : column
         {
            : row
            {
               : list_box
               {
                  label        = "블록 목록";
                  key          = "lst_blk";
                  allow_accept = true;
                  width        = 12;
                  height       = 9;
               }
               : column
               {
                  spacer_1;
                  : toggle
                  {
                     label    = "복수 선택";
                     key      = "multy";
                     mnemonic = "T";
                  }
                  : button
                  {
                     label    = "블록 삭제";
                     key      = "del_blk";
                     mnemonic = "D";
                  }
                  : boxed_column
                  {
                  label = "블록 정의";
                     : toggle
                     {
                        label    = "Oops";
                        key      = "ops";
                        mnemonic = "O";
                     }
                     : edit_box
                     {
                        label        = "이름 : ";
                        key          = "w_name";
                        edit_width   = 8;
                     }
                     : button
                     {
                        label    = "블록 생성";
                        key      = "make_blk";
                        mnemonic = "M";
                     }
                  }
               }
            }
            spacer_1;
            : boxed_column
            {
               label = "블록 삽입";
               : row
               {
                  : button
                  {
                     label      = "블록 삽입";
                     key        = "ins_blk";
                     is_default = true;
                     mnemonic   = "I";
                  }
                  : edit_box
                  {
                     label        = " :";
                     key          = "b_name";
                     edit_width   = 8;
                  }
               }
               : edit_box
               {
                  label        = "스케일     :";
                  key          = "sc_fac";
                  edit_width   = 8;
               }
               : edit_box
               {
                  label        = "회전 각도   :";
                  key          = "r_ang";
                  edit_width   = 8;
               }
               : row
               {
                  : toggle
                  {
                     label    = "복수 삽입";
                     key      = "m_ins";
                     mnemonic = "U";
                  }
               }
            } // end boxed_column
         }
         spacer_1;
         : boxed_column
         {
         label = "삽입 블록 선택";
            : row
            {
               : column
               {
                   : image_button
                   {
                       key          = "ic0";
                       color        = graphics_background;
                       allow_accept = true;
                       width        = 10;
                       aspect_ratio = 0.73;
                   }
                   : text
                   {
                       key       = "il0";
                       width     = 12;
                       alignment = centered;
                   }
               }
               : column
               {
                  : image_button
                  {
                       key          = "ic1";
                       color        = graphics_background;
                       allow_accept = true;
                       width        = 10;
                       aspect_ratio = 0.73;
                  }
                  : text
                  {
                      key       = "il1";
                      width     = 12;
                      alignment = centered;
                  }
               }
               : column
               {
                  : image_button
                  {
                       key          = "ic2";
                       color        = graphics_background;
                       allow_accept = true;
                       width        = 10;
                       aspect_ratio = 0.73;
                  }
                  : text
                  {
                      key       ="il2";
                      width     = 12;
                      alignment = centered;
                  }
               }
            }
            : row
            {
               : column
               {
                   : image_button
                   {
                       key          = "ic3";
                       color        = graphics_background;
                       allow_accept = true;
                       width        = 10;
                       aspect_ratio = 0.73;
                   }
                   : text
                   {
                       key       = "il3";
                       width     = 12;
                       alignment = centered;
                   }
               }
               : column
               {
                  : image_button
                  {
                       key          = "ic4";
                       color        = graphics_background;
                       allow_accept = true;
                       width        = 10;
                       aspect_ratio = 0.73;
                  }
                  : text
                  {
                      key       = "il4";
                      width     = 12;
                      alignment = centered;
                  }
               }
               : column
               {
                  : image_button
                  {
                       key          = "ic5";
                       color        = graphics_background;
                       allow_accept = true;
                       width        = 10;
                       aspect_ratio = 0.73;
                  }
                  : text
                  {
                      key       = "il5";
                      width     = 12;
                      alignment = centered;
                  }
               }
            }
            : row
            {
               : column
               {
                   : image_button
                   {
                       key          = "ic6";
                       color        = graphics_background;
                       allow_accept = true;
                       width        = 10;
                       aspect_ratio = 0.73;
                   }
                   : text
                   {
                       key       = "il6";
                       width     = 12;
                       alignment = centered;
                   }
               }
               : column
               {
                  : image_button
                  {
                       key          = "ic7";
                       color        = graphics_background;
                       allow_accept = true;
                       width        = 10;
                       aspect_ratio = 0.73;
                  }
                  : text
                  {
                      key       = "il7";
                      width     = 12;
                      alignment = centered;
                  }
               }
               : column
               {
                  : image_button
                  {
                       key          = "ic8";
                       color        = graphics_background;
                       allow_accept = true;
                       width        = 10;
                       aspect_ratio = 0.73;
                  }
                  : text
                  {
                      key       = "il8";
                      width     = 12;
                      alignment = centered;
                  }
               }
            }
            : row
            {
            fixed_width = true;
            alignment   = centered;
               : button
               {
                  label    = "이전";
                  key      = "prev";
                  width    = 8;
                  mnemonic = "P";
               }
               : spacer {
                  width = 2;
               }
               : button
               {
                  label    = "다음";
                  key      = "next";
                  width    = 8;
                  mnemonic = "N";
               }
            }
         }
      } // end row
      spacer_1;
     : row
     {
     alignment = centered;
     fixed_width = true;
        : button
        {
           label       = "끝내기";
           key         = "cancel";
           width       = 8;
           mnemonic    = "E";
           is_cancel   = true;
        }
     }
   }
}

//-------------------------------------------------------------------------//

usb2 : dialog {
   aspect_ratio = 0;
   label        = "사용자 정의 라이브러리";
   : column
   {
      : row
      {
         : column
         {
            : row
            {
               : list_box
               {
                  label           = "블록 목록";
                  key             = "lst_blk";
                  multiple_select = true;
                  width           = 12;
                  height          = 9;
               }
               : column
               {
                  spacer_1;
                  : toggle
                  {
                     label    = "복수 선택";
                     key      = "multy";
                     mnemonic = "T";
                  }
                  : button
                  {
                     label    = "블록 삭제";
                     key      = "del_blk";
                     mnemonic = "D";
                  }
                  : boxed_column
                  {
                  label = "블록 정의";
                     : toggle
                     {
                        label    = "Oops";
                        key      = "ops";
                        mnemonic = "O";
                     }
                     : edit_box
                     {
                        label        = "이름 : ";
                        key          = "w_name";
                        edit_width   = 8;
                     }
                     : button
                     {
                        label    = "블록 생성";
                        key      = "make_blk";
                        mnemonic = "M";
                     }
                  }
               }
            }
            spacer_1;
            : boxed_column
            {
               label = "블록 삽입";
               : row
               {
                  : button
                  {
                     label      = "블록 삽입";
                     key        = "ins_blk";
                     mnemonic   = "I";
                  }
                  : edit_box
                  {
                     label        = " :";
                     key          = "b_name";
                     edit_width   = 8;
                  }
               }
               : edit_box
               {
                  label        = "스케일     :";
                  key          = "sc_fac";
                  edit_width   = 8;
               }
               : edit_box
               {
                  label        = "회전 각도   :";
                  key          = "r_ang";
                  edit_width   = 8;
               }
               : row
               {
                  : toggle
                  {
                     label    = "복수 삽입";
                     key      = "m_ins";
                     mnemonic = "U";
                  }
               }
            } // end boxed_column
         }
         spacer_1;
         : boxed_column
         {
         label = "삽입 블록 선택";
            : row
            {
               : column
               {
                   : image_button
                   {
                       key          = "ic0";
                       color        = graphics_background;
                       width        = 10;
                       aspect_ratio = 0.73;
                   }
                   : text
                   {
                       key       = "il0";
                       width     = 12;
                       alignment = centered;
                   }
               }
               : column
               {
                  : image_button
                  {
                       key          = "ic1";
                       color        = graphics_background;
                       width        = 10;
                       aspect_ratio = 0.73;
                  }
                  : text
                  {
                      key       = "il1";
                      width     = 12;
                      alignment = centered;
                  }
               }
               : column
               {
                  : image_button
                  {
                       key          = "ic2";
                       color        = graphics_background;
                       width        = 10;
                       aspect_ratio = 0.73;
                  }
                  : text
                  {
                      key       = "il2";
                      width     = 12;
                      alignment = centered;
                  }
               }
            }
            : row
            {
               : column
               {
                   : image_button
                   {
                       key          = "ic3";
                       color        = graphics_background;
                       width        = 10;
                       aspect_ratio = 0.73;
                   }
                   : text
                   {
                       key       = "il3";
                       width     = 12;
                       alignment = centered;
                   }
               }
               : column
               {
                  : image_button
                  {
                       key          = "ic4";
                       color        = graphics_background;
                       width        = 10;
                       aspect_ratio = 0.73;
                  }
                  : text
                  {
                      key       = "il4";
                      width     = 12;
                      alignment = centered;
                  }
               }
               : column
               {
                  : image_button
                  {
                       key          = "ic5";
                       color        = graphics_background;
                       width        = 10;
                       aspect_ratio = 0.73;
                  }
                  : text
                  {
                      key       = "il5";
                      width     = 12;
                      alignment = centered;
                  }
               }
            }
            : row
            {
               : column
               {
                   : image_button
                   {
                       key          = "ic6";
                       color        = graphics_background;
                       width        = 10;
                       aspect_ratio = 0.73;
                   }
                   : text
                   {
                       key       = "il6";
                       width     = 12;
                       alignment = centered;
                   }
               }
               : column
               {
                  : image_button
                  {
                       key          = "ic7";
                       color        = graphics_background;
                       width        = 10;
                       aspect_ratio = 0.73;
                  }
                  : text
                  {
                      key       = "il7";
                      width     = 12;
                      alignment = centered;
                  }
               }
               : column
               {
                  : image_button
                  {
                       key          = "ic8";
                       color        = graphics_background;
                       width        = 10;
                       aspect_ratio = 0.73;
                  }
                  : text
                  {
                      key       = "il8";
                      width     = 12;
                      alignment = centered;
                  }
               }
            }
            : row
            {
            fixed_width = true;
            alignment   = centered;
               : button
               {
                  label    = "이전";
                  key      = "prev";
                  width    = 8;
                  mnemonic = "P";
               }
               : spacer {
                  width = 2;
               }
               : button
               {
                  label    = "다음";
                  key      = "next";
                  width    = 8;
                  mnemonic = "N";
               }
            }
         }
      } // end row
      spacer_1;
      : button
      {
         label       = "끝내기";
         key         = "cancel";
         width       = 8;
         fixed_width = true;
         alignment   = centered;
         is_cancel   = true;
         mnemonic    = "E";
      }
   }
}

//-------------------------------------------------------------------------//

bn_exist : dialog {
   label = "경고";
   : paragraph
   {
      : text_part
      {
         label = "블럭 파일이 이미 디렉토리에 존재합니다.";
      }
      : text_part
      {
         label = "새로운 블럭으로 대치하시겠습니까 ?";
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

blk_exist : dialog {
    label = "경고";
    : paragraph {
        : text_part {
            label = "블럭이 현재 도면에 존재합니다.";
        }
        : text_part {
            label = "다시 정의하시겠습니까 ?";
        }
    }
    spacer_1;
    : row {
        fixed_width = true;
        alignment = centered;
        : button {
            label = "재정의";
            mnemonic = "R";
            key = "redefine";
            width = 8;
        }
        : spacer {
            width = 2;
        }
        : default_button {
            label = "취소";
            mnemonic = "C";
            key = "none";
            width = 8;
        }
    }
} // end blk_exist

