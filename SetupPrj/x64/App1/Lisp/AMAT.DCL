//-------------------------------------------------------------------------//
// Material assign by AutoVision                                           //

dcl_settings : default_dcl_settings { audit_level = 0;}

amat : dialog {
   label = "Materials Assign";
   : row
   {
      : list_box
      {
         label  = "Color   Material name       ";
         key    = "amat_list";
		 width = 20;
      }
      : column
      {
         : boxed_column
         {
            label = "Edit item";
            : edit_box
            {
               label      = "Color   :";
               key        = "amat_col";
               edit_width = 15;
            }
            : edit_box
            {
               label      = "Material:";
               key        = "amat_mat";
               edit_width = 15;
            }
            : row
            {
               : button
               {
                  label = "Add";
                  key   = "amat_add";
               }
               : button
               {
                  label = "Del";
                  key   = "amat_del";
               }
            }
         }
         spacer_1;
         : text { key = "amat_txt"; }
         : row
         {
            : button
            {
               label = "Open...";
               key   = "amat_op";
            }
            : button
            {
               label = "Save...";
               key   = "amat_sv";
            }
         }
      }
   }
   spacer_1;
   ok_cancel;
}

