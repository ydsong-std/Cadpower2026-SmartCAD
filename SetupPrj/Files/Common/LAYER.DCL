//-------------------------------------------------------------------------//
// Layer selected dialogue box.
// 1994. 2. 8.
//-------------------------------------------------------------------------//

dcl_settings : default_dcl_settings { audit_level = 0;}

slayer : dialog {
   label = "레이어 선택";
   : column
   {
      : list_box
      {
         label        = "레이어 리스트";
         width        = 15;
         height       = 12;
         key          = "layer_lst";
         allow_accept = true;
      }
  	  //spacer;
	  //: toggle {
      //   label        = "전부 선택";
      //   key          = "all";
	  //}
      : edit_box
      {
         label        = "이름 : ";
         key          = "layer_name";
         edit_width   = 10;
         allow_accept = true;
      }
   }
   spacer_1;
   ok_cancel;
}  // end slayer

//-------------------------------------------------------------------------//

mlayer : dialog {
   label = "레이어 선택";
   : column
   {
      : list_box
      {
         label           = "레이어 리스트";
         width           = 15;
         height          = 12;
         key             = "layer_lst";
         multiple_select = true;

      }
  	  //spacer;
	  //: toggle {
      //   label        = "전부 선택";
      //   key          = "all";
	  //}
    : edit_box
      {
         label        = "이름 : ";
         key          = "layer_name";
         edit_width   = 10;
         allow_accept = true;
      }
   }
   spacer_1;
   ok_cancel;
} // end mlayer

//-------------------------------------------------------------------------//

sltype : dialog {
   label = "라인타입 선택";
   : column
   {
      : list_box
      {
         label        = "라인타입 리스트";
         width        = 15;
         height       = 12;
         key          = "lt_list";
         allow_accept = true;
      }
      : edit_box
      {
         label        = "이름 : ";
         key          = "lt_name";
         edit_width   = 10;
         allow_accept = true;
      }
   }
   spacer_1;
   ok_cancel;
} // end sltype

//-------------------------------------------------------------------------//

mltype : dialog {
   label = "라인타입 선택";
   : column
   {
      : list_box
      {
         label           = "라인타입 리스트";
         width           = 15;
         height          = 12;
         key             = "lt_list";
         multiple_select = true;
      }
      : edit_box
      {
         label        = "이름 : ";
         key          = "lt_name";
         edit_width   = 10;
         allow_accept = true;
      }
   }
   spacer_1;
   ok_cancel;
} // end mltype

//-------------------------------------------------------------------------//

sstyle : dialog {
   label = "텍스트 스타일 선택";
   : column
   {
      : list_box
      {
         label        = "텍스트 스타일 리스트";
         width        = 15;
         height       = 12;
         key          = "ts_list";
         allow_accept = true;
      }
      : edit_box
      {
         label        = "이름 : ";
         key          = "ts_name";
         edit_width   = 10;
         allow_accept = true;
      }
   }
   spacer_1;
   ok_cancel;
} // end sstyle

//-------------------------------------------------------------------------//

mstyle : dialog {
   label = "텍스트 스타일";
   : column
   {
      : list_box
      {
         label           = "텍스트 스타일 리스트";
         width           = 15;
         height          = 12;
         key             = "ts_list";
         multiple_select = true;
      }
      : edit_box
      {
         label        = "이름 : ";
         key          = "ts_name";
         edit_width   = 10;
         allow_accept = true;
      }
   }
   spacer_1;
   ok_cancel;
} // end mstyle

//-------------------------------------------------------------------------//

mblock : dialog {
   label = "블럭 선택";
   : column
   {
      : list_box
      {
         label           = "블럭 리스트";
         width           = 15;
         height          = 12;
         key             = "bk_list";
         multiple_select = true;
      }
      : edit_box
      {
         label        = "이름 : ";
         key          = "bk_name";
         edit_width   = 10;
         allow_accept = true;
      }
   }
   spacer_1;
   ok_cancel;
} // end mblock

//-------------------------------------------------------------------------//

mentity : dialog {
   label = "엔티티 선택";
   : column
   {
      : list_box
      {
         label           = "엔티티 리스트";
         width           = 15;
         height          = 12;
         key             = "et_list";
         multiple_select = true;
      }
      : edit_box
      {
         label        = "이름 : ";
         key          = "et_name";
         edit_width   = 10;
         allow_accept = true;
      }
   }
   spacer_1;
   ok_cancel;
} // end mentity

//-------------------------------------------------------------------------//

mcolor : dialog {
   label = "색상 선택";
   : column
   {
      : list_box
      {
         label           = "색상 리스트";
         width           = 15;
         height          = 12;
         key             = "cl_list";
         multiple_select = true;
      }
//      : edit_box
//      {
//         label        = "Name : ";
//         key          = "cl_name";
//         edit_width   = 10;
//         allow_accept = true;
//      }
   }
   spacer_1;
   ok_cancel;
} // end mcolor

