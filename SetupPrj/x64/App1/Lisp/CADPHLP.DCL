//-------------------------------------------------------------------------//
// CADPOWER Help Dialog Box. -- CADPHLP.DCL
// 1995.5.17.
//-------------------------------------------------------------------------//

dcl_settings : default_dcl_settings { audit_level = 0;}

slide_help : dialog {
   label = "CADPOWER HELP";
   : column
   {
      : list_box
      {
         label        = "";
         key          = "help_list";
         width        = 55;
         height       = 12;
         allow_accept = true;
      }
      :boxed_column{
         :row{
            spacer;
            :image_button
            {
               fixed_width =true;
               color       =white;
               key         ="help_image1";
               height      =8.0;
               aspect_ratio=1.4;
               allow_accept=false;
            }
            :image_button
            {
               fixed_width =true;
               color       =white;
               key         ="help_image2";
               height      =8.0;
               aspect_ratio=1.4;
            }
            spacer;
         }
//      }
      :row{
        :spacer{
           width=4;
        }
         :text{
            key="text1";
            width=25;
            horizontal_alignment=centered;
         }
        :spacer{
           width=2;
        }
         :text{
            key="text2";
            width=25;
            horizontal_alignment=centered;
         }
        :spacer{
           width=2;
        }
      }
    }
   }
   spacer;
   spacer;
   spacer;
   :row{
      :spacer{
         width=5;
      }
      :button{
         label      ="Previous";
         key        ="prev";
         mnemonic   ="P";
         fixed_width=true;
         width      =10;

      }
      :spacer{
         width=5;
      }
      :button{
         label      ="Next";
         key        ="next";
         mnemonic   ="N";
         fixed_width=true;
         width      =10;
      }
      :spacer{
         width=5;
      }
      ok_only;
      :spacer{
         width=10;
      }
   }
   spacer;
   spacer;
}


no_slide_help : dialog {
   label = "CADPOWER HELP";
   : column
   {
      : list_box
      {
         label        = "";
         key          = "help_list";
         width        = 55;
         height       = 24;
         allow_accept = true;
      }
   }
   spacer;
   spacer;
   ok_only;
}
