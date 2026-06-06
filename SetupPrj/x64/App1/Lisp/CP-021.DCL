//cp-021.dcl

dcl_settings : default_dcl_settings { audit_level = 1; }

ch_width:dialog{
 aspect_ratio=0;
 label = "CHANGE WIDTH (Line,Polyline,Arc)";
 :row{
  :column{
   :radio_button{
    key="lay_tog";
   }
   :radio_button{
    key="col_tog";
   }
   :radio_button{
    key="es_tog";
   }
  }
  :column{
   :popup_list{
    label        = "Layer";
    mnemonic     = "L";
    key          = "lay_list";
    popup_height = 5;
    width        = 21;
   }
   :popup_list{
    label        = "Color";
    mnemonic     = "C";
    key          = "col_list";
    list="1  = red\n2  = yellow\n3  = green\n4  = cyan\n5  = bule\n6  = magnate\n7  = white\n256= bylayer";
    popup_height = 5;
    width        = 21;
   }
   :text_part{
    label="Entity Select";
    key="es_run";
   }
  }
  :column{
   :edit_box{
    label        = "Width";
    mnemonic     = "W";
    key          = "lay_wid";
    width        = 3;
   }
   :edit_box{
    label        = "Width";
    mnemonic     = "i";
    key          = "col_wid";
    width        = 3;
   }
   :edit_box{
    label        = "Width";
    mnemonic     = "d";
    key          = "es_wid";
    width        = 3;
   }
  }
 }
 spacer_1;
 ok_cancel;
}

