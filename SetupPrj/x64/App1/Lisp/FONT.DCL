//-------------------------------------------------------------------------//
// FONT program dialogue box.
// 1997. 2. 26.
//-------------------------------------------------------------------------//

dcl_settings : default_dcl_settings { audit_level = 0;}

font : dialog {
   label = "FONT UTILITY";
   : column
   {
		spacer;
		: image_button
        {
			key          = "font_acad";
			width        = 30;
			height        = 1.5;
			color        = 253;
			is_tab_stop  = true;
			alignment    = centered;
			aspect_ratio = 0.75;
		    fixed_width  = true;
		}
		spacer;
		: image_button
        {
			key          = "font_cadp";
			width        = 30;
			height        = 1.5;
			color        = 253;
			is_tab_stop  = true;
			alignment    = centered;
			aspect_ratio = 0.75;
		    fixed_width  = true;
		}
		spacer;
		: image_button
        {
			key          = "font1";
			width        = 30;
			height        = 1.5;
			color        = 253;
			is_tab_stop  = true;
			alignment    = centered;
			aspect_ratio = 0.75;
		    fixed_width  = true;
		}
		spacer;
		: image_button
        {
			key          = "font2";
			width        = 30;
			height        = 1.5;
			color        = 253;
			is_tab_stop  = true;
			alignment    = centered;
			aspect_ratio = 0.75;
		    fixed_width  = true;
		}
		spacer;
		: image_button
        {
			key          = "font3";
			width        = 30;
			height        = 1.5;
			color        = 253;
			is_tab_stop  = true;
			alignment    = centered;
			aspect_ratio = 0.75;
		    fixed_width  = true;
		}
		spacer;
		: image_button
        {
			key          = "font4";
			width        = 30;
			height        = 1.5;
			color        = 253;
			is_tab_stop  = true;
			alignment    = centered;
			aspect_ratio = 0.75;
		    fixed_width  = true;
		}
		spacer;
		: image_button
        {
			key          = "font5";
			width        = 30;
			height        = 1.5;
			color        = 253;
			is_tab_stop  = true;
			alignment    = centered;
			aspect_ratio = 0.75;
		    fixed_width  = true;
		}
		spacer;
		: image_button
        {
			key          = "font6";
			width        = 30;
			height        = 1.5;
			color        = 253;
			is_tab_stop  = true;
			alignment    = centered;
			aspect_ratio = 0.75;
		    fixed_width  = true;
		}
		spacer;
		: image_button
        {
			key          = "font7";
			width        = 30;
			height        = 1.5;
			color        = 253;
			is_tab_stop  = true;
			alignment    = centered;
			aspect_ratio = 0.75;
		    fixed_width  = true;
		}
		spacer;
		: image_button
        {
			key          = "font8";
			width        = 30;
			height        = 1.5;
			color        = 253;
			is_tab_stop  = true;
			alignment    = centered;
			aspect_ratio = 0.75;
		    fixed_width  = true;
		}
		spacer;
		: image_button
        {
			key          = "font9";
			width        = 30;
			height        = 1.5;
			color        = 253;
			is_tab_stop  = true;
			alignment    = centered;
			aspect_ratio = 0.75;
		    fixed_width  = true;
		}
		spacer;
		: image_button
        {
			key          = "font10";
			width        = 30;
			height        = 1.5;
			color        = 253;
			is_tab_stop  = true;
			alignment    = centered;
			aspect_ratio = 0.75;
		    fixed_width  = true;
		}
    }
   spacer_1;
   ok_cancel;
} // end ele.dcl


font_sub : dialog {
   label = "FONT STYLE";
   : column
   {
		spacer;
		: list_box
        {
			key             = "list";
			//alignment     = centered;
			multiple_select = true;
		}
    }
   spacer_1;
   ok_cancel;
}