//-------------------------------------------------------------------------//
// Defined Key value dialogue box.
// 1995.5.11.
//-------------------------------------------------------------------------//

dcl_settings : default_dcl_settings { audit_level = 0;}

hotkey : dialog {
   label = "DEFINE HOT KEY";
   : column
   {
      : list_box
      {
         label        = "HotKey        Command";
         key          = "key_lst";
         width        = 26;
         height       = 6;
         allow_accept = true;
      }
      spacer;
      spacer;
      :row
      {
         :button{
            label               = "ADD";
            key                 = "add";
            mnemonic            = "A";
            fixed_width         = true;
            width               = 5;
         }
         :button{
            label               = "DELETE";
            key                 = "del";
            mnemonic            = "D";
            fixed_width         = true;
            width               = 8;
         }
         :button{
            label               = "MODIFY";
            key                 = "mod";
            mnemonic            = "M";
            fixed_width         = true;
            width               = 8;
         }
         :button{
            label               = "RUN";
            key                 = "run";
            mnemonic            = "R";
            fixed_width         = true;
            width               = 5;
         }
         :button{
            label               = "RELEASE";
            key                 = "rel";
            mnemonic            = "L";
            fixed_width         = true;
            width               = 9;
         }
      }
      spacer;
      spacer;
      :button{
         label="Available Hotkey List";
         key  ="hotkey";
         width=25;
      }
      :button{
         label="CADPOWER One Key List";
         key  ="onekey";
         width=25;
      }
      :boxed_column
      {
         :row{
            :text{
               label   =" Hotkey    :";
               width   =10;
               mnimonic="H";
            }
            :text{
                label=      "                  ";
                key=        "key" ;
                edit_width= 20;
            }
         }
         :edit_box{
            label=      " Command   :";
            key=        "com" ;
            edit_width= 21;
            mnemonic=   "m";
         }
      }
   }
   spacer_1;
   ok_cancel;
}

hotkey_list : dialog{
   label="HotKey List";
   :column{
      :list_box{
         label ="HotKey List";
         key   ="hk_list";
         width =20;
         height=10;
      }
      spacer;
      :boxed_column{
         :row{
            :text{
               label="HotKey : ";
               width=1;
            }
            :text{
               label="";
               key  ="sel_hk";
               width=10;
            }
         }
      }
   }
   spacer_1;
   ok_cancel;
}

onekey_list : dialog{
   label="CADPOWER One Key List";
   :column{
      :list_box{
         label ="One Key List";
         key   ="ok_list";
         width =42;
         height=15;
      }
      spacer;
      :boxed_column{
         :row{
            :text{
               label="OneKey : ";
               fixed_width=true;
               width=1;
            }
            :text{
               label="                         ";
               key  ="sel_ok";
               fixed_width=true;
               width=10;
            }
         }
      }
   }
   spacer_1;
   ok_cancel;
}
